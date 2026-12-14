/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The native plugins (doc/design/plugins.md, plugins/sdk/qjsfx_plugin.h):
// libraries of the folder plugins/ next to the executable, whose modules a
// program imports as "plugin/<name>" or "plugin/<name>/...".
//
// A plugin is loaded when a program first imports one of its modules, then
// stays loaded for the whole process (never unloaded: no finalizer, callback
// or thread can outlive its code). Each import checks, for the program that
// imports:
//   - the plugin is declared in its manifest ("plugins": name -> "major.minor",
//     copied from qjsfx.json by qjsfx build);
//   - it is granted by the permissions of the run (desktop.permissions.plugins,
//     --allow-plugins);
//   - the plugin found has the same major version and a minor version at
//     least as high;
//   - it was built for this engine (QJSFX_PLUGIN_ABI and the layout of
//     quickjs.h).
// The JS thread of a run calls these functions; programs run one at a time.
#pragma once

#include "quickjs.h"

namespace plugins {

/**
 * True if 'name' is the import name of a plugin's module: "plugin/<name>"
 * or "plugin/<name>/...".
 */
bool             isPluginModule(const char *name);

/**
 * Creates the module 'name' (isPluginModule) of a plugin in the context of
 * the program, its plugin loaded first if needed. 'declared' is the
 * "plugins" object of the program's manifest (undefined: none). nullptr with
 * an Error pending that names the plugin and the reason.
 */
JSModuleDef     *loadModule(JSContext *ctx, const char *name, JSValueConst declared);

/**
 * The program of 'ctx' has ended, its context is not freed yet: each plugin
 * loaded is told (QjsfxPlugin::programEnding).
 */
void             programEnding(JSContext *ctx);

// The NDArray functions of the plugins' table (QjsfxHost::ndarrayOf and
// newNDArray), given by the module qjsfx/ndarray of the executables that
// have it (none in the tool: the table's are then null).
typedef const void *NDArrayOfFunction(JSValueConst value);
typedef JSValue NewNDArrayFunction(JSContext *ctx, void *view);
typedef JSValue NDArrayConstructorFunction(JSContext *ctx);

/**
 * Gives the NDArray functions of the table, before any plugin is loaded.
 */
void             setNDArrayFunctions(NDArrayOfFunction *ndarrayOf, NewNDArrayFunction *newNDArray,
                                     NDArrayConstructorFunction *ndarrayConstructor);

} // namespace plugins
