#!/usr/bin/env bash
#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# A campaign of benchmarks (doc/guide/benchmarks.md): builds examples/bench
# with bin/<config>/qjsfx, runs it in bin/<config>/qjsfx-run without vsync,
# allowed to write into the results folder only, and keeps the console of
# the run (the GPU and the back end qjsfx-run printed) beside the JSON and
# the CSV the bench writes there.
# Usage:
#   tools/bench/run-bench.sh [--config Release|Debug|Profile] [--out FOLDER]
#                            [--vsync] [--port N] [-- bench arguments...]
# The bench arguments (default: --scenario all) are those of
# examples/bench/src/args.js: --scenario, --variants, --sizes, --warmup,
# --seconds, --reps, --seed, --label, --raw. Examples:
#   tools/bench/run-bench.sh
#   tools/bench/run-bench.sh -- --scenario js --reps 5 --seed 3
#   tools/bench/run-bench.sh --out results/laptop -- --scenario sprites --sizes 1000,10000 --seconds 5
# Ends with the bench's code: 0, 2 when a case failed (said in the
# results), 1 when it could not run or write.
set -u
cd "$(dirname "$0")/../.."

CONFIG=Release
OUT=bench-results
VSYNC=no
PORT=5652

# ### The options ################################################################

usage() {
    sed -n '13,24p' "$0" | sed 's/^# \{0,1\}//'
    exit 1
}

while [ $# -gt 0 ]; do
    case "$1" in
        --config) CONFIG=${2:-}; shift 2 ;;
        --out) OUT=${2:-}; shift 2 ;;
        --vsync) VSYNC=yes; shift ;;
        --port) PORT=${2:-}; shift 2 ;;
        --) shift; break ;;
        *) usage ;;
    esac
done

if [ -z "$CONFIG" ] || [ -z "$OUT" ] || [ -z "$PORT" ]; then
    usage
fi

# the bench's own arguments: the whole campaign without any
benchArguments=("$@")
if [ ${#benchArguments[@]} -eq 0 ]; then
    benchArguments=(--scenario all)
fi

# ### The package ################################################################

tool=bin/$CONFIG/qjsfx
runner=bin/$CONFIG/qjsfx-run
if [ ! -x "$runner" ] && [ ! -x "$runner.exe" ]; then
    echo "run-bench: no $runner (make -C build config=${CONFIG,,})" >&2
    exit 1
fi

output=$("$tool" build examples/bench 2>&1)
if [ $? -ne 0 ]; then
    echo "run-bench: the build failed:" >&2
    printf '%s\n' "$output" >&2
    exit 1
fi

package=$(printf '%s\n' "$output" | sed -n 's/^built \(.*\.qjspkg\)$/\1/p' | tail -n 1)

# ### The run ####################################################################

# the results folder, as an absolute path (Windows form under Git Bash: the
# one qjsfx-run reads)
mkdir -p "$OUT"
folder=$(cd "$OUT" && (pwd -W 2>/dev/null || pwd))
log="$folder/bench-$(date +%Y%m%d-%H%M%S).log"

vsyncOption=(--no-vsync)
if [ "$VSYNC" = yes ]; then
    vsyncOption=()
fi

echo "run-bench: $package ${benchArguments[*]} -> $folder"
"$runner" --port "$PORT" "${vsyncOption[@]}" --exit --allow-write="$folder" "$package" \
    --out "$folder" "${benchArguments[@]}" 2>&1 | tee "$log"
code=${PIPESTATUS[0]}

echo "run-bench: exit $code, console in $log"
exit "$code"
