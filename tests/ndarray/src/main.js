/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of qjsfx/ndarray (app/ndarray_module.cpp, common/runtime/ndarray.*):
// making arrays, reading them, their views sharing memory, copies, what is
// refused, dispose().
import { NDArray } from "qjsfx/ndarray";
import { Tests } from "test/assert";

const t = new Tests("ndarray");

/**
 * Making arrays: new NDArray, NDArray.from of lists and of typed arrays.
 */
function making() {
    const image = new NDArray([4, 6, 3], "uint8");
    t.equal("shape", [...image.shape], [4, 6, 3]);
    t.equal("dtype", image.dtype, "uint8");
    t.equal("ndim", image.ndim, 3);
    t.equal("size", image.size, 72);
    t.equal("strides", [...image.strides], [18, 3, 1]);
    t.check("contiguous", image.contiguous);
    t.check("data is a Uint8Array", image.data instanceof Uint8Array);
    t.equal("zeros", image.data.reduce((a, b) => a + b, 0), 0);
    t.check("the same data at each read", image.data === image.data);
    t.check("shape frozen", Object.isFrozen(image.shape));
    t.equal("toString", String(image), "NDArray(4, 6, 3) uint8");

    const floats = new NDArray([2, 3], "float32");
    t.check("float32: a Float32Array", floats.data instanceof Float32Array);
    t.equal("float32: strides", [...floats.strides], [12, 4]);
    t.check("float16: a Float16Array", new NDArray([2], "float16").data instanceof Float16Array);

    const K = NDArray.from([[800, 0, 640], [0, 800, 360], [0, 0, 1]], "float64");
    t.equal("from lists: shape", [...K.shape], [3, 3]);
    t.equal("from lists: numbers", K.toArray(), [[800, 0, 640], [0, 800, 360], [0, 0, 1]]);
    t.equal("from lists: converted as a typed array", NDArray.from([300, -1, 2.7], "uint8").toArray(), [44, 255, 2]);

    const typed = NDArray.from(new Int16Array([1, -2, 3, -4, 5, -6]), [2, 3]);
    t.equal("from a typed array: dtype", typed.dtype, "int16");
    t.equal("from a typed array: numbers", typed.toArray(), [[1, -2, 3], [-4, 5, -6]]);

    const source = new Float32Array([1, 2]);
    const fromSource = NDArray.from(source, [2]);
    source[0] = 9;
    t.equal("from a typed array: copied", fromSource.data[0], 1);
}

/**
 * Views: regions and channels share the memory; reshape.
 */
function views() {
    const image = new NDArray([4, 6, 4], "uint8");
    const pixels = image.data;
    for (let i = 0; i < pixels.length; i++) {
        pixels[i] = i % 256;
    }

    const part = image.region({ x: 2, y: 1, width: 3, height: 2 });
    t.equal("region: shape", [...part.shape], [2, 3, 4]);
    t.equal("region: strides of its image", [...part.strides], [24, 4, 1]);
    t.check("region: not contiguous", !part.contiguous);
    t.equal("region: its first pixel", part.toArray()[0][0], [32, 33, 34, 35]);
    t.throws("region: no data", () => part.data, "Error", "copy()");

    const packed = part.copy();
    t.check("copy: contiguous", packed.contiguous);
    t.equal("copy: the same numbers", packed.toArray(), part.toArray());

    packed.data[0] = 200;
    t.equal("copy: its own memory", image.data[32], 32);

    const red = image.channel("red");
    t.equal("channel: shape", [...red.shape], [4, 6]);
    t.equal("channel: its numbers", red.toArray()[1][2], 32);
    t.equal("channel by index", image.channel(3).toArray()[0][1], 7);

    const wide = new NDArray([4, 6, 4], "uint8");
    wide.region({ x: 1, y: 1, width: 1, height: 1 }).copy();
    const flat = wide.reshape([-1]);
    t.equal("reshape: -1 computed", [...flat.shape], [96]);
    flat.data[5] = 77;
    t.equal("reshape: shares the memory", wide.data[5], 77);
    t.equal("reshape: two dimensions", [...wide.reshape([24, 4]).shape], [24, 4]);
}

/**
 * What is refused.
 */
function refusals() {
    t.throws("no dtype", () => new NDArray(/** @type {any} */ ([2, 2])), "TypeError", "dtype");
    t.throws("an unknown dtype", () => new NDArray([2], /** @type {any} */ ("uint32")), "TypeError", "uint32");
    t.throws("a size of 0", () => new NDArray([2, 0], "uint8"), "RangeError");
    t.throws("a size not an integer", () => new NDArray([2.5], "uint8"), "TypeError");
    t.throws("too large", () => new NDArray([65536, 65536], "uint8"), "RangeError", "2 GB");
    t.throws("too many dimensions", () => new NDArray([1, 1, 1, 1, 1, 1, 1, 1, 1], "uint8"), "RangeError");

    const image = new NDArray([4, 6, 3], "uint8");
    t.throws("region outside", () => image.region({ x: 4, y: 0, width: 3, height: 1 }), "RangeError");
    t.throws("region without its height", () => image.region(/** @type {any} */ ({ x: 0, y: 0, width: 3 })), "RangeError");
    t.throws("no alpha channel", () => image.channel("alpha"), "RangeError");
    t.throws("an unknown channel name", () => image.channel(/** @type {any} */ ("cyan")), "TypeError");
    t.throws("a channel of a gray image", () => new NDArray([2, 2], "uint8").channel("red"), "RangeError");
    t.throws("reshape of another size", () => image.reshape([5, 5]), "RangeError");
    t.throws("reshape of a view", () => image.region({ x: 1, y: 0, width: 2, height: 2 }).reshape([-1]), "Error", "copy()");
    t.throws("from uneven lists", () => NDArray.from([[1, 2], [3]], "uint8"), "RangeError", "uneven");
    t.throws("from lists of strings", () => NDArray.from(/** @type {any} */ ([["a"]]), "uint8"), "TypeError");
    t.throws("from lists without dtype", () => NDArray.from([1, 2], /** @type {any} */ (undefined)), "TypeError");
    t.throws("from a typed array of another size", () => NDArray.from(new Uint8Array(5), [2, 2]), "RangeError");
}

/**
 * dispose(): the array unusable, its data emptied, its views alive.
 */
function disposing() {
    const image = new NDArray([2, 2, 4], "uint8");
    const pixels = image.data;
    pixels[0] = 5;
    const view = image.region({ x: 0, y: 0, width: 1, height: 1 });
    image.dispose();
    t.equal("dispose: data emptied", pixels.length, 0);
    t.throws("dispose: then unusable", () => image.shape, "Error", "disposed");
    t.equal("dispose: twice", image.dispose(), undefined);
    t.equal("dispose: its views keep the memory", view.toArray()[0][0][0], 5);
    t.equal("dispose: toString", String(image), "NDArray (disposed)");
}

export function load() {
    making();
    views();
    refusals();
    disposing();
    t.done();
}
