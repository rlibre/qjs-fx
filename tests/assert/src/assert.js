/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The checks of the tests of qjsfx (library "test", module "test/assert";
// tests/run-tests.sh makes it and runs each test with qjsfx-run --exit). A
// test makes a Tests, checks what it computes, then ends with its exit code:
//
//   import { Tests } from "test/assert";
//   const t = new Tests("math3d");
//   t.equal("identity", identity(m)[0], 1);
//   t.near("product", value, 0.5, 1e-6);
//   t.throws("bad matrix", () => multiply(m, m, [1]), "TypeError");
//   t.done();                      // prints the count, process.exit(0 or 1)
//
// A failed check prints one line "FAIL <test>: <label>: <why>"; a check that
// passes prints nothing.

export class Tests {
    /**
     * The checks of the test 'name'.
     */
    constructor(name) {
        this.name = name;
        this.passed = 0;
        this.failed = 0;
    }

    /**
     * 'condition' must be true; 'why' is printed when it is not.
     */
    check(label, condition, why = "false") {
        if (condition) {
            this.passed++;
            return true;
        }

        this.failed++;
        console.error(`FAIL ${this.name}: ${label}: ${why}`);
        return false;
    }

    /**
     * 'actual' must be 'expected' (===, or the same JSON for arrays and
     * objects).
     */
    equal(label, actual, expected) {
        const same = actual === expected || (typeof actual === "object" && actual !== null
            && JSON.stringify(actual) === JSON.stringify(expected));
        return this.check(label, same, `${JSON.stringify(actual)}, expected ${JSON.stringify(expected)}`);
    }

    /**
     * 'actual' must be within 'tolerance' of 'expected' (numbers, or arrays of
     * numbers).
     */
    near(label, actual, expected, tolerance = 1e-6) {
        const actuals = typeof actual === "number" ? [actual] : Array.from(actual);
        const expecteds = typeof expected === "number" ? [expected] : Array.from(expected);
        const close = actuals.length === expecteds.length
            && actuals.every((value, i) => Math.abs(value - expecteds[i]) <= tolerance);
        return this.check(label, close, `${JSON.stringify(actuals)}, expected ${JSON.stringify(expecteds)} ± ${tolerance}`);
    }

    /**
     * 'action' must throw an error named 'errorName' (e.g. "TypeError"; any
     * when null) whose message holds 'messagePart' (when given).
     */
    throws(label, action, errorName = null, messagePart = null) {
        try {
            action();
        } catch (error) {
            const rightName = errorName === null || error.name === errorName;
            const rightMessage = messagePart === null || String(error.message).includes(messagePart);
            return this.check(label, rightName && rightMessage, `threw ${error.name}: ${error.message}`);
        }

        return this.check(label, false, "did not throw");
    }

    /**
     * Prints the count and ends the program: exit code 0 when every check
     * passed, 1 else.
     */
    done() {
        const total = this.passed + this.failed;
        console.log(`${this.name}: ${this.passed}/${total} passed`);
        process.exit(this.failed === 0 ? 0 : 1);
    }
}
