/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The fixes of engine change AB (doc/engine-changes.md): defects of QuickJS
// 2026-06-04 fixed upstream until 2026-11-28 or found by PrimJS, each shown
// by the JS that showed it. Taken from qjsx (tests/upstream.test.js), with
// two differences:
//   - the ones reached only when memory runs out (Promise.withResolvers,
//     build_backtrace, \p{Script}, a jsbind method made on first read, the
//     RegExp compiler) are not played, as in qjsx; nor the sizes that
//     wrapped around on a 32-bit device: qjsfx runs on 64 bits, they would
//     allocate gigabytes;
//   - qjsfx-run has no compiler (no new Function): the class elements after
//     a line break are written in this file, compiled by the tool.
import { Tests } from "test/assert";
import { first, second, third } from "./exports.js";

const t = new Tests("upstream");

// ### Memory safety reachable from JS ##########################################

/**
 * A length-tracking view of a buffer that shrank: its length of now.
 */
function shrunkView() {
    const buffer = new ArrayBuffer(4096, { maxByteLength: 4096 });
    const view = new Uint8Array(buffer);
    buffer.resize(16);
    crypto.getRandomValues(view);
    t.equal("a view of a shrunk buffer: crypto.getRandomValues writes its 16 bytes, not 4096", view.length, 16);
}

/**
 * Deep chains of built-in iterators and of bound functions: a stack
 * overflow thrown, no crash.
 */
function deepChains() {
    // a chain of iterator helpers
    let iterator = [1, 2, 3].values();
    for (let i = 0; i < 200000; i++) {
        iterator = iterator.drop(0);
    }

    t.throws("a chain of 200000 iterator helpers: a stack overflow error", () => iterator.next(), null, "stack");

    // a chain of bound functions in instanceof
    let bound = function () {};
    for (let i = 0; i < 200000; i++) {
        bound = bound.bind(null);
        // its name reset: each bind names it "bound " + the name it binds
        Object.defineProperty(bound, "name", { value: "" });
    }

    t.throws("instanceof through 200000 bound functions: a stack overflow error", () => ({}) instanceof bound, null, "stack");
}

/**
 * JSON.stringify with a rope string (made by a concatenation) as its space.
 */
function ropeSpace() {
    const space = "x".repeat(600) + "y".repeat(600);
    t.equal("JSON.stringify: a concatenated space gives its first 10 characters",
        JSON.stringify({ a: 1 }, null, space), '{\nxxxxxxxxxx"a": 1\n}');
}

/**
 * A reentrant next() of an array iterator through a Proxy.
 */
function reentrantIterator() {
    let isFirst = true;
    let iterator;
    const proxy = new Proxy([], {
        get(target, key) {
            if (key === "length" && isFirst) {
                isFirst = false;
                iterator.next();
            }
            return 0;
        },
    });

    iterator = [].values.call(proxy);
    const result = iterator.next();
    t.check("an array iterator ended by a reentrant next(): done, nothing freed in use", result.done === true);
}

/**
 * The iterator of a dense array reads it directly (no reference held): the
 * same steps as through the guarded path.
 */
function denseArrayIterator() {
    t.equal("keys() of a dense array", [...["a", "b"].keys()].join(), "0,1");
    t.equal("entries() of a dense array", JSON.stringify([...["a", "b"].entries()]), '[[0,"a"],[1,"b"]]');

    // grows while iterated
    const growing = [1, 2];
    const seenGrowing = [];
    for (const value of growing) {
        seenGrowing.push(value);
        if (value < 4) {
            growing.push(value + 2);
        }
    }

    t.equal("an array that grows while iterated: the elements added are seen", seenGrowing.join(), "1,2,3,4,5");

    // shrinks while iterated
    const shrinking = [1, 2, 3, 4];
    const seenShrinking = [];
    for (const value of shrinking) {
        seenShrinking.push(value);
        shrinking.pop();
    }

    t.equal("an array that shrinks while iterated: stops at its new end", seenShrinking.join(), "1,2");

    // holes past its elements (a longer length): read through the prototype
    const holes = [1];
    holes.length = 3;
    Object.defineProperty(Array.prototype, 2, { get: () => "from the prototype", configurable: true });
    const seenHoles = [...holes];
    delete Array.prototype[2];
    t.equal("holes after the elements: undefined, then a getter of the prototype",
        JSON.stringify(seenHoles), '[1,null,"from the prototype"]');

    // no longer dense in the middle of the iteration
    const sparse = [1, 2, 3];
    const seenSparse = [];
    for (const value of sparse) {
        seenSparse.push(value);
        if (value === 1) {
            sparse[100] = 4;
            sparse.length = 3;
        }
    }

    t.equal("an array made sparse while iterated: the same elements", seenSparse.join(), "1,2,3");
}

// ### Wrong results #############################################################

// A getter and a static method whose name comes after a line break: before
// AB the compiler took "get" and "static" for fields there.
class LineBreakGetter {
    get
    value() {
        return 1;
    }
}

class LineBreakStatic {
    static
    make() {
        return 2;
    }
}

/**
 * The parser and the operators: class elements after a line break, the
 * spread of a string, exports by destructuring, BigInt against float.
 */
function parserAndOperators() {
    // class elements after a line break
    t.equal("class { get <line break> value() }: a getter", new LineBreakGetter().value, 1);
    t.equal("class { static <line break> make() }: a static method", LineBreakStatic.make(), 2);

    // the spread of a string
    t.equal('{..."ab"} has the characters', JSON.stringify({ ..."ab" }), '{"0":"a","1":"b"}');

    // exports by destructuring (also kept by the pruning of the build)
    t.equal("export const [a, b] = ... and export const { c } = ... are exported", `${first},${second},${third}`, "1,2,3");

    // a negative BigInt against a negative float
    t.equal("-0.5 < -1n is false", -0.5 < -1n, false);
    t.equal("-1n > -0.5 is false", -1n > -0.5, false);
    t.equal("-2147483648 < -1n is true", -2147483648 < -1n, true);
}

/**
 * Array lengths: truncation of holes, a negative length, fromIndex that
 * adds elements.
 */
function arrayLengths() {
    // an array of holes truncated, then written past the end
    const array = [0, 1, 2, 3, 4, 5, 6, 7];
    array[10] = 1;
    array.length = 0;
    array[10] = 2;
    t.equal("a sparse array truncated then written: its length", array.length, 11);
    t.equal("... and its elements", array.toString(), ",,,,,,,,,,2");

    // {length: -1} is an empty array-like
    const negativeLength = Array.prototype.values.call({ length: -1 });
    t.equal("the iterator of {length: -1} is empty (was 2^32 - 1 steps)", negativeLength.next().done, true);

    // includes / indexOf do not search what fromIndex's valueOf added
    let searched = [4, 2, null];
    const addingIndex = {
        valueOf() {
            searched.push(1.25);
            return 0;
        },
    };
    t.equal("indexOf: an element added by fromIndex is not found", searched.indexOf(1.25, addingIndex), -1);
    searched = [4, 2, null];
    t.equal("includes: the same", searched.includes(1.25, addingIndex), false);
}

export function load() {
    shrunkView();
    deepChains();
    ropeSpace();
    reentrantIterator();
    denseArrayIterator();
    parserAndOperators();
    arrayLengths();
    t.done();
}
