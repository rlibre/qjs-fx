/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The game of Usine, a platformer of our own: a robot climbs a factory to
// its battery while a machine at the top drops drums that roll down the
// girders (world.js). The robot runs, jumps (over a drum: points) and
// climbs the ladders; it picks up bolts, and a shield that smashes the
// drums for a while. A drum that hits it costs a life. It tells what happens
// through onEvent(name, data); in "demo" there is no robot (the menu's
// background): the drums roll alone.
import { newLinearGradient, newRadialGradient } from "qjsfx/graphics";
import {
    FIELD_WIDTH, FIELD_HEIGHT, HUD_HEIGHT, GIRDERS, TOP_GIRDER, GOAL_GIRDER,
    girderY, onGirder, downhill, laddersOf, landingGirder,
} from "./world.js";

// The robot: its size (its feet at y), its speeds, its jump, gravity.
const ROBOT_WIDTH = 26;
const ROBOT_HEIGHT = 36;
const RUN_SPEED = 175;
const CLIMB_SPEED = 115;
const JUMP_SPEED = 340;
const GRAVITY = 950;
const START_X = 900;

// How near a ladder's x the robot must be to take it.
const LADDER_REACH = 14;

// The drums: their radius, speed, the chance one takes a ladder down, the
// time between two at the first level (shorter at each level).
const DRUM_RADIUS = 11;
const DRUM_SPEED = 170;
const LADDER_CHANCE = 0.3;
const DROP_INTERVAL = 2.6;
const HOPPER_X = 44;

// The bolts and the shield of a level; the shield's time; the time of a
// level; the robot unhurt after a hit; the lives at start.
const BOLTS_PER_LEVEL = 6;
const SHIELD_SECONDS = 6;
export const LEVEL_SECONDS = 90;
const SAFE_SECONDS = 1.5;
const START_LIVES = 3;

// The points.
const POINTS_JUMP = 100;
const POINTS_BOLT = 50;
const POINTS_SMASH = 300;
const POINTS_TIME = 10;

/**
 * 'value' within from..to.
 */
function clamp(value, from, to) {
    return Math.min(to, Math.max(from, value));
}

export class Game {
    /**
     * A game, its sounds and interface told by 'onEvent(name, data)':
     * "jump", "land", "over" (a drum jumped), "bolt", "shield", "smash",
     * "drop", "hit", "win" ({ bonus }), "end" ({ score }), "score".
     */
    constructor(onEvent) {
        this.onEvent = onEvent;
        this.gradients = new Map();
        this.time = 0;
        this.newGame(true);
    }

    // ### Starting ##############################################################

    /**
     * A new game from the first level; 'demo': the drums alone.
     */
    newGame(demo) {
        this.demo = demo;
        this.score = 0;
        this.lives = START_LIVES;
        this.over = false;
        this.particles = [];
        this.startLevel(0);
    }

    /**
     * Level 'index': its ladders, bolts and shield, no drum, the robot at
     * the bottom right, the time.
     */
    startLevel(index) {
        this.level = index;
        this.speedFactor = 1 + index * 0.12;
        this.ladders = laddersOf(index);
        this.drums = [];
        this.dropIn = 1;
        this.timeLeft = LEVEL_SECONDS;
        this.shieldLeft = 0;
        this.items = this.itemsOf();
        this.resetRobot();
    }

    /**
     * The bolts and the shield of a level, at random places on the girders
     * 1 to 5 (away from the ends).
     */
    itemsOf() {
        const items = [];
        for (let i = 0; i < BOLTS_PER_LEVEL + 1; i++) {
            const girder = 1 + Math.floor(Math.random() * (TOP_GIRDER));
            const { x1, x2 } = GIRDERS[girder];
            const x = x1 + 60 + Math.random() * (x2 - x1 - 120);
            const kind = i === 0 ? "shield" : "bolt";
            items.push({ kind, x, y: girderY(girder, x) - 18 });
        }

        return items;
    }

    /**
     * The robot back at the start, unhurt for a while.
     */
    resetRobot() {
        this.robot = {
            x: START_X,
            y: girderY(0, START_X),
            vy: 0,
            state: "ground",      // "ground", "air", "ladder"
            girder: 0,            // the girder it stands on ("ground")
            ladder: null,         // the ladder it climbs ("ladder")
            facing: -1,
            runPhase: 0,
        };
        this.safeLeft = SAFE_SECONDS;
    }

    // ### Update ################################################################

    /**
     * 'dt' seconds; 'keys' held: { left, right, up, down }.
     */
    update(dt, keys) {
        this.time += dt;
        this.updateParticles(dt);
        if (this.over) {
            return;
        }

        this.updateDrums(dt);
        if (this.demo) {
            return;
        }

        // the robot, its bonuses, the time
        this.moveRobot(dt, keys);
        this.collectItems();
        this.checkDrums();
        this.shieldLeft = Math.max(0, this.shieldLeft - dt);
        this.safeLeft = Math.max(0, this.safeLeft - dt);
        this.timeLeft = Math.max(0, this.timeLeft - dt);
        if (this.timeLeft === 0) {
            this.loseLife();
        }

        this.checkGoal();
    }

    /**
     * A jump, when the robot stands on a girder.
     */
    jump() {
        const robot = this.robot;
        if (this.demo || this.over || robot.state !== "ground") {
            return;
        }

        robot.state = "air";
        robot.vy = -JUMP_SPEED;
        this.tell("jump");
    }

    /**
     * The robot: on a ladder up and down; else running, taking a ladder,
     * falling and landing.
     */
    moveRobot(dt, keys) {
        const robot = this.robot;
        if (robot.state === "ladder") {
            this.climb(dt, keys);
            return;
        }

        // a ladder taken from the ground: up from its foot, down from its top
        if (robot.state === "ground") {
            const ladder = this.ladderAt(robot.x, robot.girder, keys);
            if (ladder !== null) {
                robot.state = "ladder";
                robot.ladder = ladder;
                robot.x = ladder.x;
                return;
            }
        }

        // running
        const direction = (keys.right ? 1 : 0) - (keys.left ? 1 : 0);
        if (direction !== 0) {
            robot.facing = direction;
            robot.runPhase += dt * 12;
        }

        robot.x = clamp(robot.x + direction * RUN_SPEED * dt, ROBOT_WIDTH / 2, FIELD_WIDTH - ROBOT_WIDTH / 2);

        // on a girder: its height; off its end: falling
        if (robot.state === "ground") {
            if (onGirder(robot.girder, robot.x)) {
                robot.y = girderY(robot.girder, robot.x);
                return;
            }

            robot.state = "air";
            robot.vy = 0;
        }

        // in the air: gravity, then the girder it lands on
        const fromY = robot.y;
        robot.vy += GRAVITY * dt;
        robot.y += robot.vy * dt;
        const landing = robot.vy > 0 ? landingGirder(robot.x, fromY, robot.y) : -1;
        if (landing >= 0) {
            robot.state = "ground";
            robot.girder = landing;
            robot.y = girderY(landing, robot.x);
            robot.vy = 0;
            this.tell("land");
        }

        if (robot.y > FIELD_HEIGHT + 40) {
            this.loseLife();
        }
    }

    /**
     * The ladder the keys take from girder 'girder' at 'x': Up at the foot
     * of one leaving it, Down at the top of one reaching it; null.
     */
    ladderAt(x, girder, keys) {
        for (const ladder of this.ladders) {
            const near = Math.abs(ladder.x - x) <= LADDER_REACH;
            const goesUp = keys.up && ladder.from === girder;
            const goesDown = keys.down && ladder.to === girder;
            if (near && (goesUp || goesDown)) {
                return ladder;
            }
        }

        return null;
    }

    /**
     * On a ladder: Up and Down move along it; past its top or its foot, the
     * robot stands on that girder.
     */
    climb(dt, keys) {
        const robot = this.robot;
        const ladder = robot.ladder;
        const direction = (keys.down ? 1 : 0) - (keys.up ? 1 : 0);
        robot.y += direction * CLIMB_SPEED * dt;
        robot.runPhase += Math.abs(direction) * dt * 10;

        if (robot.y <= ladder.top) {
            this.standOn(ladder.to, ladder.top);
        } else if (robot.y >= ladder.bottom) {
            this.standOn(ladder.from, ladder.bottom);
        }
    }

    /**
     * The robot stands on girder 'girder' at height 'y'.
     */
    standOn(girder, y) {
        const robot = this.robot;
        robot.state = "ground";
        robot.girder = girder;
        robot.y = y;
        robot.ladder = null;
    }

    // ### Drums #################################################################

    /**
     * The machine drops a drum from time to time; each rolls, falls, takes
     * ladders down, and goes out at the bottom left.
     */
    updateDrums(dt) {
        this.dropIn -= dt;
        if (this.dropIn <= 0) {
            this.dropDrum();
            const interval = DROP_INTERVAL / this.speedFactor;
            this.dropIn = interval * (0.7 + Math.random() * 0.6);
        }

        for (const drum of this.drums) {
            this.moveDrum(drum, dt);
        }

        this.drums = this.drums.filter(drum => drum.x > -DRUM_RADIUS * 2 && drum.y < FIELD_HEIGHT + 40);
    }

    /**
     * A drum out of the machine, on the top girder.
     */
    dropDrum() {
        this.drums.push({
            x: HOPPER_X,
            y: girderY(TOP_GIRDER, HOPPER_X) - DRUM_RADIUS,
            vy: 0,
            state: "roll",        // "roll", "fall", "ladder"
            girder: TOP_GIRDER,
            ladder: null,
            angle: 0,
            jumped: false,
            passed: new Set(),     // the ladders it went past (decided once)
        });
        this.tell("drop");
    }

    /**
     * A drum for 'dt' seconds.
     */
    moveDrum(drum, dt) {
        const speed = DRUM_SPEED * this.speedFactor;

        // down a ladder: to its foot, then rolling on that girder
        if (drum.state === "ladder") {
            drum.y += speed * 0.8 * dt;
            if (drum.y >= drum.ladder.bottom - DRUM_RADIUS) {
                drum.state = "roll";
                drum.girder = drum.ladder.from;
                drum.ladder = null;
            }

            return;
        }

        // falling: onto the girder under it
        if (drum.state === "fall") {
            const fromY = drum.y + DRUM_RADIUS;
            drum.vy += GRAVITY * dt;
            drum.y += drum.vy * dt;
            const landing = landingGirder(drum.x, fromY, drum.y + DRUM_RADIUS);
            if (landing >= 0) {
                drum.state = "roll";
                drum.girder = landing;
                drum.vy = 0;
                this.sparks(drum.x, girderY(landing, drum.x), 6);
            }

            return;
        }

        // rolling down its girder; off its end: falling
        const way = downhill(drum.girder);
        drum.x += way * speed * dt;
        drum.angle += way * speed * dt / DRUM_RADIUS;
        if (!onGirder(drum.girder, drum.x) && drum.girder > 0) {
            drum.state = "fall";
            return;
        }

        drum.y = girderY(drum.girder, drum.x) - DRUM_RADIUS;
        this.maybeTakeLadder(drum);
    }

    /**
     * At the top of a ladder going down from its girder, sometimes the drum
     * takes it (decided once a ladder).
     */
    maybeTakeLadder(drum) {
        for (const ladder of this.ladders) {
            const atTop = ladder.to === drum.girder && Math.abs(ladder.x - drum.x) < 4;
            if (!atTop || drum.passed.has(ladder)) {
                continue;
            }

            drum.passed.add(ladder);
            if (Math.random() < LADDER_CHANCE) {
                drum.state = "ladder";
                drum.ladder = ladder;
                drum.x = ladder.x;
            }
        }
    }

    /**
     * The drums near the robot: one jumped over gives points; one that
     * touches it hurts it, unless the shield smashes it.
     */
    checkDrums() {
        const robot = this.robot;
        const middleY = robot.y - ROBOT_HEIGHT / 2;
        for (const drum of [...this.drums]) {
            const dx = Math.abs(drum.x - robot.x);
            const dy = Math.abs(drum.y - middleY);
            const touches = dx < ROBOT_WIDTH / 2 + DRUM_RADIUS - 3 && dy < ROBOT_HEIGHT / 2 + DRUM_RADIUS - 3;

            // touched: smashed by the shield, else a hit
            if (touches && this.shieldLeft > 0) {
                this.drums.splice(this.drums.indexOf(drum), 1);
                this.addScore(POINTS_SMASH);
                this.sparks(drum.x, drum.y, 24);
                this.tell("smash");
                continue;
            }

            if (touches && this.safeLeft === 0) {
                this.loseLife();
                return;
            }

            // jumped over: in the air, the drum just under it
            const under = robot.state === "air" && dx < 18 && drum.y > robot.y && drum.y - robot.y < 60;
            if (under && !drum.jumped) {
                drum.jumped = true;
                this.addScore(POINTS_JUMP);
                this.tell("over");
            }
        }
    }

    // ### Items, goal, lives ####################################################

    /**
     * The bolts and the shield the robot touches.
     */
    collectItems() {
        const robot = this.robot;
        for (const item of [...this.items]) {
            const near = Math.abs(item.x - robot.x) < 20 && Math.abs(item.y - (robot.y - ROBOT_HEIGHT / 2)) < 26;
            if (!near) {
                continue;
            }

            this.items.splice(this.items.indexOf(item), 1);
            if (item.kind === "shield") {
                this.shieldLeft = SHIELD_SECONDS;
                this.tell("shield");
            } else {
                this.addScore(POINTS_BOLT);
                this.tell("bolt");
            }
        }
    }

    /**
     * The robot on the battery's platform: the level won, its time as points.
     */
    checkGoal() {
        const robot = this.robot;
        const reached = robot.state === "ground" && robot.girder === GOAL_GIRDER;
        if (!reached) {
            return;
        }

        const bonus = Math.ceil(this.timeLeft) * POINTS_TIME;
        this.addScore(bonus);
        this.sparks(robot.x, robot.y - 20, 40);
        this.tell("win", { bonus });
        this.startLevel(this.level + 1);
    }

    /**
     * A life lost: the drums cleared, the robot back at the start, the time
     * again; the last one ends the game.
     */
    loseLife() {
        this.lives--;
        this.sparks(this.robot.x, this.robot.y - ROBOT_HEIGHT / 2, 30);
        this.tell("hit");
        if (this.lives <= 0) {
            this.over = true;
            this.tell("end", { score: this.score });
            return;
        }

        this.drums = [];
        this.dropIn = 1.5;
        this.timeLeft = LEVEL_SECONDS;
        this.shieldLeft = 0;
        this.resetRobot();
        this.tell("score");
    }

    /**
     * Points added.
     */
    addScore(points) {
        this.score += points;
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
     * Sparks at (x, y): short bright streaks flying up and falling.
     */
    sparks(x, y, count) {
        for (let i = 0; i < count; i++) {
            const angle = -Math.PI * Math.random();
            const speed = 80 + Math.random() * 260;
            this.particles.push({
                x,
                y,
                vx: Math.cos(angle) * speed,
                vy: Math.sin(angle) * speed,
                life: 0.3 + Math.random() * 0.4,
                age: 0,
            });
        }
    }

    /**
     * The sparks move, fall, and go when old.
     */
    updateParticles(dt) {
        for (const particle of this.particles) {
            particle.age += dt;
            particle.vy += GRAVITY * 0.6 * dt;
            particle.x += particle.vx * dt;
            particle.y += particle.vy * dt;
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
     * A vertical gradient of three colors over 'height', from y = 0.
     */
    bevel(key, height, top, middle, bottom) {
        return this.gradientOf(key, () => {
            const gradient = newLinearGradient(0, 0, 0, height);
            gradient.addColorStop(0, top);
            gradient.addColorStop(0.5, middle);
            gradient.addColorStop(1, bottom);
            return gradient;
        });
    }

    /**
     * The factory in the field's coordinates (the caller places and scales
     * it).
     */
    draw(g) {
        this.drawWall(g);
        this.drawGoal(g);

        for (const ladder of this.ladders) {
            this.drawLadder(g, ladder);
        }

        GIRDERS.forEach((girder, index) => this.drawGirder(g, girder, index));
        this.drawHopper(g);

        for (const item of this.items) {
            this.drawItem(g, item);
        }

        for (const drum of this.drums) {
            this.drawDrum(g, drum);
        }

        if (!this.demo && !this.over) {
            this.drawRobot(g);
        }

        for (const particle of this.particles) {
            const fade = 1 - particle.age / particle.life;
            g.color(1, 0.85, 0.35, fade);
            g.line(particle.x, particle.y, particle.x - particle.vx * 0.02, particle.y - particle.vy * 0.02, 2);
        }
    }

    /**
     * The back wall: pillars, and warning lights blinking.
     */
    drawWall(g) {
        for (let x = 60; x < FIELD_WIDTH; x += 180) {
            g.color(0.1, 0.11, 0.15, 0.9);
            g.rectangle(x, HUD_HEIGHT, 36, FIELD_HEIGHT - HUD_HEIGHT);
            g.color(0.2, 0.22, 0.3, 0.6);
            g.line(x + 2, HUD_HEIGHT, x + 2, FIELD_HEIGHT, 2);

            const blink = 0.5 + 0.5 * Math.sin(this.time * 3 + x);
            g.color(1, 0.5, 0.15, 0.15 * blink);
            g.circle(x + 18, HUD_HEIGHT + 30, 14);
            g.color(1, 0.55, 0.2, 0.4 + 0.6 * blink);
            g.circle(x + 18, HUD_HEIGHT + 30, 4);
        }
    }

    /**
     * A girder: a red steel beam along its slope, its rivets.
     */
    drawGirder(g, girder, index) {
        const dx = girder.x2 - girder.x1;
        const dy = girder.y2 - girder.y1;
        const length = Math.hypot(dx, dy);
        const thickness = index === GOAL_GIRDER ? 10 : 12;

        g.push();
        g.translate(girder.x1, girder.y1);
        g.rotate(Math.atan2(dy, dx));
        g.gradient(this.bevel("girder", thickness, [0.95, 0.42, 0.32], [0.75, 0.2, 0.17], [0.4, 0.09, 0.08]));
        g.rectangle(0, 0, length, thickness, 2);
        g.color(1, 0.7, 0.6, 0.5);
        g.line(2, 1, length - 2, 1, 1);
        g.color(0.3, 0.06, 0.05);
        for (let x = 14; x < length; x += 40) {
            g.circle(x, thickness / 2, 1.8);
        }

        g.pop();
    }

    /**
     * A ladder: two yellow rails, rungs.
     */
    drawLadder(g, ladder) {
        const left = ladder.x - 10;
        const right = ladder.x + 10;
        g.color(0.95, 0.78, 0.2);
        g.line(left, ladder.top, left, ladder.bottom, 3);
        g.line(right, ladder.top, right, ladder.bottom, 3);
        for (let y = ladder.bottom - 8; y > ladder.top; y -= 13) {
            g.line(left, y, right, y, 2);
        }
    }

    /**
     * The machine of the drums, top left: a dark box, a glowing slot.
     */
    drawHopper(g) {
        const top = girderY(TOP_GIRDER, 0) - 62;
        g.push();
        g.translate(4, top);
        g.gradient(this.bevel("hopper", 54, [0.42, 0.45, 0.55], [0.25, 0.27, 0.34], [0.12, 0.13, 0.17]));
        g.rectangle(0, 0, 68, 54, 6);
        const glow = 0.6 + 0.4 * Math.sin(this.time * 6);
        g.color(1, 0.55, 0.15, glow);
        g.rectangle(10, 38, 48, 6, 3);
        g.color(0.95, 0.78, 0.2);
        for (let x = 6; x < 64; x += 14) {
            g.line(x, 6, x + 7, 6, 3);
        }

        g.pop();
    }

    /**
     * The battery on its platform: a green cell, glowing.
     */
    drawGoal(g) {
        const x = 500;
        const y = GIRDERS[GOAL_GIRDER].y1;
        const pulse = 0.5 + 0.5 * Math.sin(this.time * 4);
        const halo = this.gradientOf("halo", () => {
            const gradient = newRadialGradient(0, 0, 60);
            gradient.addColorStop(0, [0.4, 1, 0.5, 0.45]);
            gradient.addColorStop(1, [0.4, 1, 0.5, 0]);
            return gradient;
        });

        g.push();
        g.translate(x, y - 26);
        g.gradient(halo);
        g.circle(0, 0, 50 + pulse * 10);
        g.translate(-14, -22);
        g.gradient(this.bevel("cell", 44, [0.6, 1, 0.65], [0.2, 0.8, 0.35], [0.08, 0.4, 0.15]));
        g.rectangle(0, 0, 28, 44, 6);
        g.color(0.85, 0.9, 0.95);
        g.rectangle(8, -5, 12, 6, 2);
        g.color(1, 1, 1, 0.7);
        g.rectangle(11, 12, 6, 16, 2);
        g.rectangle(6, 17, 16, 6, 2);
        g.pop();
    }

    /**
     * A bolt (a small grey nut) or the shield (a cyan ring), floating.
     */
    drawItem(g, item) {
        const bob = Math.sin(this.time * 3 + item.x) * 3;
        if (item.kind === "shield") {
            g.color(0.35, 0.9, 1, 0.3);
            g.circle(item.x, item.y + bob, 13);
            g.color(0.45, 0.95, 1);
            g.arc(item.x, item.y + bob, 10, 0, 2 * Math.PI, 3);
            return;
        }

        g.color(0.75, 0.78, 0.85);
        g.circle(item.x, item.y + bob, 7);
        g.color(0.25, 0.27, 0.32);
        g.circle(item.x, item.y + bob, 3);
    }

    /**
     * A drum: an orange barrel rolling (its stripes turn).
     */
    drawDrum(g, drum) {
        const body = this.gradientOf("drum", () => {
            const gradient = newRadialGradient(-4, -4, DRUM_RADIUS * 1.6);
            gradient.addColorStop(0, [1, 0.8, 0.45]);
            gradient.addColorStop(0.5, [0.95, 0.5, 0.15]);
            gradient.addColorStop(1, [0.5, 0.2, 0.05]);
            return gradient;
        });

        g.push();
        g.translate(drum.x, drum.y);
        g.color(0.15, 0.06, 0.02);
        g.circle(0, 0, DRUM_RADIUS + 1.5);
        g.gradient(body);
        g.circle(0, 0, DRUM_RADIUS);
        g.rotate(drum.angle);
        g.color(0.3, 0.12, 0.03, 0.8);
        g.line(-DRUM_RADIUS + 2, -4, DRUM_RADIUS - 2, -4, 2);
        g.line(-DRUM_RADIUS + 2, 4, DRUM_RADIUS - 2, 4, 2);
        g.pop();
    }

    /**
     * The robot: legs that walk, a steel body, a head with a glowing visor
     * looking its way, an antenna; blinking while unhurt after a hit; the
     * shield as a ring of light around it.
     */
    drawRobot(g) {
        const robot = this.robot;
        const blinking = this.safeLeft > 0 && Math.floor(this.time * 10) % 2 === 0;
        if (blinking) {
            return;
        }

        g.push();
        g.translate(robot.x, robot.y);

        // the legs, swinging while it runs or climbs
        const swing = Math.sin(robot.runPhase) * 4;
        g.color(0.35, 0.38, 0.45);
        g.rectangle(-9 + swing, -12, 7, 12, 2);
        g.rectangle(2 - swing, -12, 7, 12, 2);

        // the body and the head
        g.translate(-ROBOT_WIDTH / 2, -ROBOT_HEIGHT);
        g.gradient(this.bevel("body", 16, [0.85, 0.9, 0.98], [0.55, 0.62, 0.75], [0.3, 0.34, 0.45]));
        g.rectangle(2, 14, ROBOT_WIDTH - 4, 12, 4);
        g.gradient(this.bevel("head", 14, [0.9, 0.94, 1], [0.6, 0.66, 0.78], [0.35, 0.39, 0.5]));
        g.rectangle(1, 0, ROBOT_WIDTH - 2, 14, 5);

        // the visor, toward where it looks; the antenna
        const visorX = robot.facing > 0 ? 9 : 3;
        g.color(0.3, 0.95, 1);
        g.rectangle(visorX, 4, 14, 5, 2);
        g.color(0.6, 0.65, 0.75);
        g.line(ROBOT_WIDTH / 2, 0, ROBOT_WIDTH / 2, -8, 2);
        const light = 0.5 + 0.5 * Math.sin(this.time * 8);
        g.color(1, 0.35, 0.3, 0.5 + 0.5 * light);
        g.circle(ROBOT_WIDTH / 2, -9, 3);
        g.pop();

        // the shield
        if (this.shieldLeft > 0) {
            const flicker = this.shieldLeft < 1.5 ? 0.5 + 0.5 * Math.sin(this.time * 30) : 1;
            g.color(0.4, 0.9, 1, 0.8 * flicker);
            g.arc(robot.x, robot.y - ROBOT_HEIGHT / 2, 26, this.time * 4, this.time * 4 + 5, 3);
            g.color(0.4, 0.9, 1, 0.15 * flicker);
            g.circle(robot.x, robot.y - ROBOT_HEIGHT / 2, 26);
        }
    }
}
