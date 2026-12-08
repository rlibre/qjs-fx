/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of the engine change AC (from qjsx, 2026-12-08: doc/engine-changes.md):
// the compiler computes '!', the comparisons and the booleans of constants,
// and a top-level boolean 'const' is replaced by its value, so that
// 'if (DEBUG)' with DEBUG false leaves the package. What the program sees
// must not change: the values, their types, the branches taken (the
// bytecode itself is checked by qjsx's tests, which run the compiler).
import { Tests } from "test/assert";

const t = new Tests("constfold");

const DELAY = 500;
const LABEL = "pin-16";
const DEBUG = false;
const VERBOSE = !DEBUG;
const HIGH = DELAY > 1000;
const SAME = LABEL === "pin-16";
const LEVEL = 2;

let calls = 0;

/**
 * A branch that must never run, and one that must.
 */
function branches() {
    if (DEBUG) {
        calls += 100;
    }

    if (LEVEL > 2) {
        calls += 10;
    }

    if (VERBOSE) {
        calls += 1;
    }

    return calls;
}

/**
 * A function declared in a dead branch: absent, as if never written.
 */
function deadDeclaration() {
    if (DEBUG) {
        function hidden() {
            return 1;
        }

        return hidden();
    }

    return typeof hidden;
}

export function load() {
    t.equal("boolean constants, '!' and comparisons", [DEBUG, VERBOSE, HIGH, SAME], [false, true, false, true]);
    t.equal("typeof a boolean constant", typeof DEBUG, "boolean");
    t.equal("only the live branch runs", branches(), 1);
    t.equal("'!' of a computed comparison", !(DELAY > 100), false);
    t.equal("a declaration in a dead branch", deadDeclaration(), "undefined");
    t.done();
}
