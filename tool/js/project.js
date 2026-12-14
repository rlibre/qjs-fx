/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx.

// The project file qjsfx.json, at the root of a project:
//   {
//     "name": "orbs",                 package name (default: the directory name)
//     "main": "src/main.js",          module run at start
//     "sources": ["src/**/*.js"],     modules compiled into the package
//     "exclude": [],                  patterns removed from 'sources'
//     "output": "build/packages",     where packages are written
//     "keep": 10,                     number of packages kept per project
//     "debugPort": 9339,              port of the debugger server (qjsfx debug)
//     "icon": "icon.png",             the icon of its window and of its
//                                     executable: a square PNG, 16 to 256
//                                     pixels (icon.js); none: qjsfx's
//     "window": {                     the window, when the program starts
//       "title": "orbs",              default: the name
//       "width": 1280, "height": 720, its inside, pixels (1 to 16384)
//       "resizable": true,
//       "fullscreen": false,          true: the whole screen, borderless, at the
//                                     screen's resolution (no mode change)
//       "vsync": true,                wait for the vertical blank
//       "msaa": 1,                    samples per pixel: 1 (none) or 4 (smoothed
//                                     edges of the shapes; costs GPU time)
//       "lowLatency": false           true: each frame built at the last moment,
//                                     with the newest input (a frame less
//                                     between a key and the screen; the JS and
//                                     the drawing no longer overlap)
//     }
//     "desktop": {                    what the program may reach when
//       "rootFolder": "${userAppDataFolder}",    qjsfx-run runs it: its
//       "permissions": {                         root folder (process.cwd())
//         "read": ["${rootFolder}"],             and what it may reach;
//         "write": ["${rootFolder}"],            nothing without them (a root
//         "net": ["api.example.com:443"],        alone may be read). Each kind:
//         "env": ["HOME"],                       true or a list (camera: true
//         "plugins": ["opencv"],                 or false). Copied into the
//         "camera": true                         manifest
//       }
//     }
//     "libraries": ["libs/ui.qjslib"]
//                                     libraries the program may import, besides
//                                     the standard one (paths from the project)
//     "plugins": { "opencv": "1.0" }  the plugins the program imports
//                                     (plugin/<name>), each with the version
//                                     it needs, "major.minor" (qjsfx:plugins);
//                                     copied into the manifest
//   }
//
// A library project (qjsfx mklib) has 'modules' instead of 'main' and
// 'sources', and a version:
//   {
//     "name": "ui",                   library name: its modules are imported
//     "version": "1.0.0",             as "ui/<module>"
//     "modules": {                    module -> source file
//       "button": "src/button.js",    import { Button } from "ui/button";
//       "theme": "src/theme.js"
//     },
//     "output": "build/packages"      where ui.qjslib is written
//   }
//
// qjsx's settings of the boards (target, env, data, twin) are not here.
import * as fs from "sys/fs";
import { join, basename, resolve } from "stdlib/path";
import { parseJsonc } from "qjsfx:util";

export const PROJECT_FILE = "qjsfx.json";

const DEFAULTS = {
    main: "src/main.js",
    sources: ["src/**/*.js"],
    exclude: [],
    output: "build/packages",
    keep: 10,
    debugPort: 9339,
    icon: undefined,
    window: undefined,
    desktop: undefined,
    libraries: [],
    plugins: {},
    version: undefined,
    modules: undefined,
};

const TYPES = {
    name: "string",
    main: "string",
    sources: "array",
    exclude: "array",
    output: "string",
    keep: "number",
    debugPort: "number",
    icon: "string",
    window: "object",
    desktop: "object",
    libraries: "array",
    plugins: "object",
    version: "string",
    modules: "object",
};

// A name made of letters, digits, '.', '_' and '-': project and library
// names, and each element of a module name ("drivers/bme280").
const NAME_PATTERN = /^[A-Za-z0-9._-]+$/;

/**
 * True when 'name' is a valid module name: elements separated by '/', each
 * one a NAME_PATTERN other than "." and "..".
 */
function isModuleName(name) {
    return name.split("/").every(element => NAME_PATTERN.test(element) && element !== "." && element !== "..");
}

// The variables a path of "desktop" may start with.
const DESKTOP_VARIABLES = ["executableFolder", "userAppDataFolder", "currentFolder", "rootFolder"];

// The kinds of "desktop.permissions"; read and write hold paths; those of
// WHOLE_KINDS have no list, only true or false.
const PERMISSION_KINDS = ["read", "write", "net", "env", "plugins", "camera"];
const WHOLE_KINDS = ["camera"];

// The version of a plugin: "major.minor".
const VERSION_PATTERN = /^[0-9]+\.[0-9]+$/;

/**
 * Checks a path of "desktop": it starts with a known variable (followed by
 * '/' or nothing) or is absolute. 'allowRoot': ${rootFolder} may be used.
 */
function checkDesktopPath(file, where, path, allowRoot) {
    // no variable: the path must be absolute (POSIX or Windows)
    const variable = /^\$\{([^}]*)\}(.*)$/.exec(path);
    if (variable === null) {
        const absolute = path.startsWith("/") || /^[A-Za-z]:[\\/]/.test(path);
        if (!absolute) {
            throw new Error(`${file}: '${where}': "${path}" must start with \${${DESKTOP_VARIABLES.join("}, \${")}} or be absolute`);
        }

        return;
    }

    // a known variable
    const [, name, rest] = variable;
    if (!DESKTOP_VARIABLES.includes(name)) {
        throw new Error(`${file}: '${where}': unknown variable \${${name}} (known: \${${DESKTOP_VARIABLES.join("}, \${")}})`);
    }

    // followed by '/' or nothing
    const isGluedToName = rest !== "" && !rest.startsWith("/");
    if (isGluedToName) {
        throw new Error(`${file}: '${where}': "${path}": a variable is followed by '/' or ends the path`);
    }

    // ${rootFolder} only when the project declares a root
    if (name === "rootFolder" && !allowRoot) {
        throw new Error(`${file}: '${where}': \${rootFolder} needs 'desktop.rootFolder'`);
    }
}

// The settings of "window", their type and default (title: the name).
const WINDOW_SETTINGS = {
    title: { type: "string", value: undefined },
    width: { type: "number", value: 1280 },
    height: { type: "number", value: 720 },
    resizable: { type: "boolean", value: true },
    fullscreen: { type: "boolean", value: false },
    vsync: { type: "boolean", value: true },
    msaa: { type: "number", value: 1 },
    lowLatency: { type: "boolean", value: false },
};

// The samples per pixel a window may ask for: WebGPU guarantees 1 and 4
// only (user, 2026-12-07).
const WINDOW_MSAA = [1, 4];

// The largest side of the window, pixels.
const WINDOW_MAX_SIDE = 16384;

/**
 * Checks the "window" section and returns it whole: every setting, the
 * defaults for those not given ('name': the title by default).
 */
function windowSettings(file, window, name) {
    const settings = { title: name };

    for (const [key, setting] of Object.entries(WINDOW_SETTINGS)) {
        // given: of its type; else the default
        const value = window?.[key];
        if (value === undefined) {
            settings[key] = settings[key] ?? setting.value;
            continue;
        }

        if (typeof value !== setting.type) {
            throw new Error(`${file}: 'window.${key}' must be a ${setting.type}`);
        }

        settings[key] = value;
    }

    // only known settings, a size in pixels
    for (const key of Object.keys(window ?? {})) {
        if (!(key in WINDOW_SETTINGS)) {
            throw new Error(`${file}: unknown setting 'window.${key}' (known: ${Object.keys(WINDOW_SETTINGS).join(", ")})`);
        }
    }

    for (const key of ["width", "height"]) {
        const side = settings[key];
        const isBadSide = !Number.isInteger(side) || side < 1 || side > WINDOW_MAX_SIDE;
        if (isBadSide) {
            throw new Error(`${file}: 'window.${key}' must be an integer from 1 to ${WINDOW_MAX_SIDE}`);
        }
    }

    // a sample count WebGPU always has
    if (!WINDOW_MSAA.includes(settings.msaa)) {
        throw new Error(`${file}: 'window.msaa' must be ${WINDOW_MSAA.join(" or ")}`);
    }

    return settings;
}

/**
 * Checks the "desktop" section (see the top of the file).
 */
function checkDesktop(file, desktop) {
    // only rootFolder and permissions
    for (const key of Object.keys(desktop)) {
        if (key !== "rootFolder" && key !== "permissions") {
            throw new Error(`${file}: unknown setting 'desktop.${key}'`);
        }
    }

    // the root folder: a string, a valid path
    const { rootFolder, permissions } = desktop;
    if (rootFolder !== undefined) {
        if (typeof rootFolder !== "string") {
            throw new Error(`${file}: 'desktop.rootFolder' must be a string`);
        }

        checkDesktopPath(file, "desktop.rootFolder", rootFolder, false);
    }

    // the permissions: an object, when present
    if (permissions === undefined) {
        return;
    }

    if (typeOf(permissions) !== "object") {
        throw new Error(`${file}: 'desktop.permissions' must be an object`);
    }

    for (const [kind, value] of Object.entries(permissions)) {
        // a known kind
        const where = `desktop.permissions.${kind}`;
        if (!PERMISSION_KINDS.includes(kind)) {
            throw new Error(`${file}: unknown permission '${where}' (known: ${PERMISSION_KINDS.join(", ")})`);
        }

        // true / false, or a list of strings for a kind that has one
        if (typeof value === "boolean") {
            continue;
        }

        if (WHOLE_KINDS.includes(kind)) {
            throw new Error(`${file}: '${where}' must be true or false`);
        }

        const isBadList = !Array.isArray(value) || value.some(item => typeof item !== "string");
        if (isBadList) {
            throw new Error(`${file}: '${where}' must be true, false or a list of strings`);
        }

        // read and write: a list of valid paths
        if (kind === "read" || kind === "write") {
            for (const path of value) {
                checkDesktopPath(file, where, path, rootFolder !== undefined);
            }
        }
    }
}

/**
 * Checks the "plugins" setting: names of plugins, each with a version
 * "major.minor".
 */
function checkPlugins(file, plugins) {
    for (const [name, version] of Object.entries(plugins)) {
        if (!NAME_PATTERN.test(name)) {
            throw new Error(`${file}: the plugin name '${name}' may only contain letters, digits, '.', '_' and '-'`);
        }

        const isVersion = typeof version === "string" && VERSION_PATTERN.test(version);
        if (!isVersion) {
            throw new Error(`${file}: 'plugins.${name}' must be a version "major.minor" (e.g. "1.0")`);
        }
    }
}

/**
 * The type of a JSON value as named in TYPES: typeof, but "null" and "array"
 * apart.
 */
function typeOf(value) {
    if (value === null) {
        return "null";
    }

    return Array.isArray(value) ? "array" : typeof value;
}

/**
 * Reads and checks the qjsfx.json of the project in 'directory'. Returns its
 * settings over DEFAULTS, with 'name' (default: the directory name) and
 * 'directory'. Throws an Error naming the file when it is missing or wrong.
 */
export function loadProject(directory) {
    // read the file
    const file = join(directory, PROJECT_FILE);
    if (!fs.existsSync(file)) {
        throw new Error(`no ${PROJECT_FILE} in ${resolve(directory)}`);
    }

    let settings;
    try {
        settings = parseJsonc(fs.readFileSync(file, "utf8"));
    } catch (error) {
        throw new Error(`${file}: ${error.message}`);
    }

    // only known settings, each of its type
    for (const [key, value] of Object.entries(settings)) {
        if (!(key in TYPES)) {
            throw new Error(`${file}: unknown setting '${key}'`);
        }

        if (typeOf(value) !== TYPES[key]) {
            throw new Error(`${file}: '${key}' must be a ${TYPES[key]}`);
        }
    }

    // the sections checked in detail
    if (settings.desktop !== undefined) {
        checkDesktop(file, settings.desktop);
    }

    if (settings.plugins !== undefined) {
        checkPlugins(file, settings.plugins);
    }

    // libraries: paths
    for (const library of settings.libraries ?? []) {
        if (typeof library !== "string") {
            throw new Error(`${file}: 'libraries' must be an array of paths`);
        }
    }

    // modules of a library: valid names, each the path of its source
    for (const [module, source] of Object.entries(settings.modules ?? {})) {
        if (!isModuleName(module)) {
            throw new Error(`${file}: module name '${module}' may only contain letters, digits, '.', '_', '-' and '/'`);
        }

        if (typeof source !== "string") {
            throw new Error(`${file}: 'modules.${module}' must be the path of its source file`);
        }
    }

    // the name: given, or the directory's
    const name = settings.name ?? basename(resolve(directory));
    if (!NAME_PATTERN.test(name)) {
        throw new Error(`${file}: 'name' may only contain letters, digits, '.', '_' and '-'`);
    }

    // the window: every setting, checked
    const window = windowSettings(file, settings.window, name);

    return { ...DEFAULTS, ...settings, name, window, directory };
}
