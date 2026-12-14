/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The plugins (doc/guide/plugins.md): native libraries in the folder
// plugins/ next to the tool, qjsfx-run and the player, each with its typings:
//   plugins/<name>.dll (.so elsewhere)   the library, loaded by the engine
//                                        (common/runtime/plugins.cpp)
//   plugins/<name>.d.ts                  its typings, for VS Code
// A program imports their modules as "plugin/<name>" or
// "plugin/<name>/...", and declares each plugin in its qjsfx.json
// ("plugins": name -> "major.minor", qjsfx:project).
import { join, dirname } from "stdlib/path";

// The first element of the import names of the plugins' modules.
export const PLUGIN_PREFIX = "plugin";

// The folder of the plugins, next to the executables.
export const PLUGINS_FOLDER = "plugins";

/**
 * The name of the plugin of the module 'moduleName' ("plugin/opencv/core" ->
 * "opencv"), or undefined when it is not a module of a plugin.
 */
export function pluginOf(moduleName) {
    const [prefix, name] = moduleName.split("/");
    const isPluginModule = prefix === PLUGIN_PREFIX && name !== undefined && name !== "";
    return isPluginModule ? name : undefined;
}

/**
 * The folder of the plugins next to the tool (process.argv[0] is its full
 * path).
 */
export function pluginFolder() {
    return join(dirname(process.argv[0]), PLUGINS_FOLDER);
}

/**
 * The library of the plugin 'name' next to the tool.
 */
export function pluginLibraryFile(name) {
    const extension = process.platform === "win32" ? ".dll" : ".so";
    return join(pluginFolder(), `${name}${extension}`);
}

/**
 * The typings of the plugin 'name' next to the tool.
 */
export function pluginTypingsFile(name) {
    return join(pluginFolder(), `${name}.d.ts`);
}
