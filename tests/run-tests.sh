#!/usr/bin/env bash
#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Runs the automatic tests of qjsfx (notes: .claude/notes/tests.md), with the
# executables of bin/Release then bin/Debug (Debug also finds the leaks:
# QuickJS asserts when a value is left, the run then fails):
#   - the library "test" (tests/assert) made by `qjsfx mklib`;
#   - each test program (tests/<name>/qjsfx.json, not assert nor tool):
#     built, then run by `qjsfx-run --exit` under a timeout; it passes when
#     it ends with 0 ("<name>: n/n passed"). tests/prune: the lines the
#     build prints about what it left out must be tests/prune/
#     expected-left-out.txt;
#   - the harness of the benchmarks (examples/bench --self-test);
#   - the plugins: tests/plugin (a test program, above) imports the plugin
#     of the tests test-hello (bin/<config>/plugins); each tests/plugins/NAME
#     must be refused when it starts (a plugin not granted, missing, too old,
#     of another major version, built for another engine), its message in
#     expected-error.txt; the typings of the plugin written in the project,
#     and its library copied beside the executable of tests/plugin;
#   - the tool (tests/tool): the builds that must fail (their message in
#     expected-error.txt, no package made), the typings written in a
#     project without configuration, the framed warning for a tsconfig.json
#     left as it is.
# Usage: tests/run-tests.sh [Release|Debug]   (both without argument)
# Ends with 0 when everything passed, else 1.
set -u
cd "$(dirname "$0")/.."

# The port of the test runs (not 5555: a qjsfx-run the user keeps open), and
# the seconds a test may take.
PORT=5650
TIMEOUT=60

failures=0

# ### Reporting ##################################################################

# pass LABEL: prints that it passed.
pass() {
    echo "  ok   $1"
}

# fail LABEL WHY: prints why it failed, counts it.
fail() {
    echo "  FAIL $1: $2"
    failures=$((failures + 1))
}

# ### The test programs ##########################################################

# builtPackage OUTPUT: the package a `qjsfx build` output names ("built X").
builtPackage() {
    printf '%s\n' "$1" | sed -n 's/^built \(.*\.qjspkg\)$/\1/p' | tail -n 1
}

# runProgram CONFIG NAME: builds tests/NAME and runs it.
runProgram() {
    local config=$1 name=$2
    local tool=bin/$config/qjsfx

    # its build (tests/prune: what it left out, against the expected lines)
    local output
    output=$("$tool" build "tests/$name" 2>&1)
    local built=$?
    if [ $built -ne 0 ]; then
        fail "$name" "build failed: $output"
        return
    fi

    if [ "$name" = "prune" ]; then
        local leftOut
        leftOut=$(printf '%s\n' "$output" | grep "left out, not used")
        if [ "$leftOut" = "$(cat tests/prune/expected-left-out.txt)" ]; then
            pass "prune: what the build left out"
        else
            fail "prune: what the build left out" "$leftOut"
        fi
    fi

    # its run, ended by the program with its result
    runBuilt "$config" "$name" "$(builtPackage "$output")"
}

# runBuilt CONFIG NAME PACKAGE [ARGUMENTS...]: runs PACKAGE with its
# arguments; it passes when it ends with 0, its line "NAME: n/n passed"
# printed.
runBuilt() {
    local config=$1 name=$2 package=$3
    shift 3
    local runner=bin/$config/qjsfx-run

    local result
    result=$(timeout "$TIMEOUT" "$runner" --port "$PORT" --exit "$package" "$@" 2>&1)
    local code=$?
    local summary
    summary=$(printf '%s\n' "$result" | grep -E "^$name: [0-9]+/[0-9]+ passed" | tail -n 1)
    if [ $code -eq 0 ]; then
        pass "$summary"
    else
        fail "$name" "exit $code; $(printf '%s\n' "$result" | grep -E 'FAIL|Assertion|rror' | head -n 5)"
    fi
}

# benchSelfTest CONFIG: the harness of the benchmarks (examples/bench
# --self-test: its statistics, its outputs, a short real run; no speed
# compared).
benchSelfTest() {
    local config=$1

    local output
    output=$("bin/$config/qjsfx" build examples/bench 2>&1)
    if [ $? -ne 0 ]; then
        fail "bench" "build failed: $output"
        return
    fi

    runBuilt "$config" "bench" "$(builtPackage "$output")" --self-test
}

# ### The plugins ################################################################

# pluginRefused CONFIG NAME: tests/plugins/NAME builds, then its run fails
# when it imports its plugin: its exit not 0, its output holding
# expected-error.txt.
pluginRefused() {
    local config=$1 name=$2
    local folder=tests/plugins/$name

    local output
    output=$("bin/$config/qjsfx" build "$folder" 2>&1)
    if [ $? -ne 0 ]; then
        fail "plugin: $name" "build failed: $output"
        return
    fi

    local result
    result=$(timeout "$TIMEOUT" "bin/$config/qjsfx-run" --port "$PORT" --exit "$(builtPackage "$output")" 2>&1)
    local code=$?
    local expected
    expected=$(cat "$folder/expected-error.txt")

    if [ $code -eq 0 ]; then
        fail "plugin: $name" "ran, its plugin must be refused"
    elif ! printf '%s\n' "$result" | grep -qF "$expected"; then
        fail "plugin: $name" "message without '$expected': $result"
    else
        pass "plugin: $name refused ($expected)"
    fi
}

# pluginFiles CONFIG: tests/plugin (built by the test programs above) has the
# typings of its plugin, and its executable gets the plugin's library in
# build/plugins.
pluginFiles() {
    local config=$1
    local folder=tests/plugin

    if grep -qF 'declare module "plugin/test-hello"' "$folder/.qjsfx/types/index.d.ts" 2>/dev/null; then
        pass "plugin: its typings in the project"
    else
        fail "plugin: its typings in the project" "not in $folder/.qjsfx/types/index.d.ts"
    fi

    rm -rf "$folder/build/plugins"
    local output
    output=$("bin/$config/qjsfx" build "$folder" --executable 2>&1)
    if [ $? -ne 0 ]; then
        fail "plugin: the executable" "build failed: $output"
    elif ! ls "$folder"/build/plugins/test-hello.* >/dev/null 2>&1; then
        fail "plugin: the executable" "no build/plugins/test-hello beside it"
    else
        pass "plugin: its library beside the executable"
    fi
}

# ### The tool ###################################################################

# failingBuild CONFIG NAME: tests/tool/NAME must not build: its exit not 0,
# its message holding expected-error.txt, no package made.
failingBuild() {
    local config=$1 name=$2
    local folder=tests/tool/$name
    rm -rf "$folder/build"

    local output
    output=$("bin/$config/qjsfx" build "$folder" 2>&1)
    local code=$?
    local expected
    expected=$(cat "$folder/expected-error.txt")

    if [ $code -eq 0 ]; then
        fail "tool: $name" "built, it must fail"
    elif ! printf '%s\n' "$output" | grep -qF "$expected"; then
        fail "tool: $name" "message without '$expected': $output"
    elif [ -d "$folder/build/packages" ] && [ -n "$(ls "$folder/build/packages")" ]; then
        fail "tool: $name" "a package was made"
    else
        pass "tool: $name refused ($expected)"
    fi
}

# typingsWritten CONFIG: a project without configuration gets the typings
# and a jsconfig.json naming them.
typingsWritten() {
    local config=$1
    local folder=tests/tool/written
    rm -rf "$folder/jsconfig.json" "$folder/.qjsfx" "$folder/build"

    local output
    output=$("bin/$config/qjsfx" build "$folder" 2>&1)
    if [ $? -ne 0 ]; then
        fail "tool: typings written" "build failed: $output"
    elif [ ! -s "$folder/.qjsfx/types/index.d.ts" ]; then
        fail "tool: typings written" "no .qjsfx/types/index.d.ts"
    elif ! grep -qF '"./.qjsfx/types"' "$folder/jsconfig.json" 2>/dev/null; then
        fail "tool: typings written" "no jsconfig.json naming ./.qjsfx/types"
    else
        pass "tool: typings and jsconfig.json written"
    fi
}

# tsconfigLeft CONFIG: a project with its own tsconfig.json: built, the
# file left as it is, no jsconfig.json, the framed warning with the fix.
tsconfigLeft() {
    local config=$1
    local folder=tests/tool/tsconfig
    rm -rf "$folder/jsconfig.json" "$folder/build"
    cp "$folder/tsconfig.expected" "$folder/tsconfig.json"

    local output
    output=$("bin/$config/qjsfx" build "$folder" 2>&1)
    local code=$?
    local expected
    expected=$(cat "$folder/expected-warning.txt")

    if [ $code -ne 0 ]; then
        fail "tool: tsconfig.json" "build failed: $output"
    elif ! cmp -s "$folder/tsconfig.json" "$folder/tsconfig.expected"; then
        fail "tool: tsconfig.json" "changed by the build"
    elif [ -e "$folder/jsconfig.json" ]; then
        fail "tool: tsconfig.json" "a jsconfig.json was written beside it"
    elif ! printf '%s\n' "$output" | grep -q "^qjsfx: \*\*\*\*"; then
        fail "tool: tsconfig.json" "no framed warning: $output"
    elif ! printf '%s\n' "$output" | grep -qF "$expected"; then
        fail "tool: tsconfig.json" "the warning does not give $expected"
    else
        pass "tool: tsconfig.json left as it is, framed warning"
    fi
}

# ### One configuration ##########################################################

# runConfig CONFIG: everything with the executables of bin/CONFIG.
runConfig() {
    local config=$1
    echo "== $config"

    if [ ! -x "bin/$config/qjsfx-run" ] && [ ! -x "bin/$config/qjsfx-run.exe" ]; then
        fail "$config" "bin/$config has no qjsfx-run (make -C build config=${config,,})"
        return
    fi

    # the library of the tests
    local output
    output=$("bin/$config/qjsfx" mklib tests/assert 2>&1)
    if [ $? -ne 0 ]; then
        fail "assert library" "$output"
        return
    fi

    # the test programs
    for manifest in tests/*/qjsfx.json; do
        local name
        name=$(basename "$(dirname "$manifest")")
        if [ "$name" != "assert" ]; then
            runProgram "$config" "$name"
        fi
    done

    # the harness of the benchmarks
    benchSelfTest "$config"

    # the plugins
    for name in notgranted missing oldminor othermajor badabi; do
        pluginRefused "$config" "$name"
    done

    pluginFiles "$config"

    # the tool
    for name in textured animated badjson missingbin iconmissing iconnotpng iconnotsquare pluginundeclared pluginversion cameralist; do
        failingBuild "$config" "$name"
    done

    typingsWritten "$config"
    tsconfigLeft "$config"
}

# ### Main #######################################################################

configs=("$@")
if [ ${#configs[@]} -eq 0 ]; then
    configs=(Release Debug)
fi

for config in "${configs[@]}"; do
    runConfig "$config"
done

if [ $failures -eq 0 ]; then
    echo "all passed"
    exit 0
fi

echo "$failures failed"
exit 1
