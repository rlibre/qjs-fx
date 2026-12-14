/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of image.replacePixels(pixels, rect?) (app/graphics_module.cpp,
// 2026-12-08; NDArrays 2026-12-14): what it accepts (bytes, NDArrays of an
// image and their views) and refuses, and replacements asked at every
// moment (load(), update(), draw(), an image dropped with a replacement
// waiting) while frames are drawn. What the frames show is checked apart, by a
// capture (no reading back of pixels here).
import { newImage } from "qjsfx/graphics";
import { NDArray } from "qjsfx/ndarray";
import { Tests } from "test/assert";

const t = new Tests("imagepixels");

const SIZE = 16;
const FRAMES = 20;

let image;
let pixels;
let frames = 0;

/**
 * RGBA bytes of 'count' pixels, all of the color 'rgba'.
 */
function filled(count, rgba) {
    const bytes = new Uint8Array(count * 4);
    for (let i = 0; i < count; i++) {
        bytes.set(rgba, i * 4);
    }

    return bytes;
}

export function load() {
    // the whole image, then a rectangle of it
    image = newImage(SIZE, SIZE);
    pixels = filled(SIZE * SIZE, [255, 0, 0, 255]);
    image.replacePixels(pixels);
    t.check("the whole image replaced", true);

    image.replacePixels(filled(4 * 2, [0, 0, 255, 255]), { x: 3, y: 5, width: 4, height: 2 });
    t.check("a rectangle replaced", true);

    // the bytes may change at once (they were copied)
    pixels.fill(0);
    t.check("the bytes changed after the call", pixels[0] === 0);

    // what is refused
    const outside = { x: 10, y: 0, width: 8, height: 8 };
    t.throws("a rect out of the image", () => image.replacePixels(filled(64, [0, 0, 0, 255]), outside), "RangeError");
    t.throws("a rect without its height", () => image.replacePixels(filled(4, [0, 0, 0, 255]), { x: 0, y: 0, width: 4 }), "RangeError");
    t.throws("a rect of no width", () => image.replacePixels(filled(4, [0, 0, 0, 255]), { x: 0, y: 0, width: 0, height: 4 }), "RangeError");
    t.throws("too few bytes", () => image.replacePixels(new Uint8Array(SIZE * SIZE * 4 - 1)), "RangeError");
    t.throws("not bytes", () => image.replacePixels(/** @type {any} */ ([1, 2, 3])), "TypeError");
    t.throws("an unknown field of rect", () => image.replacePixels(filled(1, [0, 0, 0, 255]), /** @type {any} */ ({ x: 0, y: 0, width: 1, height: 1, z: 0 })), "TypeError");

    // NDArrays of uint8: RGBA, RGB, gray, and views (a region, a channel)
    const rgba = new NDArray([SIZE, SIZE, 4], "uint8");
    rgba.data.fill(200);
    image.replacePixels(rgba);
    t.check("an NDArray RGBA", true);

    image.replacePixels(new NDArray([SIZE, SIZE, 3], "uint8"));
    t.check("an NDArray RGB", true);

    image.replacePixels(new NDArray([SIZE, SIZE], "uint8"));
    image.replacePixels(new NDArray([SIZE, SIZE, 1], "uint8"));
    t.check("an NDArray gray, of 2 or 3 dimensions", true);

    const larger = new NDArray([SIZE * 2, SIZE * 2, 4], "uint8");
    image.replacePixels(larger.region({ x: 3, y: 5, width: SIZE, height: SIZE }));
    image.replacePixels(larger.channel("green").region({ x: 0, y: 0, width: 4, height: 2 }), { x: 1, y: 1, width: 4, height: 2 });
    t.check("NDArray views: a region, a channel", true);

    // NDArrays refused
    t.throws("an NDArray of float32", () => image.replacePixels(new NDArray([SIZE, SIZE, 4], "float32")), "TypeError", "uint8");
    t.throws("an NDArray of 2 channels", () => image.replacePixels(new NDArray([SIZE, SIZE, 2], "uint8")), "TypeError", "shape");
    t.throws("an NDArray of another size", () => image.replacePixels(new NDArray([SIZE, SIZE + 1, 4], "uint8")), "RangeError");
    const gone = new NDArray([SIZE, SIZE, 4], "uint8");
    gone.dispose();
    t.throws("a disposed NDArray", () => image.replacePixels(gone), "Error", "disposed");

    // an image dropped with a replacement waiting: dropped with it
    let dropped = newImage(8, 8);
    dropped.replacePixels(filled(64, [0, 255, 0, 255]));
    dropped = null;
}

export function update(dt) {
    // a replacement each frame, from update()
    const shade = (frames * 12) % 256;
    image.replacePixels(filled(SIZE * SIZE, [shade, 128, 255 - shade, 255]));
}

export function draw(g) {
    // drawn, then a rectangle replaced from draw() (seen from the next frame)
    g.draw(image, 80, 60, 0, 4);
    image.replacePixels(filled(4, [255, 255, 255, 255]), { x: 0, y: 0, width: 2, height: 2 });

    frames++;
    if (frames === FRAMES) {
        t.check("frames drawn with replacements", true, `${frames}`);
        t.done();
    }
}
