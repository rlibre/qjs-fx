/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The game of Flipper: the ball on the tilted table (table.js) under
// gravity, moved in small steps; it bounces on the walls, is kicked by the
// bumpers and the slingshots, hit by the flippers (their surface's speed
// added); the launcher sends it up the lane, harder the longer it was
// charged. The rollover lanes at the top light up; all three raise the
// multiplier. Three balls. The table can be nudged (user, 2026-12-07:
// "espace pour le secouer, si on secoue trop -> tilt"): a shove to the ball
// and a shake of the table; each nudge fills a meter that empties with time;
// past a warning, past the limit: TILT (the flippers, bumpers and points
// dead until the ball is lost). It tells what happens through
// onEvent(name, data); in "demo" the flippers play alone and the balls
// never run out.
import { newLinearGradient, newRadialGradient } from "qjsfx/graphics";
import {
    TABLE_WIDTH, TABLE_HEIGHT, BALL_RADIUS, LANE_WALL, LAUNCH_X, LAUNCH_Y, WALLS, GATE, BUMPERS, SLINGSHOTS, LANES,
    FLIPPERS, DRAIN_Y,
} from "./table.js";

// The physics: gravity along the table, the steps of a frame, the fastest
// ball, the bounce of the walls and of the flippers.
const GRAVITY = 1250;
const STEPS = 10;
const MAX_SPEED = 2400;
const WALL_BOUNCE = 0.55;
const FLIPPER_BOUNCE = 0.35;

// The kicks of a bumper and of a slingshot (added along the normal).
const BUMPER_KICK = 520;
const SLING_KICK = 620;

// The flippers: their speed of rotation, their thickness.
const FLIPPER_SPEED = 16;
const FLIPPER_RADIUS = 9;

// The launcher: its charge time to full power, its speeds.
const CHARGE_SECONDS = 1.1;
const LAUNCH_MIN = 900;
const LAUNCH_MAX = 1750;

// A nudge: the shove to the ball (up, and a little to a side), how long and
// how far the table shakes; the meter: what a nudge adds, what it loses a
// second, the warning, the tilt.
const NUDGE_UP = 260;
const NUDGE_SIDE = 160;
const SHAKE_SECONDS = 0.18;
const SHAKE_PIXELS = 7;
const TILT_PER_NUDGE = 1;
const TILT_DECAY = 0.55;
export const TILT_WARNING = 2;
export const TILT_LIMIT = 3.2;

// The points, the balls of a game, the highest multiplier.
const POINTS_BUMPER = 100;
const POINTS_SLING = 50;
const POINTS_LANE = 250;
const BALLS = 3;
const MULTIPLIER_MAX = 5;

/**
 * 'value' within from..to.
 */
function clamp(value, from, to) {
    return Math.min(to, Math.max(from, value));
}

/**
 * The point of the segment (x1, y1)-(x2, y2) nearest to (x, y).
 */
function nearestOnSegment(x, y, x1, y1, x2, y2) {
    const dx = x2 - x1;
    const dy = y2 - y1;
    const lengthSquared = dx * dx + dy * dy;
    const t = lengthSquared > 0 ? clamp(((x - x1) * dx + (y - y1) * dy) / lengthSquared, 0, 1) : 0;
    return { x: x1 + dx * t, y: y1 + dy * t };
}

export class Game {
    /**
     * A game, its sounds and interface told by 'onEvent(name, data)':
     * "flipper", "bumper" ({ index }), "sling", "wall", "lane", "multiplier",
     * "launch", "nudge", "warning", "tilt", "drain", "end" ({ score }),
     * "score".
     */
    constructor(onEvent) {
        this.onEvent = onEvent;
        this.gradients = new Map();
        this.time = 0;
        this.flippers = FLIPPERS.map(flipper => ({ ...flipper, angle: flipper.restAngle, speed: 0, raised: false }));
        this.newGame(true);
    }

    // ### Starting ##############################################################

    /**
     * A new game; 'demo': the flippers play alone, the balls never end.
     */
    newGame(demo) {
        this.demo = demo;
        this.score = 0;
        this.ballsLeft = BALLS;
        this.multiplier = 1;
        this.lanes = LANES.map(() => false);
        this.flashes = BUMPERS.map(() => 0);
        this.slingFlashes = SLINGSHOTS.map(() => 0);
        this.gateFlash = 0;
        this.particles = [];
        this.over = false;
        this.newBall();
    }

    /**
     * A ball in the launch lane, the launcher uncharged.
     */
    newBall() {
        this.ball = { x: LAUNCH_X, y: LAUNCH_Y, vx: 0, vy: 0, inLane: true };
        this.charge = 0;
        this.charging = false;
        this.tiltLevel = 0;
        this.tilted = false;
        this.warned = false;
        this.shakeLeft = 0;
        this.launchIn = this.demo ? 0.8 + Math.random() : Infinity;
    }

    // ### Controls ##############################################################

    /**
     * The flipper of 'side' up (held) or down.
     */
    setFlipper(side, up) {
        // tilted: the flippers are dead
        if (this.tilted) {
            up = false;
        }

        for (const flipper of this.flippers) {
            if (flipper.side === side && flipper.raised !== up) {
                flipper.raised = up;
                if (up) {
                    this.tell("flipper");
                }
            }
        }
    }

    /**
     * The launcher charged while 'held', the ball sent when it is let go.
     */
    setLauncher(held) {
        const ready = this.ball.inLane && this.ball.y >= LAUNCH_Y - 1;
        if (held && ready) {
            this.charging = true;
            return;
        }

        if (!held && this.charging) {
            this.launch();
        }
    }

    /**
     * The ball sent up the lane, by the charge.
     */
    launch() {
        const power = clamp(this.charge / CHARGE_SECONDS, 0.15, 1);
        this.ball.vy = -(LAUNCH_MIN + (LAUNCH_MAX - LAUNCH_MIN) * power);
        this.charging = false;
        this.charge = 0;
        this.tell("launch");
    }

    /**
     * A nudge of the table: the ball shoved (up, a little to a random side),
     * the table shaken, the meter filled; past the warning a sound, past the
     * limit: TILT.
     */
    nudge() {
        if (this.demo || this.over || this.tilted) {
            return;
        }

        const ball = this.ball;
        if (!ball.inLane) {
            ball.vy -= NUDGE_UP;
            ball.vx += (Math.random() * 2 - 1) * NUDGE_SIDE;
        }

        this.shakeLeft = SHAKE_SECONDS;
        this.tiltLevel += TILT_PER_NUDGE;
        this.tell("nudge");

        // the warning once, then the tilt
        if (this.tiltLevel > TILT_LIMIT) {
            this.tilted = true;
            this.setFlipper("left", false);
            this.setFlipper("right", false);
            this.tell("tilt");
        } else if (this.tiltLevel > TILT_WARNING && !this.warned) {
            this.warned = true;
            this.tell("warning");
        }
    }

    /**
     * How far the table is shaken now ({ x, y }, pixels of the table).
     */
    shakeOffset() {
        if (this.shakeLeft <= 0) {
            return { x: 0, y: 0 };
        }

        const strength = (this.shakeLeft / SHAKE_SECONDS) * SHAKE_PIXELS;
        return { x: Math.sin(this.time * 90) * strength, y: -Math.abs(Math.cos(this.time * 70)) * strength };
    }

    /**
     * The tilt meter, 0..1 of the limit.
     */
    tiltMeter() {
        return clamp(this.tiltLevel / TILT_LIMIT, 0, 1);
    }

    /**
     * The launcher's charge, 0..1.
     */
    chargeLevel() {
        return clamp(this.charge / CHARGE_SECONDS, 0, 1);
    }

    // ### Update ################################################################

    /**
     * 'dt' seconds of the game.
     */
    update(dt) {
        this.time += dt;
        this.updateParticles(dt);
        this.flashes = this.flashes.map(flash => Math.max(0, flash - dt));
        this.slingFlashes = this.slingFlashes.map(flash => Math.max(0, flash - dt));
        this.gateFlash = Math.max(0, this.gateFlash - dt);
        this.shakeLeft = Math.max(0, this.shakeLeft - dt);
        if (this.over) {
            return;
        }

        // the meter empties with time (not once tilted); the warning again
        // when it is low
        if (!this.tilted) {
            this.tiltLevel = Math.max(0, this.tiltLevel - TILT_DECAY * dt);
            if (this.tiltLevel < TILT_WARNING - 1) {
                this.warned = false;
            }
        }

        // the demo's player, the launcher
        if (this.demo) {
            this.playAlone(dt);
        }

        if (this.charging) {
            this.charge = Math.min(CHARGE_SECONDS, this.charge + dt);
        }

        // the flippers, then the ball in small steps
        const step = dt / STEPS;
        for (let i = 0; i < STEPS; i++) {
            this.moveFlippers(step);
            this.moveBall(step);
        }

        this.checkLanes();
        this.checkDrain();
    }

    /**
     * The demo's player: a flipper up while the ball comes DOWN near it (a
     * ball at rest is let roll: held up, the flipper kept it cradled against
     * the guide for ever); the ball launched after a while.
     */
    playAlone(dt) {
        const ball = this.ball;
        for (const flipper of this.flippers) {
            const near = Math.abs(ball.x - flipper.x) < 95 && ball.y > flipper.y - 70 && ball.y < flipper.y + 20;
            this.setFlipper(flipper.side, near && ball.vy > 40);
        }

        this.launchIn -= dt;
        if (this.launchIn <= 0 && ball.inLane) {
            this.charge = CHARGE_SECONDS * (0.6 + Math.random() * 0.4);
            this.launch();
            this.launchIn = Infinity;
        }
    }

    /**
     * The flippers turn toward up or rest; their speed kept (it pushes the
     * ball).
     */
    moveFlippers(dt) {
        for (const flipper of this.flippers) {
            const goal = flipper.raised ? flipper.upAngle : flipper.restAngle;
            const before = flipper.angle;
            const step = FLIPPER_SPEED * dt;
            flipper.angle += clamp(goal - flipper.angle, -step, step);
            flipper.speed = (flipper.angle - before) / dt;
        }
    }

    /**
     * The ball for 'dt': gravity, then each wall, bumper, slingshot and
     * flipper it touches.
     */
    moveBall(dt) {
        const ball = this.ball;

        // back on the launcher while tilted: lost (it can no longer be played)
        const onPlunger = ball.inLane && ball.y >= LAUNCH_Y && ball.vy >= 0;
        if (onPlunger && this.tilted) {
            ball.y = DRAIN_Y;
            return;
        }

        // resting on the launcher: nothing moves it but a launch (the demo
        // launches again a ball come back down the lane)
        if (onPlunger) {
            ball.y = LAUNCH_Y;
            ball.vy = 0;
            ball.vx = 0;
            if (this.demo && this.launchIn === Infinity) {
                this.launchIn = 0.8;
            }

            return;
        }

        ball.vy += GRAVITY * dt;
        const speed = Math.hypot(ball.vx, ball.vy);
        if (speed > MAX_SPEED) {
            ball.vx *= MAX_SPEED / speed;
            ball.vy *= MAX_SPEED / speed;
        }

        ball.x += ball.vx * dt;
        ball.y += ball.vy * dt;
        ball.inLane = ball.x > LANE_WALL;

        for (const wall of WALLS) {
            this.bounceOnSegment(wall, WALL_BOUNCE, 0, null);
        }

        this.bounceOnGate();

        BUMPERS.forEach((bumper, index) => this.bounceOnBumper(bumper, index));
        SLINGSHOTS.forEach((sling, index) => this.bounceOnSling(sling, index));
        for (const flipper of this.flippers) {
            this.bounceOnFlipper(flipper);
        }
    }

    /**
     * The ball against a segment of 'thickness' (0: a line): pushed out,
     * its speed toward it reflected by 'bounce'; 'kick' added along the
     * normal. Returns the normal when it touched, else null.
     */
    bounceOnSegment(segment, bounce, kick, surface, thickness = 0) {
        const ball = this.ball;
        const nearest = nearestOnSegment(ball.x, ball.y, segment.x1, segment.y1, segment.x2, segment.y2);
        const dx = ball.x - nearest.x;
        const dy = ball.y - nearest.y;
        const distance = Math.hypot(dx, dy);
        const reach = BALL_RADIUS + thickness;
        if (distance >= reach || distance === 0) {
            return null;
        }

        // out of it, along the normal
        const normalX = dx / distance;
        const normalY = dy / distance;
        ball.x = nearest.x + normalX * reach;
        ball.y = nearest.y + normalY * reach;

        // its speed relative to the surface (a flipper moves), reflected
        const surfaceX = surface !== null ? surface.x : 0;
        const surfaceY = surface !== null ? surface.y : 0;
        const relative = (ball.vx - surfaceX) * normalX + (ball.vy - surfaceY) * normalY;
        if (relative < 0) {
            ball.vx -= (1 + bounce) * relative * normalX;
            ball.vy -= (1 + bounce) * relative * normalY;
            if (relative < -350 && surface === null && kick === 0) {
                this.tell("wall");
            }
        }

        ball.vx += normalX * kick;
        ball.vy += normalY * kick;
        return { x: normalX, y: normalY };
    }

    /**
     * The one-way gate: only a ball coming DOWN from above it bounces (a
     * ball launched up goes through, one under it falls to the launcher).
     */
    bounceOnGate() {
        const ball = this.ball;
        const part = (ball.x - GATE.x1) / (GATE.x2 - GATE.x1);
        const gateY = GATE.y1 + (GATE.y2 - GATE.y1) * part;
        const fromAbove = ball.vy > 0 && ball.y < gateY;
        if (fromAbove && this.bounceOnSegment(GATE, WALL_BOUNCE, 0, null) !== null) {
            this.gateFlash = 0.15;
        }
    }

    /**
     * A pop bumper: the ball kicked away from its middle, points, a flash
     * (tilted: it only bounces).
     */
    bounceOnBumper(bumper, index) {
        const ball = this.ball;
        const dx = ball.x - bumper.x;
        const dy = ball.y - bumper.y;
        const distance = Math.hypot(dx, dy);
        const reach = bumper.radius + BALL_RADIUS;
        if (distance >= reach || distance === 0) {
            return;
        }

        const normalX = dx / distance;
        const normalY = dy / distance;
        ball.x = bumper.x + normalX * reach;
        ball.y = bumper.y + normalY * reach;
        const along = ball.vx * normalX + ball.vy * normalY;
        if (along < 0) {
            ball.vx -= 2 * along * normalX;
            ball.vy -= 2 * along * normalY;
        }

        // tilted: a dead bumper, the ball only bounces
        if (this.tilted) {
            return;
        }

        ball.vx += normalX * BUMPER_KICK;
        ball.vy += normalY * BUMPER_KICK;
        this.flashes[index] = 0.18;
        this.addScore(POINTS_BUMPER);
        this.burst(ball.x - normalX * BALL_RADIUS, ball.y - normalY * BALL_RADIUS, [1, 0.45, 0.8], 10);
        this.tell("bumper", { index });
    }

    /**
     * A slingshot: its kicking side sends the ball away; its other sides are
     * walls.
     */
    bounceOnSling(sling, index) {
        const kicked = this.bounceOnSegment(sling, 0.3, 0, null);
        if (kicked !== null) {
            const ball = this.ball;
            const towardMiddle = (TABLE_WIDTH / 2 - sling.x1) * kicked.x > 0;
            if (towardMiddle && !this.tilted) {
                ball.vx += kicked.x * SLING_KICK;
                ball.vy += kicked.y * SLING_KICK;
                this.slingFlashes[index] = 0.15;
                this.addScore(POINTS_SLING);
                this.tell("sling");
            }
        }

        const corner = sling.corner;
        this.bounceOnSegment({ x1: sling.x1, y1: sling.y1, x2: corner.x, y2: corner.y }, WALL_BOUNCE, 0, null);
        this.bounceOnSegment({ x1: corner.x, y1: corner.y, x2: sling.x2, y2: sling.y2 }, WALL_BOUNCE, 0, null);
    }

    /**
     * The end of a flipper (its tip) at its angle now.
     */
    tipOf(flipper) {
        return {
            x: flipper.x + Math.cos(flipper.angle) * flipper.length,
            y: flipper.y + Math.sin(flipper.angle) * flipper.length,
        };
    }

    /**
     * A flipper: a thick segment from its pivot to its tip; the speed of its
     * surface where the ball touches it (its turn times the distance from
     * the pivot) goes to the ball.
     */
    bounceOnFlipper(flipper) {
        const ball = this.ball;
        const tip = this.tipOf(flipper);
        const nearest = nearestOnSegment(ball.x, ball.y, flipper.x, flipper.y, tip.x, tip.y);
        const armX = nearest.x - flipper.x;
        const armY = nearest.y - flipper.y;
        const surface = { x: -flipper.speed * armY, y: flipper.speed * armX };
        const segment = { x1: flipper.x, y1: flipper.y, x2: tip.x, y2: tip.y };
        this.bounceOnSegment(segment, FLIPPER_BOUNCE, 0, surface, FLIPPER_RADIUS);
    }

    // ### Lanes, drain, score ###################################################

    /**
     * A rollover lane crossed lights up; the three lit: the multiplier up,
     * the lanes dark again.
     */
    checkLanes() {
        const ball = this.ball;
        LANES.forEach((lane, index) => {
            const crossing = Math.abs(ball.x - lane.x) < 16 && Math.abs(ball.y - lane.y) < 12;
            if (crossing && !this.lanes[index]) {
                this.lanes[index] = true;
                this.addScore(POINTS_LANE);
                this.tell("lane");
            }
        });

        const allLit = this.lanes.every(lit => lit);
        if (allLit) {
            this.lanes = LANES.map(() => false);
            this.multiplier = Math.min(MULTIPLIER_MAX, this.multiplier + 1);
            this.burst(TABLE_WIDTH / 2, LANES[0].y, [1, 0.85, 0.3], 30);
            this.tell("multiplier");
        }
    }

    /**
     * The ball lost below the flippers: the next one, or the end.
     */
    checkDrain() {
        if (this.ball.y < DRAIN_Y) {
            return;
        }

        this.tell("drain");
        if (!this.demo) {
            this.ballsLeft--;
            this.multiplier = 1;
        }

        if (this.ballsLeft <= 0) {
            this.over = true;
            this.tell("end", { score: this.score });
            return;
        }

        this.newBall();
        this.tell("score");
    }

    /**
     * Points by the multiplier (none in the demo).
     */
    addScore(points) {
        if (!this.demo && !this.tilted) {
            this.score += points * this.multiplier;
        }

        this.tell("score");
    }

    /**
     * Tells what happened.
     */
    tell(name, data = {}) {
        this.onEvent(name, { ...data, demo: this.demo });
    }

    // ### Particles #############################################################

    /**
     * A burst of 'count' sparks of 'color' at (x, y).
     */
    burst(x, y, color, count) {
        for (let i = 0; i < count; i++) {
            const angle = Math.random() * Math.PI * 2;
            const speed = 60 + Math.random() * 240;
            this.particles.push({
                x, y, color,
                vx: Math.cos(angle) * speed,
                vy: Math.sin(angle) * speed,
                life: 0.3 + Math.random() * 0.35,
                age: 0,
            });
        }
    }

    /**
     * The sparks move and go when old.
     */
    updateParticles(dt) {
        for (const particle of this.particles) {
            particle.age += dt;
            particle.x += particle.vx * dt;
            particle.y += particle.vy * dt;
            particle.vx *= 0.96;
            particle.vy *= 0.96;
        }

        this.particles = this.particles.filter(particle => particle.age < particle.life);
    }

    // ### Drawing ###############################################################

    /**
     * A gradient made once by 'key' (made by 'make').
     */
    gradientOf(key, make) {
        if (!this.gradients.has(key)) {
            this.gradients.set(key, make());
        }

        return this.gradients.get(key);
    }

    /**
     * The table in its own coordinates (the caller places and scales it).
     */
    draw(g) {
        this.drawPlayfield(g);
        this.drawLanes(g);

        for (const wall of WALLS) {
            this.drawNeon(g, wall, [0.35, 0.85, 1]);
        }

        this.drawNeon(g, GATE, this.gateFlash > 0 ? [1, 1, 0.8] : [1, 0.8, 0.25]);

        SLINGSHOTS.forEach((sling, index) => this.drawSling(g, sling, index));
        BUMPERS.forEach((bumper, index) => this.drawBumper(g, bumper, index));
        this.drawLauncher(g);

        for (const flipper of this.flippers) {
            this.drawFlipper(g, flipper);
        }

        for (const particle of this.particles) {
            const fade = 1 - particle.age / particle.life;
            const [red, green, blue] = particle.color;
            g.color(red, green, blue, fade);
            g.circle(particle.x, particle.y, 2.2);
        }

        if (!this.over) {
            this.drawBall(g);
        }
    }

    /**
     * The playfield: a deep gradient inside the walls, a glow under the
     * bumpers, the outline of the arch.
     */
    drawPlayfield(g) {
        const field = this.gradientOf("field", () => {
            const gradient = newLinearGradient(0, 0, 0, TABLE_HEIGHT);
            gradient.addColorStop(0, [0.16, 0.06, 0.28]);
            gradient.addColorStop(0.55, [0.07, 0.07, 0.22]);
            gradient.addColorStop(1, [0.03, 0.05, 0.12]);
            return gradient;
        });
        const glow = this.gradientOf("glow", () => {
            const gradient = newRadialGradient(280, 390, 230);
            gradient.addColorStop(0, [0.9, 0.3, 0.8, 0.22]);
            gradient.addColorStop(1, [0.9, 0.3, 0.8, 0]);
            return gradient;
        });

        g.gradient(field);
        g.rectangle(20, 290, 560, TABLE_HEIGHT - 290);
        g.circle(300, 290, 280);
        g.gradient(glow);
        g.circle(280, 390, 230);

        // a faint grid of light, for depth
        g.color(0.5, 0.6, 1, 0.05);
        for (let y = 320; y < TABLE_HEIGHT; y += 40) {
            g.line(24, y, LANE_WALL - 4, y, 1);
        }
    }

    /**
     * A wall as a neon tube: a wide soft glow, then a thin bright core.
     */
    drawNeon(g, segment, color) {
        const [red, green, blue] = color;
        g.color(red, green, blue, 0.18);
        g.line(segment.x1, segment.y1, segment.x2, segment.y2, 9);
        g.color(red, green, blue, 0.95);
        g.line(segment.x1, segment.y1, segment.x2, segment.y2, 2.5);
    }

    /**
     * The rollover lanes: a light each, on when crossed; arrows below them.
     */
    drawLanes(g) {
        LANES.forEach((lane, index) => {
            const lit = this.lanes[index];
            const pulse = 0.6 + 0.4 * Math.sin(this.time * 6 + index);
            g.color(1, 0.8, 0.25, lit ? 0.3 * pulse : 0.06);
            g.circle(lane.x, lane.y, 16);
            g.color(1, 0.8, 0.25, lit ? 1 : 0.25);
            g.circle(lane.x, lane.y, 7);
            g.color(1, 0.8, 0.25, 0.25);
            g.line(lane.x - 8, lane.y + 30, lane.x, lane.y + 22, 2);
            g.line(lane.x + 8, lane.y + 30, lane.x, lane.y + 22, 2);
        });
    }

    /**
     * A slingshot: a filled triangle (dense lines from its corner to its
     * kicking side), its kicking side lit when it kicks.
     */
    drawSling(g, sling, index) {
        const flash = this.slingFlashes[index] > 0;
        const corner = sling.corner;
        g.color(0.95, 0.35, 0.55, 0.22);
        const steps = 48;
        for (let i = 0; i <= steps; i++) {
            const t = i / steps;
            const x = sling.x1 + (sling.x2 - sling.x1) * t;
            const y = sling.y1 + (sling.y2 - sling.y1) * t;
            g.line(corner.x, corner.y, x, y, 3);
        }

        this.drawNeon(g, { x1: sling.x1, y1: sling.y1, x2: corner.x, y2: corner.y }, [0.95, 0.35, 0.55]);
        this.drawNeon(g, { x1: corner.x, y1: corner.y, x2: sling.x2, y2: sling.y2 }, [0.95, 0.35, 0.55]);
        this.drawNeon(g, sling, flash ? [1, 1, 1] : [1, 0.55, 0.75]);
    }

    /**
     * A pop bumper: a glowing ring, a radial cap, white for a moment when
     * hit.
     */
    drawBumper(g, bumper, index) {
        const flash = this.flashes[index] > 0;
        const cap = this.gradientOf(flash ? "bumper-flash" : "bumper", () => {
            const gradient = newRadialGradient(-8, -8, bumper.radius * 1.5);
            gradient.addColorStop(0, flash ? [1, 1, 1] : [1, 0.75, 0.95]);
            gradient.addColorStop(0.5, flash ? [1, 0.8, 1] : [0.95, 0.3, 0.75]);
            gradient.addColorStop(1, [0.4, 0.05, 0.3]);
            return gradient;
        });

        g.color(1, 0.4, 0.85, flash ? 0.45 : 0.18);
        g.circle(bumper.x, bumper.y, bumper.radius + 12);
        g.push();
        g.translate(bumper.x, bumper.y);
        g.gradient(cap);
        g.circle(0, 0, bumper.radius);
        g.color(1, 0.85, 1, 0.9);
        g.arc(0, 0, bumper.radius - 6, 0, Math.PI * 2, 2);
        g.pop();
    }

    /**
     * The launcher at the bottom of its lane: a spring pulled down by the
     * charge.
     */
    drawLauncher(g) {
        const pull = this.chargeLevel() * 40;
        const top = LAUNCH_Y + BALL_RADIUS + pull;
        g.color(0.55, 0.6, 0.7);
        for (let y = top + 6; y < TABLE_HEIGHT - 4; y += 8) {
            g.line(LAUNCH_X - 10, y, LAUNCH_X + 10, y + 4, 2);
        }

        g.color(0.9, 0.3, 0.3);
        g.rectangle(LAUNCH_X - 14, top, 28, 8, 3);
    }

    /**
     * A flipper: a tapered bar turned to its angle, a bevel gradient, its
     * pivot.
     */
    drawFlipper(g, flipper) {
        const body = this.gradientOf("flipper", () => {
            const gradient = newLinearGradient(0, -FLIPPER_RADIUS, 0, FLIPPER_RADIUS);
            gradient.addColorStop(0, [1, 1, 1]);
            gradient.addColorStop(0.5, [0.75, 0.85, 1]);
            gradient.addColorStop(1, [0.3, 0.4, 0.75]);
            return gradient;
        });

        g.push();
        g.translate(flipper.x, flipper.y);
        g.rotate(flipper.angle);
        g.color(0.35, 0.85, 1, 0.2);
        g.rectangle(-FLIPPER_RADIUS - 5, -FLIPPER_RADIUS - 5, flipper.length + 2 * FLIPPER_RADIUS + 10,
                    2 * FLIPPER_RADIUS + 10, FLIPPER_RADIUS + 5);
        g.gradient(body);
        g.rectangle(-FLIPPER_RADIUS, -FLIPPER_RADIUS, flipper.length + 2 * FLIPPER_RADIUS, 2 * FLIPPER_RADIUS,
                    FLIPPER_RADIUS);
        g.color(0.15, 0.2, 0.4);
        g.circle(0, 0, 4);
        g.pop();
    }

    /**
     * The ball: a shadow, a chrome sphere lit from its top left.
     */
    drawBall(g) {
        const chrome = this.gradientOf("ball", () => {
            const gradient = newRadialGradient(-3, -4, BALL_RADIUS * 1.5);
            gradient.addColorStop(0, [1, 1, 1]);
            gradient.addColorStop(0.3, [0.85, 0.88, 0.95]);
            gradient.addColorStop(0.75, [0.45, 0.5, 0.6]);
            gradient.addColorStop(1, [0.2, 0.22, 0.3]);
            return gradient;
        });

        const ball = this.ball;
        g.color(0, 0, 0, 0.35);
        g.circle(ball.x + 4, ball.y + 5, BALL_RADIUS);
        g.push();
        g.translate(ball.x, ball.y);
        g.gradient(chrome);
        g.circle(0, 0, BALL_RADIUS);
        g.pop();
    }
}
