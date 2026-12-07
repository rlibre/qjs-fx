/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A marble on a figure of eight of Kenney's "3D Road Tiles" (CC0,
// kenney.nl: tiles/License.txt), with a bridge where the loops cross.
//   arrows or W A S D (Z Q S D on an AZERTY keyboard): push the marble,
//     "ahead" being where the camera looks;
//   1 2 3: the free, isometric and following cameras (cameras.js);
//   space: the following camera behind or above the marble.
// A lap: from the start, through the far ends of both loops, back to the
// start; its time is shown, with the last and the best.
// The 3D is drawn under the 2D whatever the order of the calls.
import { newFont } from "qjsfx/graphics";
import { isScancodeDown, isMouseDown } from "qjsfx/input";
import { Track, START, CHECKPOINTS } from "./track.js";
import { Ball } from "./ball.js";
import { Cameras, CAMERA_FREE, CAMERA_ISOMETRIC, CAMERA_FOLLOW } from "./cameras.js";
import fontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };

let track;
let ball;
let cameras;
let font;

// The laps: when the current one started (null: not started), the
// checkpoints passed in it, the last and best times (null: none yet).
const lap = { started: null, passed: new Set(), last: null, best: null, cell: null };
const LAP_START_SPEED = 0.2;
let time = 0;
let frameTime = 0;

// The push of the keys this frame (reused).
const pushed = { x: 0, z: 0 };

// The mouse, for the drag of the free camera.
let lastMouseX = 0;
let lastMouseY = 0;

export function load() {
    track = new Track();
    const start = track.cellCenter(START);
    ball = new Ball(track, start.x, start.z);
    cameras = new Cameras(track.columns * 3 / 2, track.rows * 3 / 2);
    font = newFont(fontFile, 18);
}

/**
 * The push of the keys into 'pushed': along the camera's "ahead" and its
 * right, length 0 to 1.
 */
function push() {
    const forward = (isScancodeDown("up", "w") ? 1 : 0) - (isScancodeDown("down", "s") ? 1 : 0);
    const right = (isScancodeDown("right", "d") ? 1 : 0) - (isScancodeDown("left", "a") ? 1 : 0);

    // right of "ahead" on the ground: (-aheadZ, aheadX)
    let x = forward * cameras.aheadX - right * cameras.aheadZ;
    let z = forward * cameras.aheadZ + right * cameras.aheadX;
    const length = Math.hypot(x, z);
    if (length > 1) {
        x /= length;
        z /= length;
    }

    pushed.x = x;
    pushed.z = z;
}

/**
 * The laps: the first starts when the marble first moves; entering a
 * cell, a checkpoint is noted; the start ends a lap when every checkpoint
 * was passed, and begins the next.
 */
function countLaps() {
    const column = Math.floor(ball.x / 3);
    const row = Math.floor(ball.z / 3);
    // the first lap starts when the marble first moves
    if (lap.started === null && ball.speed() > LAP_START_SPEED) {
        lap.started = time;
    }

    const cell = `${column},${row}`;
    if (cell === lap.cell) {
        return;
    }

    lap.cell = cell;

    // a checkpoint of this lap
    const checkpoint = CHECKPOINTS.findIndex(point => point.column === column && point.row === row);
    if (checkpoint >= 0) {
        lap.passed.add(checkpoint);
    }

    // the start: a lap ends when all were passed, and the next begins
    const atStart = column === START.column && row === START.row;
    const lapDone = atStart && lap.started !== null && lap.passed.size === CHECKPOINTS.length;
    if (lapDone) {
        lap.last = time - lap.started;
        lap.best = lap.best === null ? lap.last : Math.min(lap.best, lap.last);
        lap.started = time;
        lap.passed.clear();
    }
}

export function update(dt) {
    time += dt;
    frameTime = dt;
    push();
    ball.update(dt, pushed.x, pushed.z);
    countLaps();
}

/**
 * A time in seconds, as "12.34 s"; "-" for none.
 */
function seconds(value) {
    return value === null ? "-" : `${value.toFixed(2)} s`;
}

export function draw(g) {
    g.clear(0.55, 0.75, 0.95);

    // the 3D: the camera of this frame, the track, the marble
    cameras.update(ball, g.width / g.height, frameTime);
    g.camera(cameras.view, cameras.projection);
    g.light(0.4, -1, -0.6, 0.45);
    track.draw(g);
    ball.draw(g);

    // the 2D over it: the camera, the laps
    const current = lap.started === null ? null : time - lap.started;
    g.font(font);
    g.color(0.1, 0.1, 0.15);
    g.print(`Caméra ${cameras.mode} : ${cameras.name()}     1 2 3 caméras, flèches pour pousser`, 16, 12);
    g.print(`Tour : ${seconds(current)}     Dernier : ${seconds(lap.last)}     Meilleur : ${seconds(lap.best)}`, 16, 40);
}

export function keypressed(key, scancode) {
    if (key === "1") {
        cameras.mode = CAMERA_FREE;
    }

    if (key === "2") {
        cameras.mode = CAMERA_ISOMETRIC;
    }

    if (key === "3") {
        cameras.mode = CAMERA_FOLLOW;
    }

    if (scancode === "space") {
        cameras.toggleFollow();
    }
}

export function mousepressed(x, y) {
    lastMouseX = x;
    lastMouseY = y;
}

export function mousemoved(x, y) {
    if (isMouseDown(1)) {
        cameras.drag(x - lastMouseX, y - lastMouseY);
    }

    lastMouseX = x;
    lastMouseY = y;
}

export function wheelmoved(dx, dy) {
    cameras.zoom(dy);
}
