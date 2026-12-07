/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// BigInt.asUintN and BigInt.asIntN (engine change AA, doc/engine-changes.md):
// each compared with the modular arithmetic they are defined by, for short
// and long values, positive and negative, at widths around the limbs (32 and
// 64 bits), plus the cases of upstream issue #557 and a width past the
// largest BigInt. Taken from qjsx (tests/bigint.test.js).
import { Tests } from "test/assert";

const t = new Tests("bigint");

/**
 * asUintN by definition: value modulo 2^bits, in 0 .. 2^bits - 1.
 */
function unsignedOf(bits, value) {
    const span = 1n << BigInt(bits);
    return ((value % span) + span) % span;
}

/**
 * asIntN by definition: the same, then the upper half taken as negative.
 */
function signedOf(bits, value) {
    const span = 1n << BigInt(bits);
    const unsigned = unsignedOf(bits, value);
    const isUpperHalf = unsigned >= span / 2n;
    return isUpperHalf ? unsigned - span : unsigned;
}

/**
 * 'actual' must be the BigInt 'expected' (t.equal prints its values with
 * JSON, which refuses BigInts).
 */
function equalBig(label, actual, expected) {
    t.check(label, actual === expected, `${actual}, expected ${expected}`);
}

// the values: around 0, the limbs, and long ones of both signs
const VALUES = [0n, 1n, -1n, 2n, -2n, 255n, -256n, 1n << 31n, -(1n << 31n), (1n << 32n) - 1n, 1n << 32n,
    -(1n << 32n), 1n << 63n, -(1n << 63n), (1n << 64n) - 1n, 1n << 64n, -(1n << 64n), (1n << 64n) + (1n << 63n),
    -((1n << 100n) + 12345n), (1n << 130n) - 7n, -(1n << 130n), 0x123456789abcdef0123456789abcdefn];
const WIDTHS = [1, 7, 8, 31, 32, 33, 63, 64, 65, 96, 127, 128, 129, 200];

export function load() {
    // every value at every width, against the definitions
    let wrongUnsigned = 0;
    let wrongSigned = 0;

    for (const value of VALUES) {
        for (const bits of WIDTHS) {
            const unsigned = BigInt.asUintN(bits, value);
            if (unsigned !== unsignedOf(bits, value)) {
                wrongUnsigned++;
                console.error(`asUintN(${bits}, ${value}) = ${unsigned}, expected ${unsignedOf(bits, value)}`);
            }

            const signed = BigInt.asIntN(bits, value);
            if (signed !== signedOf(bits, value)) {
                wrongSigned++;
                console.error(`asIntN(${bits}, ${value}) = ${signed}, expected ${signedOf(bits, value)}`);
            }
        }
    }

    const cases = VALUES.length * WIDTHS.length;
    t.equal(`asUintN: ${cases} values and widths as the modular arithmetic`, wrongUnsigned, 0);
    t.equal(`asIntN: ${cases} values and widths as the modular arithmetic`, wrongSigned, 0);

    // the cases of upstream issue #557
    equalBig("asUintN(64, -1n) is 2^64 - 1 (was -1n)", BigInt.asUintN(64, -1n), 18446744073709551615n);
    equalBig("asUintN(64, 2^63) is 2^63", BigInt.asUintN(64, 2n ** 63n), 9223372036854775808n);
    equalBig("asUintN(64, 2^64 - 1) is itself", BigInt.asUintN(64, 2n ** 64n - 1n), 18446744073709551615n);
    equalBig("asUintN(64, -2^64) is 0", BigInt.asUintN(64, -(1n << 64n)), 0n);

    // width 0, and a width past the largest BigInt for a negative value
    equalBig("asUintN(0, x) is 0", BigInt.asUintN(0, -5n), 0n);
    equalBig("asIntN(0, x) is 0", BigInt.asIntN(0, 5n), 0n);
    equalBig("asIntN at a huge width: the value itself", BigInt.asIntN(1 << 30, -5n), -5n);
    equalBig("asUintN at a huge width of a positive value: itself", BigInt.asUintN(1 << 30, 5n), 5n);
    t.throws("asUintN at a huge width of a negative value: a RangeError, not a crash",
        () => BigInt.asUintN(1 << 30, -5n), "RangeError", "too large");

    t.check("the result is a BigInt", typeof BigInt.asUintN(8, 300n) === "bigint");
    t.done();
}
