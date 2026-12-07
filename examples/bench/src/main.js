/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A measure: N sprites (the first argument, default 10000) moving and turning,
// the frame rate and the time of update + draw printed each second. Run with
// --no-vsync to see the limit (from the root of the repository):
//   bin/Release/qjsfx build examples/bench
//   bin/Release/qjsfx-run --no-vsync --seconds 6 examples/bench/build/packages/bench-<build>.qjspkg 20000

import { newImage } from "qjsfx/graphics";

const count = Number(process.argv[2] ?? 10000);
const SIZE = 32;
const sprites = [];
let image;
let time = 0;
let frames = 0;
let since = 0;
let workMs = 0;

export function load() {
    // a white disc with a soft edge
    const pixels = new Uint8Array(SIZE * SIZE * 4);
    for (let y = 0; y < SIZE; y++) {
        for (let x = 0; x < SIZE; x++) {
            const distance = Math.hypot(x + 0.5 - SIZE / 2, y + 0.5 - SIZE / 2) / (SIZE / 2);
            const at = (y * SIZE + x) * 4;
            pixels.fill(255, at, at + 3);
            pixels[at + 3] = 255 * Math.min(1, Math.max(0, (1 - distance) * SIZE / 2));
        }
    }

    image = newImage(SIZE, SIZE, pixels);
    for (let i = 0; i < count; i++) {
        sprites.push({ x: Math.random() * 1280, y: Math.random() * 720, phase: Math.random() * 6.28, speed: 0.5 + Math.random() * 2 });
    }
}

export function update(dt) {
    time += dt;
    frames++;
    if (time - since >= 1) {
        console.log(`${count} sprites: ${(frames / (time - since)).toFixed(1)} frames/s, update + draw ${(workMs / frames).toFixed(2)} ms`);
        frames = 0;
        workMs = 0;
        since = time;
    }
}

export function draw(g) {
    const begin = Date.now();
    g.clear(0.05, 0.05, 0.08);
    for (const s of sprites) {
        const angle = s.phase + s.speed * time;
        g.color(0.5 + 0.5 * Math.cos(angle), 0.6, 0.9, 0.8);
        g.draw(image, s.x + Math.cos(angle) * 40, s.y + Math.sin(angle) * 40, angle, 0.5);
    }

    workMs += Date.now() - begin;
}
