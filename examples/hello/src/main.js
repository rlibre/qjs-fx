/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The first program of qjsfx: everything of API v0. Balls (an image made by
// the program) bounce in the window, a turning square and its satellites use
// the transform stack, a disc follows the mouse, text shows the frame rate.
// Space adds balls, a click drops a ball where it is. Build it, then run
// its package, from the root of the repository:
//   bin/Release/qjsfx build examples/hello
//   bin/Release/qjsfx-run examples/hello/build/packages/hello-<build>.qjspkg

import { newImage, newFont } from "qjsfx/graphics";

// The font: Open Sans (Google Fonts, SIL Open Font License: fonts/OFL.txt).
import fontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };

// Side of the ball image, pixels.
const BALL_SIZE = 64;

let ball;
let font;
let smallFont;
const balls = [];
let mouseX = 0;
let mouseY = 0;
let time = 0;
let framesPerSecond = 0;
let framesCounted = 0;
let countedSince = 0;

/**
 * A shaded ball with a soft edge, as RGBA bytes.
 */
function ballPixels() {
    const pixels = new Uint8Array(BALL_SIZE * BALL_SIZE * 4);
    const radius = BALL_SIZE / 2;

    for (let y = 0; y < BALL_SIZE; y++) {
        for (let x = 0; x < BALL_SIZE; x++) {
            // distance to the center, 1 at the edge
            const dx = x + 0.5 - radius;
            const dy = y + 0.5 - radius;
            const distance = Math.sqrt(dx * dx + dy * dy) / radius;

            // white, lighter towards the top left; covered up to the edge, smoothed over one pixel
            const light = Math.max(0, 1 - Math.hypot(dx + 10, dy + 10) / BALL_SIZE);
            const coverage = Math.min(1, Math.max(0, (1 - distance) * radius));
            const at = (y * BALL_SIZE + x) * 4;
            pixels[at] = 160 + 95 * light;
            pixels[at + 1] = 160 + 95 * light;
            pixels[at + 2] = 170 + 85 * light;
            pixels[at + 3] = 255 * coverage;
        }
    }

    return pixels;
}

/**
 * A new ball at (x, y), with a random speed and color.
 */
function addBall(x, y) {
    balls.push({
        x,
        y,
        vx: (Math.random() - 0.5) * 400,
        vy: (Math.random() - 0.5) * 400,
        scale: 0.3 + Math.random() * 0.5,
        hue: Math.random(),
    });
}

/**
 * A color of the color wheel ('hue' 0..1), as [r, g, b] 0..1.
 */
function wheel(hue) {
    const r = 0.5 + 0.5 * Math.cos(6.2832 * hue);
    const g = 0.5 + 0.5 * Math.cos(6.2832 * (hue - 1 / 3));
    const b = 0.5 + 0.5 * Math.cos(6.2832 * (hue - 2 / 3));
    return [r, g, b];
}

export function load() {
    ball = newImage(BALL_SIZE, BALL_SIZE, ballPixels());
    font = newFont(fontFile, 22);
    smallFont = newFont(fontFile, 14);

    for (let i = 0; i < 200; i++) {
        addBall(640, 360);
    }

    console.log(`qjsfx: ${balls.length} balls, font line ${font.lineHeight} px`);
}

export function update(dt) {
    time += dt;

    // the frame rate, once a second
    framesCounted++;
    if (time - countedSince >= 1) {
        framesPerSecond = framesCounted / (time - countedSince);
        framesCounted = 0;
        countedSince = time;
    }

    // the balls bounce on the edges of a 1280 x 720 area
    for (const b of balls) {
        b.x += b.vx * dt;
        b.y += b.vy * dt;
        if (b.x < 0 || b.x > 1280) {
            b.vx = -b.vx;
        }

        if (b.y < 0 || b.y > 720) {
            b.vy = -b.vy;
        }
    }
}

export function draw(g) {
    g.clear(0.08, 0.09, 0.12);

    // the balls, tinted
    for (const b of balls) {
        const [r, gr, bl] = wheel(b.hue);
        g.color(r, gr, bl, 0.9);
        g.draw(ball, b.x, b.y, 0, b.scale);
    }

    // a turning square with its satellites, through the transform stack
    g.push();
    g.translate(g.width / 2, g.height / 2);
    g.rotate(time * 0.8);
    g.color(0.95, 0.75, 0.2);
    g.rectangle(-60, -60, 120, 120);

    for (let i = 0; i < 6; i++) {
        g.push();
        g.rotate(i * 6.2832 / 6 - time * 2);
        g.translate(140, 0);
        g.color(0.3, 0.8, 0.95);
        g.circle(0, 0, 14);
        g.color(1, 1, 1, 0.5);
        g.line(-140, 0, -14, 0, 2);
        g.pop();
    }

    g.pop();

    // the disc that follows the mouse
    g.color(1, 0.35, 0.4, 0.8);
    g.circle(mouseX, mouseY, 24);

    // the text
    g.color(0, 0, 0, 0.6);
    g.rectangle(0, 0, g.width, 40);
    g.font(font);
    g.color(1, 0.86, 0.47);
    g.print(`qjsfx — ${framesPerSecond.toFixed(0)} images/s — ${balls.length} balles`, 12, 7);
    g.font(smallFont);
    g.color(0.8, 0.8, 0.85);
    g.print("Espace : 100 balles de plus · clic : une balle ici", 12, g.height - 26);
}

export function keypressed(key) {
    if (key === "space") {
        for (let i = 0; i < 100; i++) {
            addBall(mouseX, mouseY);
        }
    }
}

export function mousepressed(x, y, button) {
    if (button === 1) {
        addBall(x, y);
    }
}

export function mousemoved(x, y) {
    mouseX = x;
    mouseY = y;
}
