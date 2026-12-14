/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The plugin of the tests "test-hello", version 1.2 (tests/plugin): a module
// "plugin/test-hello" written with jsbind as the engine's own, so that its
// functions, a class and its errors go through the table of the engine
// (plugins/sdk/qjsfx_plugin_relay.cpp).
#include "jsbind.h"
#include "qjsfx_plugin.h"

#include <stdio.h>

namespace {

// Bytes of the text greet() returns, its zero included.
constexpr size_t GREETING_SIZE = 128;

// The text greet() returns last (JS thread).
char greeting[GREETING_SIZE];

// How many programs have ended since the plugin was loaded (programEnding).
int programsEnded = 0;

/**
 * add(a, b): their sum.
 */
double add(double a, double b) {
    return a + b;
}

/**
 * greet(name): "hello, <name>".
 */
const char *greet(js::Str name) {
    snprintf(greeting, sizeof(greeting), "hello, %s", name.data());
    return greeting;
}

/**
 * fail(): throws a RangeError, as a function of the engine does.
 */
void fail() {
    js::fail<js::RangeError>("fail: asked to");
}

/**
 * endedPrograms(): how many programs ended since the plugin was loaded.
 */
int endedPrograms() {
    return programsEnded;
}

/**
 * QjsfxPlugin::programEnding: counts the programs.
 */
void onProgramEnding(JSContext *ctx) {
    (void)ctx;
    programsEnded++;
}

} // namespace

// A counter (JS class Counter): new Counter(start), increment(), value.
class Counter {
    JS_CLASS(Counter);

public:
    JS_EXPORT(value) int value = 0;  // the count

    /**
     * new Counter(start).
     */
    void init(int start) {
        value = start;
    }

    /**
     * counter.increment(): one more; returns the new count.
     */
    JS_EXPORT(increment) int increment() {
        value++;
        return value;
    }
};

/**
 * The module "plugin/test-hello".
 */
JS_MODULE(testHello, module) {
    JS_FUNCTION(module, add);
    JS_FUNCTION(module, greet);
    JS_FUNCTION(module, fail);
    JS_FUNCTION(module, endedPrograms);
    JS_ADD_CLASS(module, Counter);
}

namespace {

// Its modules, and what the plugin is.
const QjsfxModule MODULES[] = {
    { "plugin/test-hello", &jsNewModule_testHello },
};

const QjsfxPlugin PLUGIN = QJSFX_PLUGIN_DESCRIPTION("test-hello", "1.2", MODULES, &onProgramEnding);

} // namespace

QJSFX_PLUGIN(PLUGIN)
