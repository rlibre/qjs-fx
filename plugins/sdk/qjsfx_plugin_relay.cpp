/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Linked into every plugin (the static library qjsfx-plugin-relay): the
// QuickJS functions of qjsfx_plugin_functions.h, and the memory functions
// jsbind uses, defined as calls through the engine's table. A plugin calls
// them as if QuickJS were linked into it.
#include "qjsfx_plugin.h"
#include "memory.h"

#include <stdarg.h>
#include <stdio.h>

namespace {

// The engine's table, given to the entry function before anything of the
// plugin runs; static for the whole process.
const QjsfxHost *qjsfxHost = nullptr;

// Bytes of a message of JS_Throw*Error, formatted here, its zero included:
// longer ones are cut.
constexpr size_t THROW_MESSAGE_SIZE = 512;

// A JS_Throw*Error function of the engine.
typedef JSValue ThrowFunction(JSContext *ctx, const char *format, ...);

/**
 * Formats the message of a throw here (variadic arguments cannot be passed on
 * as they are), then throws it with the engine's function 'engineThrow'.
 */
JSValue relayThrow(ThrowFunction *engineThrow, JSContext *ctx, const char *format, va_list arguments) {
    char *message = (char *)qjsfxHost->allocate(THROW_MESSAGE_SIZE);
    vsnprintf(message, THROW_MESSAGE_SIZE, format, arguments);

    JSValue thrown = engineThrow(ctx, "%s", message);
    qjsfxHost->release(message);
    return thrown;
}

} // namespace

/**
 * Keeps the engine's table.
 */
extern "C" void qjsfxSetHost(const QjsfxHost *host) {
    qjsfxHost = host;
}

/**
 * The engine's table.
 */
extern "C" const QjsfxHost *qjsfxGetHost(void) {
    return qjsfxHost;
}

// ### QuickJS ##################################################################

// Each function: the call of the table's member of the same name.
#define QJSFX_FUNCTION(result, name, parameters, arguments) \
    extern "C" result name parameters {                     \
        return qjsfxHost->name arguments;                   \
    }

// A throw: the message formatted here, then thrown by the engine's function.
#define QJSFX_THROW(name)                                                         \
    extern "C" JSValue name(JSContext *ctx, const char *format, ...) {           \
        va_list arguments;                                                        \
        va_start(arguments, format);                                              \
        JSValue thrown = relayThrow(qjsfxHost->name, ctx, format, arguments);    \
        va_end(arguments);                                                        \
        return thrown;                                                            \
    }

#include "qjsfx_plugin_functions.h"

#undef QJSFX_FUNCTION
#undef QJSFX_THROW

// ### Memory ###################################################################

namespace memory {

/**
 * A block of the engine's memory. Never nullptr.
 */
void *allocate(size_t size) {
    return qjsfxHost->allocate(size);
}

/**
 * Resizes a block of the engine's memory. Never nullptr.
 */
void *reallocate(void *block, size_t size) {
    return qjsfxHost->reallocate(block, size);
}

/**
 * Frees a block of the engine's memory.
 */
void release(void *block) {
    qjsfxHost->release(block);
}

} // namespace memory
