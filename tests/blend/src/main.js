/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of g.blend(mode) (app/graphics_module.cpp, 2026-12-08): the modes it
// takes and refuses, push() and pop() with a mode changed, shapes, images
// and text drawn in each mode over several frames. What the frames show is
// checked apart, by a capture (no reading back of pixels here).
import { newImage } from "qjsfx/graphics";
import { Tests } from "test/assert";

const t = new Tests("blend");

const FRAMES = 10;

let image;
let frames = 0;

export function load() {
    image = newImage(4, 4, new Uint8Array(4 * 4 * 4).fill(200));
}

export function draw(g) {
    // each mode, with a shape and an image
    for (const mode of ["alpha", "add", "multiply"]) {
        g.blend(mode);
        g.color(0.8, 0.4, 0.2, 0.7);
        g.rectangle(10, 10, 60, 40, 6);
        g.draw(image, 100, 60, 0, 4);
    }

    // a mode changed between push() and pop(), nested
    g.push();
    g.blend("add");
    g.push();
    g.blend("multiply");
    g.circle(80, 80, 20);
    g.pop();
    g.circle(40, 80, 20);
    g.pop();
    g.rectangle(0, 0, 8, 8);

    frames++;
    if (frames < FRAMES) {
        return;
    }

    // what is refused, once
    t.throws("another mode", () => g.blend(/** @type {any} */ ("screen")), "TypeError");
    t.throws("not a string", () => g.blend(/** @type {any} */ (1)), "TypeError");
    t.throws("a pop with nothing saved", () => g.pop(), "RangeError");
    t.check("frames drawn in every mode", true, `${frames}`);
    t.done();
}
