/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The factory of Usine: its girders (sloped beams, from the floor up), the
// ladders between them, the platform of the battery at the top. A girder is
// a segment from (x1, y1) to (x2, y2); its height at x is on that line. The
// drums roll down its slope and fall off its lower end onto the girder
// under it; the girders alternate so that each catches the drums of the one
// above. Two layouts of ladders, by the level.

// The field, and the band at its top where the interface's HUD is.
export const FIELD_WIDTH = 960;
export const FIELD_HEIGHT = 640;
export const HUD_HEIGHT = 56;

// The girders, from the floor (0) up; the last is the battery's platform.
export const GIRDERS = [
    { x1: 0, y1: 612, x2: 960, y2: 612 },
    { x1: 0, y1: 514, x2: 880, y2: 532 },
    { x1: 80, y1: 436, x2: 960, y2: 418 },
    { x1: 0, y1: 340, x2: 880, y2: 358 },
    { x1: 80, y1: 262, x2: 960, y2: 244 },
    { x1: 0, y1: 166, x2: 880, y2: 184 },
    { x1: 410, y1: 104, x2: 590, y2: 104 },
];

// The top girder the drums start on, and the battery's girder.
export const TOP_GIRDER = 5;
export const GOAL_GIRDER = 6;

// The ladders of each layout: the girder they leave from (they reach the
// next one up), their x.
const LAYOUTS = [
    [
        { from: 0, x: 780 }, { from: 0, x: 300 }, { from: 1, x: 190 }, { from: 2, x: 650 },
        { from: 3, x: 260 }, { from: 3, x: 520 }, { from: 4, x: 760 }, { from: 5, x: 500 },
    ],
    [
        { from: 0, x: 620 }, { from: 1, x: 360 }, { from: 1, x: 130 }, { from: 2, x: 760 },
        { from: 3, x: 200 }, { from: 4, x: 600 }, { from: 4, x: 820 }, { from: 5, x: 450 },
    ],
];

/**
 * The height of girder 'index' at 'x' (its line, out of its ends too).
 */
export function girderY(index, x) {
    const girder = GIRDERS[index];
    const part = (x - girder.x1) / (girder.x2 - girder.x1);
    return girder.y1 + (girder.y2 - girder.y1) * part;
}

/**
 * True when 'x' is on girder 'index' (between its ends).
 */
export function onGirder(index, x) {
    const girder = GIRDERS[index];
    return x >= girder.x1 && x <= girder.x2;
}

/**
 * The way a drum rolls on girder 'index': down its slope (+1 to the right,
 * -1 to the left); the floor, flat, to the left (the recycler).
 */
export function downhill(index) {
    const girder = GIRDERS[index];
    if (girder.y1 === girder.y2) {
        return -1;
    }

    return girder.y2 > girder.y1 ? 1 : -1;
}

/**
 * The ladders of the layout of level 'level', each { from, to, x, top,
 * bottom } (to = from + 1; top and bottom: the heights of the two girders
 * at its x).
 */
export function laddersOf(level) {
    const layout = LAYOUTS[level % LAYOUTS.length];
    return layout.map(({ from, x }) => ({
        from,
        to: from + 1,
        x,
        bottom: girderY(from, x),
        top: girderY(from + 1, x),
    }));
}

/**
 * The girder a body falling from 'fromY' to 'toY' at 'x' lands on (the
 * highest it crosses), or -1.
 */
export function landingGirder(x, fromY, toY) {
    let landing = -1;
    let landingY = Infinity;
    GIRDERS.forEach((girder, index) => {
        if (!onGirder(index, x)) {
            return;
        }

        const y = girderY(index, x);
        const crosses = fromY <= y + 0.5 && toY >= y;
        if (crosses && y < landingY) {
            landing = index;
            landingY = y;
        }
    });

    return landing;
}
