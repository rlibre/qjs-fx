/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of newShader(code) and g.shader(shader, params?, images?)
// (app/graphics_module.cpp, graphics/shader.cpp, 2026-12-08): a shader from
// a string and from a .wgsl file imported as text, what is refused, and
// shapes, images, text and triangles drawn with shaders over several frames
// (with push and pop, a shader dropped while frames use it). What the frames
// show is checked apart, by a capture.
import { newShader, newImage } from "qjsfx/graphics";
import { Tests } from "test/assert";
import waveCode from "./wave.wgsl" with { type: "text" };

const t = new Tests("shader");

const FRAMES = 10;

let fromString;
let fromFile;
let picture;
let frames = 0;

const triangle = new Float32Array([10, 10, 60, 10, 10, 60]);

export function load() {
    // from a string, from a file imported as text
    t.check("the text of a .wgsl file", typeof waveCode === "string" && waveCode.includes("fn effect"));
    fromString = newShader("fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f { return color.bgra; }");
    fromFile = newShader(waveCode);
    t.check("shaders made", fromString !== null && fromFile !== null);
    picture = newImage(4, 4, new Uint8Array(64).fill(255));

    // what does not compile: a SyntaxError naming the line of the code
    t.throws("an unknown name", () => newShader("fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f { return nothing; }"), "SyntaxError");
    t.throws("no effect function", () => newShader("fn other() {}"), "SyntaxError");
    let message = "";
    try {
        newShader("fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {\n\n    return nothing;\n}");
    } catch (error) {
        message = String(error.message);
    }

    t.check("the message names line 3", message.includes(":3:"), message);
}

export function draw(g) {
    // each kind of thing drawn with a shader
    g.shader(fromFile, new Float32Array([1]), [picture]);
    g.rectangle(10, 10, 50, 30);
    g.circle(100, 40, 20);
    g.draw(picture, 120, 90, 0, 5);
    g.triangles(triangle);
    g.print("ab", 10, 80);

    // a shader saved and restored around another
    g.push();
    g.shader(fromString);
    g.rectangle(70, 70, 20, 20);
    g.pop();
    g.shader(null);
    g.rectangle(0, 0, 4, 4);

    // a shader made and dropped within the frame (freed once drawn)
    const passing = newShader("fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f { return color; }");
    g.shader(passing);
    g.rectangle(140, 0, 10, 10);
    g.shader(null);

    frames++;
    if (frames < FRAMES) {
        return;
    }

    // what is refused, once
    t.throws("not a shader", () => g.shader(/** @type {any} */ ({})), "TypeError");
    t.throws("params not a Float32Array", () => g.shader(fromString, /** @type {any} */ ([1, 2])), "TypeError");
    t.throws("too many params", () => g.shader(fromString, new Float32Array(65)), "RangeError");
    t.throws("images not an array", () => g.shader(fromString, null, /** @type {any} */ (picture)), "TypeError");
    t.throws("too many images", () => g.shader(fromString, null, [picture, picture, picture, picture]), "RangeError");
    t.throws("an image not an Image", () => g.shader(fromString, null, /** @type {any} */ ([1])), "TypeError");
    g.shader(null);
    t.check("frames drawn with shaders", true, `${frames}`);
    t.done();
}
