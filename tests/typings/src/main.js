/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of the drift between the typings and the modules: the typings that
// `qjsfx build` wrote for this project (.qjsfx/types/index.d.ts, imported as
// bytes) declare, for each module, the functions, classes and constants it
// exports; each is compared with what the module exports at run time, both
// ways (a name declared and not exported, a name exported and not
// declared). Types and interfaces have nothing at run time: not compared.
import { Tests } from "test/assert";
import * as audio from "qjsfx/audio";
import * as camera from "qjsfx/camera";
import * as graphics from "qjsfx/graphics";
import * as input from "qjsfx/input";
import * as math3d from "qjsfx/math3d";
import * as ndarray from "qjsfx/ndarray";
import * as path from "stdlib/path";
import * as ui from "stdlib/ui";
import * as crypto from "sys/crypto";
import * as fs from "sys/fs";
import * as info from "sys/info";
import typingsFile from "../.qjsfx/types/index.d.ts" with { type: "bytes" };

const t = new Tests("typings");

// The modules compared, by the name the typings declare them under.
const MODULES = {
    "qjsfx/audio": audio,
    "qjsfx/camera": camera,
    "qjsfx/graphics": graphics,
    "qjsfx/input": input,
    "qjsfx/math3d": math3d,
    "qjsfx/ndarray": ndarray,
    "stdlib/path": path,
    "stdlib/ui": ui,
    "sys/crypto": crypto,
    "sys/fs": fs,
    "sys/info": info,
};

// A declaration with something at run time, at the top level of a module
// block: "function x", "class X", "const x" (an "export" before them
// allowed); its name in the second group.
const DECLARATION = /^\s*(?:export\s+)?(?:declare\s+)?(function|class|const|let|var|namespace|enum)\s+([A-Za-z_$][\w$]*)/;

// "export default name;": that declaration is the module's default export
// (stdlib/path types its default object so).
const DEFAULT_EXPORT = /^\s*export\s+default\s+([A-Za-z_$][\w$]*)\s*;/;

/**
 * 'text' without its comments (/* *\/ and //), the line breaks kept so that
 * the lines stay the same; strings are not read (the typings have no "//"
 * nor "/*" inside a string at the top level of a block).
 */
function withoutComments(text) {
    return text.replace(/\/\*[\s\S]*?\*\//g, match => match.replace(/[^\n]/g, " "))
               .replace(/\/\/[^\n]*/g, "");
}

/**
 * The names declared at the top level of each `declare module "name" { }`
 * of 'text' (comments already removed): { name: Set of names }; a name given
 * by "export default name;" counts as "default".
 */
function declaredNames(text) {
    const modules = {};
    const lines = text.split("\n");
    let current = null;     // the module whose block we are in; null: none
    let depth = 0;          // braces open inside it

    for (const line of lines) {
        // a module block starts
        const start = /^declare module "([^"*]+)"\s*\{/.exec(line);
        if (current === null && start !== null) {
            current = start[1];
            modules[current] = new Set();
            depth = 1;
            continue;
        }

        if (current === null) {
            continue;
        }

        // a declaration at its top level, then the braces of the line
        const declaration = depth === 1 ? DECLARATION.exec(line) : null;
        if (declaration !== null) {
            modules[current].add(declaration[2]);
        }

        const defaultExport = depth === 1 ? DEFAULT_EXPORT.exec(line) : null;
        if (defaultExport !== null) {
            modules[current].delete(defaultExport[1]);
            modules[current].add("default");
        }

        for (const character of line) {
            if (character === "{") {
                depth++;
            } else if (character === "}") {
                depth--;
            }
        }

        if (depth === 0) {
            current = null;
        }
    }

    return modules;
}

export function load() {
    const text = withoutComments(new TextDecoder().decode(typingsFile));
    const declared = declaredNames(text);

    // every module compared is declared, then compared both ways
    for (const [name, namespace] of Object.entries(MODULES)) {
        const names = declared[name];
        t.check(`${name}: declared in the typings`, names !== undefined);
        if (names === undefined) {
            continue;
        }

        const exported = Object.keys(namespace);
        const notExported = [...names].filter(key => !exported.includes(key)).sort();
        const notDeclared = exported.filter(key => !names.has(key)).sort();
        t.equal(`${name}: declared, not exported`, notExported, []);
        t.equal(`${name}: exported, not declared`, notDeclared, []);
    }

    // and no module declared that is not compared here (a new one added)
    const named = Object.keys(declared).sort();
    t.equal("the modules declared are the ones compared", named, Object.keys(MODULES).sort());
    t.done();
}
