/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// qjsfx: the tool of the project, on the model of qjsx's.
//   qjsfx --version
//   qjsfx <command> ...   the other commands, written in JS (tool/js/cli.js,
//                         embedded as "qjsfx:cli")
// The tool is QuickJS WITH its compiler: it compiles the programs into
// packages, which qjsfx-run (no compiler) runs.
#include <stdio.h>
#include <string.h>

#include "executable_path.h"
#include "files.h"
#include "jsbind.h"
#include "modules.h"
#include "program.h"
#include "version.h"

/**
 * Creates the native module "sys/compiler" (compiler_module.cpp, JS_MODULE).
 */
JSModuleDef *jsNewModule_compiler(JSContext *ctx, const char *moduleName);

/**
 * Creates the native module "sys/net" (net_module.cpp, JS_MODULE): TCP for
 * the commands that reach qjsfx-run and serve VS Code.
 */
JSModuleDef *jsNewModule_net(JSContext *ctx, const char *moduleName);

/**
 * Creates the native module "sys/executable" (executable_module.cpp,
 * JS_MODULE): the icon of a game's executable.
 */
JSModuleDef *jsNewModule_executable(JSContext *ctx, const char *moduleName);

namespace {

// The main module of the tool: it imports the command line and runs the
// command of process.argv.
const char COMMAND_SOURCE[] = "import { main } from \"qjsfx:cli\";\n"
                              "await main(process.argv.slice(1));\n";

/**
 * StartFunction of the tool: compiles and evaluates COMMAND_SOURCE. False
 * (run stopped) on a syntax error, reported here.
 */
bool startCommand(JSContext *ctx, void *) {
    // compile only: rt::evaluateMain evaluates it the way every main module is
    JSValue compiled = JS_Eval(ctx, COMMAND_SOURCE, strlen(COMMAND_SOURCE), "<qjsfx>",
                               JS_EVAL_TYPE_MODULE | JS_EVAL_FLAG_COMPILE_ONLY);
    if (JS_IsException(compiled)) {
        js::reportException(ctx);
        return false;
    }

    return rt::evaluateMain(ctx, compiled, "<qjsfx>");
}

} // namespace

/**
 * Entry point of the tool: runs the command of the command line, returns its
 * exit code.
 */
int main(int argc, char **argv) {
    // process.argv[0] is the full path of the executable, as in Node: the
    // tool finds stdlib.qjslib next to it (tool/js/library.js). The string
    // lives as long as the process. If the system cannot tell the path, the
    // name typed on the command line stays
    char *executable = sys::executablePath();
    if (executable != nullptr) {
        argv[0] = executable;
    }

    // with '/' separators on Windows, like every path the runtime gives to JS
    files::useSlashes(argv[0]);

    // the native modules of the tool, before any JS runtime is created
    rt::registerNativeModule("sys/compiler", &jsNewModule_compiler);
    rt::registerNativeModule("sys/net", &jsNewModule_net);
    rt::registerNativeModule("sys/executable", &jsNewModule_executable);

    // commands written in C++: --version
    bool isVersion = argc >= 2 && strcmp(argv[1], "--version") == 0;
    if (isVersion) {
        printf("qjsfx %s (QuickJS %s)\n", QJSFX_VERSION, CONFIG_VERSION);
        return 0;
    }

    // every other command is handled by the JS part of the tool; the tool's
    // own commands may reach everything (no permissions), and an uncaught
    // exception ends them
    rt::RunHooks hooks = {};
    hooks.exitOnUncaught = true;
    return rt::runProgram(nullptr, &startCommand, nullptr, &hooks, argc, argv);
}
