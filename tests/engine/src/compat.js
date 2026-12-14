/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The checks of qjsx's tests (its tests/assert.js), over the library "test":
// the tests of the engine changes taken from qjsx (numbers.js, fused.js,
// tdz.js) keep their text. equal() compares with Object.is (so -0 is not +0
// and NaN is NaN), as qjsx's does.
import { Tests } from "test/assert";

export const t = new Tests("engine");

/**
 * 'condition' must be true; 'message' says which check failed.
 */
export function check(condition, message) {
    t.check(message, condition);
}

/**
 * 'actual' must be the same value as 'expected' (Object.is).
 */
export function equal(actual, expected, message) {
    const same = Object.is(actual, expected);
    t.check(message, same, `expected ${String(expected)}, got ${String(actual)}`);
}

/**
 * 'run' must throw an error whose "name: message" matches 'pattern'.
 * Returns the error (undefined when none was thrown).
 */
export function throws(run, pattern, message) {
    try {
        run();
    } catch (error) {
        const text = `${error.name}: ${error.message}`;
        t.check(message, pattern.test(text), `unexpected error "${text}"`);
        return error;
    }

    t.check(message, false, "no error thrown");
    return undefined;
}
