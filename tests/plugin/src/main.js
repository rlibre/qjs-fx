/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of the plugins (common/runtime/plugins.cpp, plugins/sdk): the plugin
// of the tests "test-hello" 1.2 (tests/plugins/test-hello), declared "1.0"
// and granted, loaded from bin/<config>/plugins at the import. Its
// functions, its class and its errors go through the table of the engine.
// What is refused (a plugin missing, too old, not granted, built for another
// engine) is checked by tests/run-tests.sh with tests/plugins/<case>.
import { add, greet, fail, endedPrograms, Counter } from "plugin/test-hello";
import { Tests } from "test/assert";

const t = new Tests("plugin");

export function load() {
    // functions: numbers and strings both ways
    t.equal("add", add(2, 3.5), 5.5);
    t.equal("greet", greet("qjsfx"), "hello, qjsfx");
    t.equal("no program ended yet", endedPrograms(), 0);

    // a class of the plugin
    const counter = new Counter(41);
    t.equal("its property", counter.value, 41);
    t.equal("its method", counter.increment(), 42);
    t.check("instanceof", counter instanceof Counter);

    // its errors, as those of the engine's functions
    t.throws("an error thrown by the plugin", () => fail(), "RangeError", "asked to");
    t.throws("a conversion refused", () => add(/** @type {any} */ ("two"), 3), "TypeError");

    t.done();
}
