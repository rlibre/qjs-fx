/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The table of Flipper, a pinball of our own: TABLE_WIDTH x TABLE_HEIGHT,
// y down. Its walls are segments (the ball bounces on them); the top is an
// arch made of short segments; the launch lane runs along the right side.
// Bumpers (circles that kick), slingshots (the kicking side of two
// triangles above the flippers), three rollover lanes at the top, and the
// two flippers (their pivot, length, angles at rest and up).

// The table, and the ball.
export const TABLE_WIDTH = 600;
export const TABLE_HEIGHT = 1000;
export const BALL_RADIUS = 10;

// The playfield's sides, the launch lane (between LANE_WALL and the right
// side), where the arch begins.
const LEFT = 20;
const RIGHT = 580;
export const LANE_WALL = 540;
const ARCH_Y = 290;
const ARCH_RADIUS = (RIGHT - LEFT) / 2;
const ARCH_SEGMENTS = 28;

// Where a new ball waits in the launch lane.
export const LAUNCH_X = (LANE_WALL + RIGHT) / 2;
export const LAUNCH_Y = 950;

/**
 * The segments of an arch: the top half of a circle from the left side to
 * the right one.
 */
function archSegments() {
    const centerX = (LEFT + RIGHT) / 2;
    const segments = [];
    for (let i = 0; i < ARCH_SEGMENTS; i++) {
        const from = Math.PI + (Math.PI * i) / ARCH_SEGMENTS;
        const to = Math.PI + (Math.PI * (i + 1)) / ARCH_SEGMENTS;
        segments.push({
            x1: centerX + Math.cos(from) * ARCH_RADIUS,
            y1: ARCH_Y + Math.sin(from) * ARCH_RADIUS,
            x2: centerX + Math.cos(to) * ARCH_RADIUS,
            y2: ARCH_Y + Math.sin(to) * ARCH_RADIUS,
        });
    }

    return segments;
}

// The walls: the sides, the arch, the launch lane's wall, the guides that
// lead to the flippers, the posts between the rollover lanes. A guide ends
// right above its flipper's pivot, just over the flipper: ended beside it,
// lower than the pivot's top, it made a notch that held the ball.
export const WALLS = [
    { x1: LEFT, y1: ARCH_Y, x2: LEFT, y2: 760 },
    { x1: RIGHT, y1: ARCH_Y, x2: RIGHT, y2: TABLE_HEIGHT },
    ...archSegments(),
    { x1: LANE_WALL, y1: 330, x2: LANE_WALL, y2: TABLE_HEIGHT },
    { x1: LEFT, y1: 760, x2: 182, y2: 866 },
    { x1: LANE_WALL, y1: 760, x2: 378, y2: 866 },
    { x1: 235, y1: 140, x2: 235, y2: 188 },
    { x1: 305, y1: 140, x2: 305, y2: 188 },
];

// The one-way gate across the top of the launch lane (user, 2026-12-07: the
// ball went back into the launcher too easily): the ball launched up goes
// through it; one coming down onto it from above bounces off it, back to
// the playfield (it leans to the left).
export const GATE = { x1: LANE_WALL, y1: 335, x2: 580, y2: 315 };

// The pop bumpers: x, y, radius.
export const BUMPERS = [
    { x: 210, y: 330, radius: 30 },
    { x: 350, y: 330, radius: 30 },
    { x: 280, y: 440, radius: 30 },
];

// The slingshots: a triangle each; its kicking side from (x1, y1) to
// (x2, y2), the ball sent away along its normal (toward the middle).
// They stand at least 40 pixels above the guides (an inlane under each,
// wider than the ball: a narrower gap held it).
export const SLINGSHOTS = [
    { x1: 90, y1: 690, x2: 150, y2: 790, corner: { x: 90, y: 770 } },
    { x1: 470, y1: 690, x2: 410, y2: 790, corner: { x: 470, y: 770 } },
];

// The rollover lanes at the top: the x of each, the y the ball crosses.
export const LANES = [200, 270, 340].map(x => ({ x, y: 165 }));

// The flippers: pivot, length, angle at rest and raised (radians, y down: a
// positive angle points down to the right), which side.
export const FLIPPERS = [
    { side: "left", x: 182, y: 878, length: 80, restAngle: 0.5, upAngle: -0.45 },
    { side: "right", x: 378, y: 878, length: 80, restAngle: Math.PI - 0.5, upAngle: Math.PI + 0.45 },
];

// The ball is lost below this.
export const DRAIN_Y = TABLE_HEIGHT + 30;
