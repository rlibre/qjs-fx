/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of the pruning of unused declarations by `qjsfx build`: what the
// program uses through each way of importing and exporting again is kept
// and works. What is left out is checked by tests/run-tests.sh, against
// expected-left-out.txt (the lines the build prints).
import { Tests } from "test/assert";
import { used, Other, fallback } from "./mid.js";
import { usedAgain, fromStar } from "./reexport.js";
import * as whole from "./whole.js";
import "./side.js";

const t = new Tests("prune");

export function load() {
    // imported then exported again, renamed, default exported by its name
    t.equal("imported then exported again", used(), "used");
    t.equal("renamed with 'as'", new Other().name(), "renamed");
    t.equal("default exported again by its name", fallback(), "default");

    // exported again without an import: renamed, then "export *"
    t.equal("export { x as y } from", usedAgain(), "used");
    t.equal("export * from", fromStar(), "from star");

    // a namespace keeps all its names, even those read by a computed name
    const name = ["sec", "ond"].join("");
    t.equal("namespace: all its names", Object.keys(whole).sort(), ["first", "second"]);
    t.equal("namespace: a name read at run time", whole[name](), "second");

    // a module imported for its effect only
    t.check("side effect kept", globalThis.pruneSideEffect === true);
    t.done();
}
