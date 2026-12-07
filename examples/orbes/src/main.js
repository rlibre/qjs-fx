/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// "Orbes": a small game for qjsfx's API v0. A ship with inertia gathers
// glowing orbs and avoids drifting mines; more mines come as time goes on.
// Particles (engine trail, bursts, explosions), a starfield in three layers
// of parallax, a shake of the screen when hit, floating scores, a title and a
// game over screen. Every image is drawn by the program itself into pixels
// (newImage), the screen keeps the room it is given (g.width, g.height).
//
// Keys: arrows or W A D to turn and thrust, space to start again.
// Build it, then run its package, from the root of the repository:
//   bin/Release/qjsfx build examples/orbes
//   bin/Release/qjsfx-run examples/orbes/build/packages/orbes-<build>.qjspkg
// With the argument "demo", the ship plays by itself (for captures).

import { newImage, newFont } from "qjsfx/graphics";

// The fonts: Open Sans (Google Fonts, SIL Open Font License: fonts/OFL.txt).
import regularFontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFontFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };

// The ship: turning speed (rad/s), thrust (px/s²), friction (fraction kept per second).
const TURN_SPEED = 4.2;
const THRUST = 520;
const FRICTION = 0.55;
const SHIP_RADIUS = 16;

// Orbs and mines.
const ORB_COUNT = 6;
const ORB_RADIUS = 14;
const MINE_RADIUS = 18;
const FIRST_MINES = 4;
const MINE_EVERY = 6;         // seconds between two new mines
const LIVES = 3;
const SAFE_TIME = 2;          // seconds without harm after a hit

// The colors, [r, g, b] 0..1.
const ORB_COLORS = [[0.35, 0.9, 1], [0.6, 1, 0.5], [1, 0.85, 0.35], [1, 0.5, 0.9]];
const MINE_COLOR = [1, 0.3, 0.25];
const SHIP_COLOR = [0.85, 0.9, 1];

const isDemo = process.argv.includes("demo");

// ### Images drawn by the program ##############################################

/**
 * An image of size x size whose pixel (x, y) is given by 'shade(x, y)' as
 * [r, g, b, a] 0..1, each pixel averaged over 4 x 4 samples (smooth edges).
 */
function drawImage(size, shade) {
    const pixels = new Uint8Array(size * size * 4);
    const SAMPLES = 4;

    for (let y = 0; y < size; y++) {
        for (let x = 0; x < size; x++) {
            // the average of the samples inside the pixel
            let r = 0;
            let g = 0;
            let b = 0;
            let a = 0;

            for (let sy = 0; sy < SAMPLES; sy++) {
                for (let sx = 0; sx < SAMPLES; sx++) {
                    const [cr, cg, cb, ca] = shade(x + (sx + 0.5) / SAMPLES, y + (sy + 0.5) / SAMPLES);
                    r += cr * ca;
                    g += cg * ca;
                    b += cb * ca;
                    a += ca;
                }
            }

            // back to a color not premultiplied, as newImage takes it
            const at = (y * size + x) * 4;
            const count = SAMPLES * SAMPLES;
            pixels[at] = a > 0 ? (255 * r) / a : 0;
            pixels[at + 1] = a > 0 ? (255 * g) / a : 0;
            pixels[at + 2] = a > 0 ? (255 * b) / a : 0;
            pixels[at + 3] = (255 * a) / count;
        }
    }

    return newImage(size, size, pixels);
}

/**
 * A white glow: full in the middle, fading to nothing at the edge.
 */
function glowImage(size) {
    const half = size / 2;
    return drawImage(size, (x, y) => {
        const distance = Math.hypot(x - half, y - half) / half;
        const fade = Math.max(0, 1 - distance);
        return [1, 1, 1, Math.pow(fade, 1.6)];
    });
}

/**
 * A white disc with a light edge: the core of an orb or a star.
 */
function discImage(size) {
    const half = size / 2;
    return drawImage(size, (x, y) => {
        const distance = Math.hypot(x - half, y - half);
        const inside = distance < half - 1 ? 1 : 0;
        const light = 1 - 0.35 * (distance / half);
        return [light, light, light, inside];
    });
}

/**
 * True when (x, y) is inside the triangle (ax, ay) (bx, by) (cx, cy).
 */
function inTriangle(x, y, ax, ay, bx, by, cx, cy) {
    const d1 = (x - bx) * (ay - by) - (ax - bx) * (y - by);
    const d2 = (x - cx) * (by - cy) - (bx - cx) * (y - cy);
    const d3 = (x - ax) * (cy - ay) - (cx - ax) * (y - ay);
    const hasNegative = d1 < 0 || d2 < 0 || d3 < 0;
    const hasPositive = d1 > 0 || d2 > 0 || d3 > 0;
    return !(hasNegative && hasPositive);
}

/**
 * The ship, pointing to the right (angle 0): an arrow, lighter at its nose,
 * a cockpit in its middle.
 */
function shipImage(size) {
    const s = size / 64;
    return drawImage(size, (x, y) => {
        // the two halves of the arrow, then the cockpit
        const inHull = inTriangle(x, y, 60 * s, 32 * s, 8 * s, 8 * s, 20 * s, 32 * s)
            || inTriangle(x, y, 60 * s, 32 * s, 20 * s, 32 * s, 8 * s, 56 * s);
        const inCockpit = Math.hypot(x - 36 * s, y - 32 * s) < 5 * s;
        if (inCockpit) {
            return [0.2, 0.6, 1, 1];
        }

        const light = 0.55 + 0.45 * (x / size);
        return [light, light, light, inHull ? 1 : 0];
    });
}

/**
 * A mine: a disc with eight spikes, darker at its middle.
 */
function mineImage(size) {
    const half = size / 2;
    const body = half * 0.55;
    return drawImage(size, (x, y) => {
        const dx = x - half;
        const dy = y - half;
        const distance = Math.hypot(dx, dy);

        // the body, or one of the spikes (a narrow triangle along its angle)
        let inside = distance < body;

        for (let i = 0; i < 8 && !inside; i++) {
            const angle = (i * Math.PI) / 4;
            const along = dx * Math.cos(angle) + dy * Math.sin(angle);
            const across = Math.abs(-dx * Math.sin(angle) + dy * Math.cos(angle));
            const width = (1 - (along - body * 0.6) / (half - 1 - body * 0.6)) * body * 0.45;
            inside = along > 0 && along < half - 1 && across < width;
        }

        const light = 0.45 + 0.55 * Math.min(1, distance / body);
        return [light, light, light, inside ? 1 : 0];
    });
}

// ### The state of the game ####################################################

const images = {};
const fonts = {};
let width = 1280;
let height = 720;
let time = 0;

let state = "title";          // "title", "playing" or "over"
let stateTime = 0;            // seconds in this state
let score = 0;
let best = 0;
let lives = LIVES;
let safeUntil = 0;            // time until which the ship cannot be hit
let nextMine = 0;             // time of the next mine
let shake = 0;                // strength of the shake of the screen, pixels

const ship = { x: 0, y: 0, vx: 0, vy: 0, angle: -Math.PI / 2, thrusting: false };
const keys = new Set();
let orbs = [];
let mines = [];
let particles = [];
let floaters = [];
const stars = [];

/**
 * A random number between 'low' and 'high'.
 */
function random(low, high) {
    return low + Math.random() * (high - low);
}

/**
 * A place in the window at least 'away' pixels from the ship.
 */
function placeAwayFromShip(away) {
    for (;;) {
        const x = random(40, width - 40);
        const y = random(60, height - 40);
        const farEnough = Math.hypot(x - ship.x, y - ship.y) > away;
        if (farEnough) {
            return { x, y };
        }
    }
}

/**
 * A new orb, somewhere free.
 */
function newOrb() {
    const place = placeAwayFromShip(120);
    return {
        x: place.x,
        y: place.y,
        color: ORB_COLORS[Math.floor(Math.random() * ORB_COLORS.length)],
        phase: random(0, 6.28),
    };
}

/**
 * A new mine, away from the ship, drifting slowly.
 */
function newMine() {
    const place = placeAwayFromShip(220);
    const heading = random(0, 6.28);
    const speed = random(30, 70 + time);
    return {
        x: place.x,
        y: place.y,
        vx: Math.cos(heading) * speed,
        vy: Math.sin(heading) * speed,
        spin: random(-2, 2),
        angle: random(0, 6.28),
        born: time,
    };
}

/**
 * A new game: the ship in the middle, the orbs, the first mines.
 */
function startGame() {
    state = "playing";
    stateTime = 0;
    score = 0;
    lives = LIVES;
    safeUntil = time + SAFE_TIME;
    nextMine = time + MINE_EVERY;
    Object.assign(ship, { x: width / 2, y: height / 2, vx: 0, vy: 0, angle: -Math.PI / 2 });
    orbs = Array.from({ length: ORB_COUNT }, newOrb);
    mines = Array.from({ length: FIRST_MINES }, newMine);
    particles = [];
    floaters = [];
}

// ### Particles and floating texts #############################################

/**
 * 'count' particles from (x, y), in all directions or within 'spread' of
 * 'heading', of 'color', living about 'life' seconds.
 */
function burst(x, y, count, color, speed, life, heading = 0, spread = Math.PI) {
    for (let i = 0; i < count; i++) {
        const angle = heading + random(-spread, spread);
        const velocity = random(0.3, 1) * speed;
        const lifetime = random(0.5, 1) * life;
        particles.push({
            x,
            y,
            vx: Math.cos(angle) * velocity,
            vy: Math.sin(angle) * velocity,
            life: lifetime,
            total: lifetime,
            size: random(0.12, 0.35),
            color,
        });
    }
}

/**
 * The particles move, slow down and fade; the dead ones go.
 */
function updateParticles(dt) {
    for (const p of particles) {
        p.x += p.vx * dt;
        p.y += p.vy * dt;
        p.vx *= Math.pow(0.2, dt);
        p.vy *= Math.pow(0.2, dt);
        p.life -= dt;
    }

    particles = particles.filter((p) => p.life > 0);
}

/**
 * A text rising from (x, y) and fading.
 */
function floatText(x, y, text, color) {
    floaters.push({ x, y, text, color, life: 1.2 });
}

// ### Update ###################################################################

/**
 * Keeps a moving thing in the window: it comes back on the other side.
 */
function wrap(thing) {
    thing.x = (thing.x + width) % width;
    thing.y = (thing.y + height) % height;
}

/**
 * The keys of the player, or the demo's pilot: turn towards the nearest orb,
 * thrust when roughly facing it.
 */
function controls() {
    if (!isDemo) {
        const left = keys.has("left") || keys.has("a") || keys.has("q");
        const right = keys.has("right") || keys.has("d");
        const forward = keys.has("up") || keys.has("w") || keys.has("z");
        return { turn: (right ? 1 : 0) - (left ? 1 : 0), forward };
    }

    // the nearest orb, and how much to turn to face it
    let nearest = orbs[0];
    for (const orb of orbs) {
        const closer = Math.hypot(orb.x - ship.x, orb.y - ship.y) < Math.hypot(nearest.x - ship.x, nearest.y - ship.y);
        if (closer) {
            nearest = orb;
        }
    }

    const wanted = Math.atan2(nearest.y - ship.y, nearest.x - ship.x);
    const difference = Math.atan2(Math.sin(wanted - ship.angle), Math.cos(wanted - ship.angle));
    return { turn: Math.sign(difference), forward: Math.abs(difference) < 0.6 };
}

/**
 * The ship: turning, thrust with its trail, friction, the edges.
 */
function updateShip(dt) {
    const { turn, forward } = controls();
    ship.angle += turn * TURN_SPEED * dt;
    ship.thrusting = forward;

    if (forward) {
        ship.vx += Math.cos(ship.angle) * THRUST * dt;
        ship.vy += Math.sin(ship.angle) * THRUST * dt;

        // the engine's trail, behind the ship
        const tailX = ship.x - Math.cos(ship.angle) * 18;
        const tailY = ship.y - Math.sin(ship.angle) * 18;
        burst(tailX, tailY, 2, [1, 0.6, 0.2], 160, 0.45, ship.angle + Math.PI, 0.35);
    }

    const keep = Math.pow(FRICTION, dt);
    ship.vx *= keep;
    ship.vy *= keep;
    ship.x += ship.vx * dt;
    ship.y += ship.vy * dt;
    wrap(ship);
}

/**
 * The orbs gathered by the ship: points, a burst, a new orb elsewhere.
 */
function gatherOrbs() {
    for (let i = 0; i < orbs.length; i++) {
        const orb = orbs[i];
        const touches = Math.hypot(orb.x - ship.x, orb.y - ship.y) < ORB_RADIUS + SHIP_RADIUS;
        if (!touches) {
            continue;
        }

        const points = 10 + 5 * mines.length;
        score += points;
        burst(orb.x, orb.y, 30, orb.color, 260, 0.8);
        floatText(orb.x, orb.y - 20, `+${points}`, orb.color);
        orbs[i] = newOrb();
    }
}

/**
 * The mines: they drift and spin; one touching the ship (not protected)
 * explodes, the ship loses a life, the screen shakes.
 */
function updateMines(dt) {
    for (const mine of mines) {
        mine.x += mine.vx * dt;
        mine.y += mine.vy * dt;
        mine.angle += mine.spin * dt;
        wrap(mine);
    }

    const isProtected = time < safeUntil;
    if (isProtected) {
        return;
    }

    for (let i = 0; i < mines.length; i++) {
        const mine = mines[i];
        const touches = Math.hypot(mine.x - ship.x, mine.y - ship.y) < MINE_RADIUS + SHIP_RADIUS - 4;
        if (!touches) {
            continue;
        }

        burst(mine.x, mine.y, 60, MINE_COLOR, 420, 1.2);
        burst(ship.x, ship.y, 40, SHIP_COLOR, 300, 1);
        shake = 14;
        lives--;
        safeUntil = time + SAFE_TIME;
        mines.splice(i, 1);

        const isOver = lives === 0;
        if (isOver) {
            state = "over";
            stateTime = 0;
            best = Math.max(best, score);
        }
        return;
    }
}

export function load() {
    // the images, drawn once
    images.glow = glowImage(64);
    images.disc = discImage(32);
    images.ship = shipImage(48);
    images.mine = mineImage(48);

    fonts.small = newFont(regularFontFile, 16);
    fonts.medium = newFont(regularFontFile, 24);
    fonts.big = newFont(boldFontFile, 72);

    // the stars of the three layers
    for (let i = 0; i < 220; i++) {
        stars.push({ x: random(0, 1), y: random(0, 1), layer: i % 3, twinkle: random(0, 6.28) });
    }

    if (isDemo) {
        startGame();
    }
}

export function update(dt) {
    time += dt;
    stateTime += dt;
    shake = Math.max(0, shake - 40 * dt);

    // the game itself only while playing; particles and texts always
    if (state === "playing") {
        updateShip(dt);
        gatherOrbs();
        updateMines(dt);

        const mineIsDue = time >= nextMine;
        if (mineIsDue) {
            mines.push(newMine());
            nextMine = time + MINE_EVERY;
        }
    }

    updateParticles(dt);

    for (const floater of floaters) {
        floater.y -= 40 * dt;
        floater.life -= dt;
    }

    floaters = floaters.filter((floater) => floater.life > 0);
}

// ### Draw #####################################################################

/**
 * The stars, the far layers moving slower with the ship (parallax), twinkling.
 */
function drawStars(g) {
    for (const star of stars) {
        const depth = (star.layer + 1) / 3;
        const x = (((star.x * width - ship.x * depth * 0.15) % width) + width) % width;
        const y = (((star.y * height - ship.y * depth * 0.15) % height) + height) % height;
        const twinkle = 0.55 + 0.45 * Math.sin(time * 2 + star.twinkle);
        g.color(0.7, 0.8, 1, twinkle * (0.3 + 0.5 * depth));
        g.draw(images.disc, x, y, 0, 0.05 + 0.06 * depth);
    }
}

/**
 * An orb: a pulsing glow around a white core.
 */
function drawOrb(g, orb) {
    const pulse = 1 + 0.15 * Math.sin(time * 4 + orb.phase);
    const [r, gr, b] = orb.color;
    g.color(r, gr, b, 0.85);
    g.draw(images.glow, orb.x, orb.y, 0, 1.5 * pulse);
    g.color(r * 0.5 + 0.5, gr * 0.5 + 0.5, b * 0.5 + 0.5);
    g.draw(images.disc, orb.x, orb.y, 0, 0.55 * pulse);
}

/**
 * A mine: a red halo, the spinning body; a new one blinks for a second.
 */
function drawMine(g, mine) {
    const age = time - mine.born;
    const blinking = age < 1 && Math.floor(age * 10) % 2 === 0;
    const [r, gr, b] = MINE_COLOR;
    g.color(r, gr, b, 0.45 + 0.15 * Math.sin(time * 6 + mine.angle));
    g.draw(images.glow, mine.x, mine.y, 0, 1.4);
    g.color(r, blinking ? 1 : gr, blinking ? 1 : b);
    g.draw(images.mine, mine.x, mine.y, mine.angle, 1);
}

/**
 * The ship: its glow, its body, see-through and pulsing while protected.
 */
function drawShip(g) {
    const isProtected = time < safeUntil;
    const opacity = isProtected ? 0.45 + 0.3 * Math.sin(time * 20) : 1;

    g.color(0.4, 0.7, 1, (ship.thrusting ? 0.6 : 0.4) * opacity);
    g.draw(images.glow, ship.x, ship.y, 0, 1.3);
    g.color(...SHIP_COLOR, opacity);
    g.draw(images.ship, ship.x, ship.y, ship.angle, 1);
}

/**
 * The particles: glows fading with their life.
 */
function drawParticles(g) {
    for (const p of particles) {
        const fade = p.life / p.total;
        const [r, gr, b] = p.color;
        g.color(r, gr, b, fade);
        g.draw(images.glow, p.x, p.y, 0, p.size * (0.5 + fade));
    }
}

/**
 * The score, the lives, the floating texts.
 */
function drawHud(g) {
    g.font(fonts.medium);
    g.color(1, 1, 1, 0.9);
    g.print(`Score ${score}`, 20, 14);
    g.color(0.7, 0.75, 0.85, 0.8);
    g.print(`Meilleur ${best}`, 20, 44);

    // the lives, as small ships
    for (let i = 0; i < lives; i++) {
        g.color(...SHIP_COLOR);
        g.draw(images.ship, width - 40 - i * 34, 30, -Math.PI / 2, 0.55);
    }

    g.font(fonts.small);
    for (const floater of floaters) {
        const [r, gr, b] = floater.color;
        g.color(r, gr, b, Math.min(1, floater.life));
        g.print(floater.text, floater.x - fonts.small.width(floater.text) / 2, floater.y);
    }
}

/**
 * A text in 'font' centered on x.
 */
function printCentered(g, font, text, x, y) {
    g.font(font);
    g.print(text, x - font.width(text) / 2, y);
}

/**
 * The title or the game over, on a dark veil, fading in.
 */
function drawScreen(g, title, line) {
    const fade = Math.min(1, stateTime * 2);
    g.color(0, 0, 0, 0.55 * fade);
    g.rectangle(0, 0, width, height);

    const bob = Math.sin(time * 2) * 6;
    g.color(0.6, 0.9, 1, fade);
    printCentered(g, fonts.big, title, width / 2, height / 2 - 90 + bob);
    g.color(1, 1, 1, fade * (0.6 + 0.4 * Math.sin(time * 4)));
    printCentered(g, fonts.medium, line, width / 2, height / 2 + 20);
    g.color(0.7, 0.75, 0.85, fade);
    printCentered(g, fonts.small, "Flèches ou W A D : tourner et accélérer", width / 2, height / 2 + 70);
}

export function draw(g) {
    width = g.width;
    height = g.height;
    g.clear(0.02, 0.025, 0.06);

    // the shake: the whole scene moved by a random offset
    g.push();
    g.translate(random(-shake, shake), random(-shake, shake));

    drawStars(g);
    for (const orb of orbs) {
        drawOrb(g, orb);
    }

    for (const mine of mines) {
        drawMine(g, mine);
    }

    drawParticles(g);
    if (state === "playing") {
        drawShip(g);
    }

    g.pop();
    drawHud(g);

    // the screens over the game
    if (state === "title") {
        drawScreen(g, "ORBES", "Espace pour commencer");
    } else if (state === "over") {
        drawScreen(g, "PERDU", `Score ${score} — Espace pour rejouer`);
    }
}

// ### Input ####################################################################

export function keypressed(key) {
    keys.add(key);

    const wantsToStart = key === "space" && state !== "playing";
    if (wantsToStart) {
        startGame();
    }
}

export function keyreleased(key) {
    keys.delete(key);
}
