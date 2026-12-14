/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The interface between the engine and a native plugin (doc/design/plugins.md).
//
// A plugin is a DLL (.dll on Windows, .so on Linux) in the folder plugins/
// next to the executable that runs programs. It exports one C function,
// qjsfxPluginEntry, which the engine calls with its table of functions
// (QjsfxHost) and which returns the plugin's description (QjsfxPlugin).
//
// A plugin calls QuickJS only through that table: the relays of
// qjsfx_plugin_relay.cpp, linked into every plugin, define each JS_* function
// as a call through it. So quickjs.h and jsbind compile unchanged in a
// plugin, and the plugin works in every executable whatever its name.
//
// Writing a plugin:
//
//   static const QjsfxModule MODULES[] = { { "plugin/hello", &jsNewModule_hello } };
//   static const QjsfxPlugin PLUGIN = QJSFX_PLUGIN_DESCRIPTION("hello", "1.2", MODULES, nullptr);
//   QJSFX_PLUGIN(PLUGIN)
//
// Rules: no C++ object and no exception crosses the boundary; memory is freed
// by the side that allocated it; a plugin never creates a QuickJS runtime;
// its threads never call QuickJS (they post to the loop).
#pragma once

#include <stddef.h>
#include <stdint.h>

#include "quickjs.h"

#ifdef __cplusplus
extern "C" {
#endif

// The version of this interface: raised by hand whenever QjsfxHost,
// QjsfxPlugin, the list of functions (qjsfx_plugin_functions.h), the part
// of quickjs.h compiled into a plugin (its inline functions, its structs) or
// the arrays of common/runtime/ndarray.h (nd::Block, nd::View: a plugin
// compiles ndarray.cpp itself) change. A plugin of another version is
// refused. 2: the NDArray functions.
#define QJSFX_PLUGIN_ABI 2

// The name of the function a plugin exports.
#define QJSFX_PLUGIN_ENTRY_NAME "qjsfxPluginEntry"

// What the inline code of quickjs.h, compiled into the plugin, depends on:
// checked at load, besides the version, to catch a plugin built against
// another quickjs.h.
typedef struct QjsfxLayout {
    uint32_t valueSize;          // sizeof(JSValue)
    uint32_t nanBoxing;          // 1 when JS_NAN_BOXING, else 0
    uint32_t immortalReferences; // JS_REF_COUNT_IMMORTAL: the reference count of immortal values
} QjsfxLayout;

// The layout of the quickjs.h being compiled.
#if defined(JS_NAN_BOXING)
#define QJSFX_NAN_BOXING 1
#else
#define QJSFX_NAN_BOXING 0
#endif

#define QJSFX_LAYOUT { (uint32_t)sizeof(JSValue), QJSFX_NAN_BOXING, (uint32_t)JS_REF_COUNT_IMMORTAL }

// The table the engine gives a plugin: the memory of the engine's C++ code
// (memory::allocate...), the NDArrays of qjsfx/ndarray and the QuickJS
// functions.
typedef struct QjsfxHost {
    uint32_t abi;                                   // QJSFX_PLUGIN_ABI of the engine
    void  *(*allocate)(size_t size);                // memory::allocate: never null
    void  *(*reallocate)(void *block, size_t size); // memory::reallocate: never null
    void   (*release)(void *block);                 // memory::release

    // The array of 'value' when it is an NDArray (an nd::View, borrowed:
    // valid while 'value' is; its block may be held with nd::retain), else
    // nullptr; nullptr too for a disposed one.
    const void *(*ndarrayOf)(JSValueConst value);

    // A new JS NDArray of the array 'view' (an nd::View), which it takes
    // (the reference of its block); JS_EXCEPTION on failure, the view
    // released.
    JSValue     (*newNDArray)(JSContext *ctx, void *view);

    // The constructor NDArray of qjsfx/ndarray in 'ctx' (a new reference),
    // for a plugin that exports it again; JS_EXCEPTION on failure.
    JSValue     (*ndarrayConstructor)(JSContext *ctx);

    // the QuickJS functions, one member each, named as the function
#define QJSFX_FUNCTION(result, name, parameters, arguments) result (*name) parameters;
#define QJSFX_THROW(name) JSValue (*name)(JSContext *ctx, const char *format, ...);
#include "qjsfx_plugin_functions.h"
#undef QJSFX_FUNCTION
#undef QJSFX_THROW
} QjsfxHost;

// A module a plugin gives: its import name and the function that creates it
// in a context (jsNewModule_<name> of jsbind's JS_MODULE).
typedef struct QjsfxModule {
    const char  *name;                                              // "plugin/hello"; static text
    JSModuleDef *(*create)(JSContext *ctx, const char *moduleName); // nullptr with an exception pending
} QjsfxModule;

// What a plugin is: returned by its entry function, static.
typedef struct QjsfxPlugin {
    uint32_t           abi;          // QJSFX_PLUGIN_ABI it was built with
    QjsfxLayout        layout;       // QJSFX_LAYOUT it was built with
    const char        *name;         // "hello": its modules are "plugin/hello" and "plugin/hello/..."
    const char        *version;      // "major.minor"
    const QjsfxModule *modules;      // its modules
    int                moduleCount;  // entries of modules
    // called at the end of each program that ran while the plugin was
    // loaded, before its context is freed: stop threads, release what the
    // program used; nullptr: nothing to do
    void             (*programEnding)(JSContext *ctx);
} QjsfxPlugin;

// The entry function of a plugin: keeps 'host' (static, valid for the whole
// process) and returns the plugin's description. It does nothing else: the
// engine checks the description before anything of the plugin runs.
typedef const QjsfxPlugin *QjsfxPluginEntry(const QjsfxHost *host);

// The description of a plugin built with this SDK ('modules' an array).
#define QJSFX_PLUGIN_DESCRIPTION(name, version, modules, programEnding) \
    { QJSFX_PLUGIN_ABI, QJSFX_LAYOUT, (name), (version), (modules),     \
      (int)(sizeof(modules) / sizeof((modules)[0])), (programEnding) }

// What makes the entry function visible outside the DLL.
#if defined(_WIN32)
#define QJSFX_PLUGIN_EXPORT __declspec(dllexport)
#else
#define QJSFX_PLUGIN_EXPORT __attribute__((visibility("default")))
#endif

/**
 * Keeps the engine's table for the relays (qjsfx_plugin_relay.cpp). Called by
 * the entry function that QJSFX_PLUGIN defines.
 */
void qjsfxSetHost(const QjsfxHost *host);

/**
 * The engine's table, for the members a plugin calls itself (ndarrayOf,
 * newNDArray...): static for the whole process.
 */
const QjsfxHost *qjsfxGetHost(void);

#ifdef __cplusplus
}
#endif

// Defines the entry function of a plugin described by 'description' (a
// QjsfxPlugin): once in each plugin, at file scope.
#ifdef __cplusplus
#define QJSFX_PLUGIN(description)                                                            \
    extern "C" QJSFX_PLUGIN_EXPORT const QjsfxPlugin *qjsfxPluginEntry(const QjsfxHost *host) { \
        qjsfxSetHost(host);                                                                  \
        return &(description);                                                               \
    }
#else
#define QJSFX_PLUGIN(description)                                                            \
    QJSFX_PLUGIN_EXPORT const QjsfxPlugin *qjsfxPluginEntry(const QjsfxHost *host) {         \
        qjsfxSetHost(host);                                                                  \
        return &(description);                                                               \
    }
#endif
