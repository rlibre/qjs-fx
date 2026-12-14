/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx.

// The TypeScript declarations of the JS API (a .d.ts next to each module of
// the repository, embedded as qjsfx:types) written in a project, for VS Code,
// with those of the plugins the project declares (next to the tool:
// qjsfx:plugins).
//
// They go to <project>/.qjsfx/types/index.d.ts, a folder of qjsfx in the
// project (not node_modules/@types: that is npm's DefinitelyTyped name space,
// and "npm install" removes from node_modules what package.json does not
// list). TypeScript (and so VS Code) loads them whatever the "include" of the
// project's configuration when compilerOptions.types names the folder:
// "types": ["./.qjsfx/types"] (TypeScript 6 and later load no types package
// by themselves). Without any jsconfig.json / tsconfig.json, one is written
// with it (ES library only: no DOM names such as window or fetch, which qjsfx
// does not have). An existing one is never changed: a warning says what to
// add when its types do not name the folder.
import * as fs from "sys/fs";
import { join } from "stdlib/path";
import { TYPINGS } from "qjsfx:types";
import { parseJsonc } from "qjsfx:util";
import { pluginTypingsFile } from "qjsfx:plugins";

const TYPES_FOLDER = ".qjsfx/types";          // in the project
const TYPES_REFERENCE = "./.qjsfx/types";     // its entry in compilerOptions.types
const CONFIG_FILES = ["jsconfig.json", "tsconfig.json"];

/**
 * The typings of the plugins 'plugins' declares (name -> version), read from
 * the folder of the plugins next to the tool: { found: [{ name, text }],
 * missing: [names] }.
 */
function pluginTypings(plugins) {
    const found = [];
    const missing = [];

    for (const name of Object.keys(plugins).sort()) {
        const file = pluginTypingsFile(name);
        if (fs.existsSync(file)) {
            found.push({ name: `plugin ${name}`, text: fs.readFileSync(file, "utf8") });
        } else {
            missing.push(name);
        }
    }

    return { found, missing };
}

/**
 * The index.d.ts of the folder: every declaration file, globals first, then
 * those of the plugins 'plugins' ({ name, text } each).
 */
function typingsText(plugins) {
    const parts = ["// Written by \"qjsfx build\" from the typings of qjsfx: do not edit.\n"];

    // globals first, then the modules by name
    const ordered = [...TYPINGS].sort((a, b) => {
        const aGlobals = a.name === "globals" ? 0 : 1;
        const bGlobals = b.name === "globals" ? 0 : 1;
        return aGlobals - bGlobals || (a.name < b.name ? -1 : a.name > b.name ? 1 : 0);
    });

    // each one under a title line
    for (const typing of [...ordered, ...plugins]) {
        parts.push(`// ### ${typing.name} ###\n`);
        parts.push(typing.text);
    }

    return parts.join("\n");
}

/**
 * Writes 'text' to 'file' unless it holds it already (VS Code reloads a
 * changed declaration file).
 */
function writeIfChanged(file, text) {
    // what the file holds now, null when missing
    let current = null;
    try {
        current = fs.readFileSync(file, "utf8");
    } catch {
        // missing: written below
    }

    // written only when different
    if (current !== text) {
        fs.writeFileSync(file, text);
    }
}

/**
 * The jsconfig.json written when the project has no configuration: the
 * completion and the documentation of the API in the editor (no checkJs:
 * a project turns the checks on itself).
 */
function defaultConfig(output) {
    const config = {
        compilerOptions: {
            target: "esnext",
            module: "esnext",
            moduleResolution: "bundler",
            lib: ["esnext"],
            types: [TYPES_REFERENCE],
        },
        exclude: [".qjsfx", output],
    };

    return JSON.stringify(config, null, 4) + "\n";
}

/**
 * True when the entry 'entry' of compilerOptions.types names the typings
 * folder (".qjsfx/types", "./.qjsfx/types/", ".\\.qjsfx\\types").
 */
function namesTypesFolder(entry) {
    // '/' separators, without leading "./" nor trailing '/'
    const withSlashes = String(entry).replace(/\\/g, "/");
    const normalized = withSlashes.replace(/^(\.\/)+/, "").replace(/\/+$/, "");
    return normalized === TYPES_FOLDER;
}

/**
 * What to add to the configuration 'config' (parsed, from 'file') so that
 * VS Code sees the typings: { warning, fix } (a sentence, and the JSON text
 * to add, to copy as it is), or null when nothing is missing.
 */
function missingSetting(config, file) {
    const options = config.compilerOptions ?? {};

    // no types at all: the whole setting is missing
    if (!Array.isArray(options.types)) {
        return { warning: `add to compilerOptions in ${file}:`, fix: `"types": ["${TYPES_REFERENCE}"]` };
    }

    // types without the folder: its entry is missing
    const namesFolder = options.types.some(namesTypesFolder);
    if (!namesFolder) {
        return { warning: `add to compilerOptions.types in ${file}:`, fix: `"${TYPES_REFERENCE}"` };
    }

    return null;
}

/**
 * Writes the typings in the project in 'directory' (its output folder is
 * 'output', relative), with those of the plugins 'plugins' declares (name ->
 * version). Returns { file, configWritten, warning, fix, missingPlugins }:
 *   - file: the index.d.ts written;
 *   - configWritten: the jsconfig.json written, or null when the project
 *     had a configuration;
 *   - warning: a sentence when that configuration hides the typings (also
 *     when it cannot be read: VS Code would not read it either), or null;
 *   - fix: the JSON text to add to it, or null;
 *   - missingPlugins: the plugins whose typings are not next to the tool.
 */
export function writeTypings(directory, output, plugins) {
    // the declarations, in .qjsfx/types
    const folder = join(directory, TYPES_FOLDER);
    fs.mkdirSync(folder, { recursive: true });
    const file = join(folder, "index.d.ts");
    const ofPlugins = pluginTypings(plugins);
    writeIfChanged(file, typingsText(ofPlugins.found));
    const written = { file, configWritten: null, warning: null, fix: null, missingPlugins: ofPlugins.missing };

    // the configuration of the project: read it, or write one
    const existing = CONFIG_FILES.map(name => join(directory, name)).find(path => fs.existsSync(path));
    if (existing === undefined) {
        const configFile = join(directory, CONFIG_FILES[0]);
        fs.writeFileSync(configFile, defaultConfig(output));
        return { ...written, configWritten: configFile };
    }

    // an existing one must name the folder in its types
    let config;
    try {
        config = parseJsonc(fs.readFileSync(existing, "utf8"));
    } catch (error) {
        return { ...written, warning: `${existing} cannot be read (${error.message}).` };
    }

    // a warning and its fix when it does not
    const missing = missingSetting(config, existing);
    if (missing === null) {
        return written;
    }

    return { ...written, warning: missing.warning, fix: missing.fix };
}
