/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The game of Rebond, a brick breaker: its field (FIELD_WIDTH x
// FIELD_HEIGHT, the band of HUD_HEIGHT at the top left to the interface),
// the paddle, the balls, the bricks of the levels, the bonuses that fall
// (L: a larger paddle, M: more balls, S: a slower ball), the particles of a
// broken brick. It tells what happens through onEvent(name, data) (the
// sounds and the interface listen). In "demo" it plays alone (the menu's
// background): its paddle follows the ball, it never loses.
import { newLinearGradient, newRadialGradient } from "qjsfx/graphics";
import { LEVELS } from "./levels.js";

// The field, and the band at its top where the interface's HUD is.
export const FIELD_WIDTH = 960;
export const FIELD_HEIGHT = 640;
const HUD_HEIGHT = 56;

// The bricks: their grid, their size, the gap between them.
const COLUMNS = 12;
const BRICK_TOP = HUD_HEIGHT + 34;
const BRICK_MARGIN = 24;
const BRICK_GAP = 6;
const BRICK_HEIGHT = 24;
const BRICK_WIDTH = (FIELD_WIDTH - 2 * BRICK_MARGIN - (COLUMNS - 1) * BRICK_GAP) / COLUMNS;

// The paddle: its size, its height above the bottom, its speed at the keys.
const PADDLE_WIDTH = 120;
const PADDLE_WIDE = 180;
const PADDLE_HEIGHT = 16;
const PADDLE_Y = FIELD_HEIGHT - 44;
const PADDLE_KEY_SPEED = 760;

// The ball: its radius, how far it may move at once (no brick crossed), the
// widest angle off the vertical the paddle sends it at, how much faster each
// brick makes it (up to SPEED_UP_MAX).
const BALL_RADIUS = 8;
const BALL_STEP = 4;
const BOUNCE_ANGLE = 60 * Math.PI / 180;
const SPEED_UP = 0.012;
const SPEED_UP_MAX = 1.35;

// The bonuses: the chance a broken brick drops one, their fall, their size,
// how long a larger paddle and a slower ball last, the most balls at once.
const BONUS_CHANCE = 0.16;
const BONUS_SPEED = 170;
const BONUS_WIDTH = 44;
const BONUS_HEIGHT = 18;
const WIDE_SECONDS = 12;
const SLOW_SECONDS = 10;
const SLOW_FACTOR = 0.65;
const MAX_BALLS = 6;

// The particles of a broken brick.
const PARTICLES_PER_BRICK = 14;
const PARTICLE_GRAVITY = 520;

// The lives at the start of a game.
const START_LIVES = 3;

// The colors of the rows of bricks, from the top: warm to cool.
const ROW_COLORS = [
    [0.95, 0.33, 0.35], [0.98, 0.56, 0.25], [0.98, 0.8, 0.25], [0.45, 0.85, 0.4],
    [0.25, 0.78, 0.85], [0.35, 0.55, 0.98], [0.62, 0.45, 0.95], [0.9, 0.45, 0.85],
];
const STEEL = [0.55, 0.58, 0.65];

// The bonuses, their letter and color.
const BONUS_KINDS = [
    { kind: "wide", letter: "L", color: [0.35, 0.75, 1] },
    { kind: "multi", letter: "M", color: [0.95, 0.5, 0.95] },
    { kind: "slow", letter: "S", color: [0.45, 0.9, 0.5] },
];

/**
 * 'color' lightened (amount > 0) or darkened (< 0), each channel toward 1
 * or 0.
 */
function shade(color, amount) {
    return color.map(channel => (amount > 0 ? channel + (1 - channel) * amount : channel * (1 + amount)));
}

/**
 * A vertical gradient of 'color' over 'height' (lighter at the top, darker at
 * the bottom), from y = 0: drawn translated to its shape, shared by every
 * shape of that color.
 */
function bevelGradient(color, height) {
    const gradient = newLinearGradient(0, 0, 0, height);
    gradient.addColorStop(0, shade(color, 0.45));
    gradient.addColorStop(0.45, color);
    gradient.addColorStop(1, shade(color, -0.35));
    return gradient;
}

/**
 * 'value' within from..to.
 */
function clamp(value, from, to) {
    return Math.min(to, Math.max(from, value));
}

export class Game {
    /**
     * A game, its sounds and interface told by 'onEvent(name, data)':
     * "paddle", "wall", "brick" ({ row }), "hard", "bonus", "lose", "level"
     * ({ name }), "over" ({ score }), "score".
     */
    constructor(onEvent) {
        this.onEvent = onEvent;
        this.font = null;                // the letters of the bonuses; null: none drawn
        this.gradients = new Map();      // the bevel gradients, by color
        this.demo = true;
        this.ballSpeed = 520;            // pixels a second at the start of a level
        this.newGame(true, this.ballSpeed);
    }

    // ### Starting ##############################################################

    /**
     * A new game from the first level: 'demo' (played alone, never lost),
     * 'ballSpeed' (pixels a second).
     */
    newGame(demo, ballSpeed) {
        this.demo = demo;
        this.ballSpeed = ballSpeed;
        this.score = 0;
        this.lives = START_LIVES;
        this.combo = 0;
        this.levelIndex = 0;
        this.over = false;
        this.particles = [];
        this.paddleX = FIELD_WIDTH / 2;
        this.startLevel(0);
    }

    /**
     * The level 'index' (taken round the list, faster each round): its
     * bricks, a ball on the paddle.
     */
    startLevel(index) {
        const level = LEVELS[index % LEVELS.length];
        const round = Math.floor(index / LEVELS.length);
        this.levelIndex = index;
        this.levelName = level.name;
        this.roundSpeed = 1 + round * 0.1;
        this.bricksBroken = 0;
        this.bricks = this.bricksOf(level);
        this.bonuses = [];
        this.wideLeft = 0;
        this.slowLeft = 0;
        this.resetBall();
    }

    /**
     * The bricks of 'level', each { x, y, row, hits, steel }.
     */
    bricksOf(level) {
        const bricks = [];
        level.rows.forEach((line, row) => {
            for (let column = 0; column < COLUMNS; column++) {
                const cell = line[column];
                if (cell === "." || cell === undefined) {
                    continue;
                }

                const x = BRICK_MARGIN + column * (BRICK_WIDTH + BRICK_GAP);
                const y = BRICK_TOP + row * (BRICK_HEIGHT + BRICK_GAP);
                const steel = cell === "#";
                const hits = steel ? Infinity : Number(cell);
                bricks.push({ x, y, row, hits, steel });
            }
        });

        return bricks;
    }

    /**
     * One ball, on the paddle, waiting to be launched (at once in the demo).
     */
    resetBall() {
        this.balls = [{ x: this.paddleX, y: PADDLE_Y - BALL_RADIUS, vx: 0, vy: 0, stuck: true }];
        this.launchIn = this.demo ? 0.6 : Infinity;
    }

    // ### Control ###############################################################

    /**
     * The paddle's width now (larger with the bonus).
     */
    paddleWidth() {
        return this.wideLeft > 0 ? PADDLE_WIDE : PADDLE_WIDTH;
    }

    /**
     * The paddle moved to 'x' of the field (the mouse), kept in the field.
     */
    movePaddleTo(x) {
        const half = this.paddleWidth() / 2;
        this.paddleX = clamp(x, half, FIELD_WIDTH - half);
    }

    /**
     * The balls stuck on the paddle leave it, upward a little to the side.
     */
    launch() {
        for (const ball of this.balls) {
            if (ball.stuck) {
                ball.stuck = false;
                const angle = (Math.random() - 0.5) * 0.6;
                ball.vx = Math.sin(angle);
                ball.vy = -Math.cos(angle);
            }
        }

        this.launchIn = Infinity;
    }

    /**
     * The speed of the balls now: the level's, faster with each brick broken,
     * slower with the bonus.
     */
    speed() {
        const speedUp = Math.min(SPEED_UP_MAX, 1 + this.bricksBroken * SPEED_UP);
        const slow = this.slowLeft > 0 ? SLOW_FACTOR : 1;
        return this.ballSpeed * this.roundSpeed * speedUp * slow;
    }

    // ### Update ################################################################

    /**
     * 'dt' seconds of the game; 'keys' the paddle's keys held ({ left, right }).
     */
    update(dt, keys) {
        if (this.over) {
            this.updateParticles(dt);
            return;
        }

        // the paddle: the keys, or the demo's player
        if (this.demo) {
            this.playAlone(dt);
        } else {
            const direction = (keys.right ? 1 : 0) - (keys.left ? 1 : 0);
            this.movePaddleTo(this.paddleX + direction * PADDLE_KEY_SPEED * dt);
        }

        // the bonuses running out, the launch of the demo
        this.wideLeft = Math.max(0, this.wideLeft - dt);
        this.slowLeft = Math.max(0, this.slowLeft - dt);
        this.launchIn -= dt;
        if (this.launchIn <= 0) {
            this.launch();
        }

        // the balls, the bonuses falling, the particles
        for (const ball of [...this.balls]) {
            this.moveBall(ball, dt);
        }

        this.updateBonuses(dt);
        this.updateParticles(dt);
        this.checkEnds();
    }

    /**
     * The demo's player: the paddle under the ball that comes down first,
     * a little to its side (the ball goes off at an angle).
     */
    playAlone(dt) {
        const falling = this.balls.filter(ball => ball.vy > 0 || ball.stuck);
        const lowest = falling.sort((a, b) => b.y - a.y)[0] ?? this.balls[0];
        const target = lowest.x + Math.sin(this.score * 0.37) * 30;
        const step = PADDLE_KEY_SPEED * 1.4 * dt;
        this.movePaddleTo(this.paddleX + clamp(target - this.paddleX, -step, step));
    }

    /**
     * A ball moved for 'dt' seconds in steps of BALL_STEP at most: walls,
     * paddle, bricks; out at the bottom: lost.
     */
    moveBall(ball, dt) {
        // stuck on the paddle: it follows it
        if (ball.stuck) {
            ball.x = this.paddleX;
            ball.y = PADDLE_Y - BALL_RADIUS;
            return;
        }

        const distance = this.speed() * dt;
        const steps = Math.max(1, Math.ceil(distance / BALL_STEP));
        const step = distance / steps;

        for (let i = 0; i < steps; i++) {
            ball.x += ball.vx * step;
            ball.y += ball.vy * step;
            this.bounceOnWalls(ball);
            this.bounceOnPaddle(ball);
            this.bounceOnBricks(ball);
        }

        // out at the bottom
        if (ball.y - BALL_RADIUS > FIELD_HEIGHT) {
            this.balls.splice(this.balls.indexOf(ball), 1);
        }
    }

    /**
     * Back from the left, right and top walls.
     */
    bounceOnWalls(ball) {
        const top = HUD_HEIGHT + BALL_RADIUS;
        let bounced = false;
        if (ball.x < BALL_RADIUS && ball.vx < 0) {
            ball.vx = -ball.vx;
            bounced = true;
        } else if (ball.x > FIELD_WIDTH - BALL_RADIUS && ball.vx > 0) {
            ball.vx = -ball.vx;
            bounced = true;
        }

        if (ball.y < top && ball.vy < 0) {
            ball.vy = -ball.vy;
            bounced = true;
        }

        if (bounced) {
            this.tell("wall");
        }
    }

    /**
     * Back from the paddle, at an angle by where it touched it (its middle:
     * straight up, its ends: BOUNCE_ANGLE); the combo ends.
     */
    bounceOnPaddle(ball) {
        const half = this.paddleWidth() / 2;
        const touches = ball.vy > 0
            && ball.y + BALL_RADIUS >= PADDLE_Y
            && ball.y + BALL_RADIUS <= PADDLE_Y + PADDLE_HEIGHT
            && Math.abs(ball.x - this.paddleX) <= half + BALL_RADIUS;
        if (!touches) {
            return;
        }

        const offset = clamp((ball.x - this.paddleX) / half, -1, 1);
        const angle = offset * BOUNCE_ANGLE;
        ball.vx = Math.sin(angle);
        ball.vy = -Math.cos(angle);
        ball.y = PADDLE_Y - BALL_RADIUS;
        this.combo = 0;
        this.tell("paddle");
        this.tell("score");
    }

    /**
     * Back from the first brick the ball overlaps, along the side it came
     * in by (the smaller overlap); the brick hit.
     */
    bounceOnBricks(ball) {
        const brick = this.bricks.find(b => this.overlaps(ball, b));
        if (brick === undefined) {
            return;
        }

        // how deep it is in, from each side
        const intoX = Math.min(ball.x + BALL_RADIUS - brick.x, brick.x + BRICK_WIDTH - (ball.x - BALL_RADIUS));
        const intoY = Math.min(ball.y + BALL_RADIUS - brick.y, brick.y + BRICK_HEIGHT - (ball.y - BALL_RADIUS));
        if (intoX < intoY) {
            ball.vx = ball.x < brick.x + BRICK_WIDTH / 2 ? -Math.abs(ball.vx) : Math.abs(ball.vx);
        } else {
            ball.vy = ball.y < brick.y + BRICK_HEIGHT / 2 ? -Math.abs(ball.vy) : Math.abs(ball.vy);
        }

        this.hitBrick(brick);
    }

    /**
     * True when the ball (a circle) overlaps the brick (a rectangle).
     */
    overlaps(ball, brick) {
        const nearestX = clamp(ball.x, brick.x, brick.x + BRICK_WIDTH);
        const nearestY = clamp(ball.y, brick.y, brick.y + BRICK_HEIGHT);
        const dx = ball.x - nearestX;
        const dy = ball.y - nearestY;
        return dx * dx + dy * dy < BALL_RADIUS * BALL_RADIUS;
    }

    /**
     * A brick hit: steel only rings; else it loses a hit, broken at the last
     * one (points by the combo, particles, maybe a bonus).
     */
    hitBrick(brick) {
        if (brick.steel) {
            this.tell("hard");
            return;
        }

        brick.hits--;
        if (brick.hits > 0) {
            this.addScore(2);
            this.tell("hard");
            return;
        }

        // broken
        this.bricks.splice(this.bricks.indexOf(brick), 1);
        this.bricksBroken++;
        this.combo++;
        const multiplier = 1 + Math.floor(this.combo / 4);
        this.addScore(10 * multiplier);
        this.burst(brick);
        this.maybeDropBonus(brick);
        this.tell("brick", { row: brick.row });
    }

    /**
     * Points added (none in the demo).
     */
    addScore(points) {
        if (!this.demo) {
            this.score += points;
        }

        this.tell("score");
    }

    // ### Bonuses ###############################################################

    /**
     * Sometimes a bonus falls from the brick broken.
     */
    maybeDropBonus(brick) {
        if (Math.random() >= BONUS_CHANCE) {
            return;
        }

        const kind = BONUS_KINDS[Math.floor(Math.random() * BONUS_KINDS.length)];
        this.bonuses.push({ ...kind, x: brick.x + BRICK_WIDTH / 2, y: brick.y + BRICK_HEIGHT / 2 });
    }

    /**
     * The bonuses fall; one the paddle catches takes effect.
     */
    updateBonuses(dt) {
        const half = this.paddleWidth() / 2;
        for (const bonus of [...this.bonuses]) {
            bonus.y += BONUS_SPEED * dt;
            const caught = Math.abs(bonus.x - this.paddleX) < half + BONUS_WIDTH / 2
                && Math.abs(bonus.y - (PADDLE_Y + PADDLE_HEIGHT / 2)) < (PADDLE_HEIGHT + BONUS_HEIGHT) / 2;
            const gone = bonus.y - BONUS_HEIGHT > FIELD_HEIGHT;
            if (caught) {
                this.applyBonus(bonus.kind);
            }

            if (caught || gone) {
                this.bonuses.splice(this.bonuses.indexOf(bonus), 1);
            }
        }
    }

    /**
     * A bonus caught: a larger paddle, two more balls from each (up to
     * MAX_BALLS), or slower balls.
     */
    applyBonus(kind) {
        if (kind === "wide") {
            this.wideLeft = WIDE_SECONDS;
        } else if (kind === "slow") {
            this.slowLeft = SLOW_SECONDS;
        } else {
            this.splitBalls();
        }

        this.tell("bonus");
    }

    /**
     * Each moving ball gives two more, turned 25 degrees to each side.
     */
    splitBalls() {
        const turn = 25 * Math.PI / 180;
        for (const ball of [...this.balls]) {
            for (const side of [-1, 1]) {
                if (ball.stuck || this.balls.length >= MAX_BALLS) {
                    continue;
                }

                const angle = Math.atan2(ball.vx, -ball.vy) + side * turn;
                this.balls.push({ x: ball.x, y: ball.y, vx: Math.sin(angle), vy: -Math.cos(angle), stuck: false });
            }
        }
    }

    // ### Particles #############################################################

    /**
     * The pieces of a broken brick, flying off.
     */
    burst(brick) {
        const color = ROW_COLORS[brick.row % ROW_COLORS.length];
        for (let i = 0; i < PARTICLES_PER_BRICK; i++) {
            const angle = Math.random() * 2 * Math.PI;
            const speed = 60 + Math.random() * 220;
            const life = 0.5 + Math.random() * 0.4;
            this.particles.push({
                x: brick.x + Math.random() * BRICK_WIDTH,
                y: brick.y + Math.random() * BRICK_HEIGHT,
                vx: Math.cos(angle) * speed,
                vy: Math.sin(angle) * speed - 120,
                life,
                age: 0,
                color,
            });
        }
    }

    /**
     * The particles move, fall, and go when old.
     */
    updateParticles(dt) {
        for (const particle of this.particles) {
            particle.age += dt;
            particle.vy += PARTICLE_GRAVITY * dt;
            particle.x += particle.vx * dt;
            particle.y += particle.vy * dt;
        }

        this.particles = this.particles.filter(particle => particle.age < particle.life);
    }

    // ### Ends ##################################################################

    /**
     * No ball left: a life lost (none in the demo), the game over at the
     * last; no brick to break left: the next level.
     */
    checkEnds() {
        if (this.balls.length === 0) {
            this.loseBall();
        }

        const breakable = this.bricks.some(brick => !brick.steel);
        if (!breakable) {
            this.startLevel(this.levelIndex + 1);
            this.tell("level", { name: this.levelName });
        }
    }

    /**
     * The last ball lost.
     */
    loseBall() {
        this.combo = 0;
        if (!this.demo) {
            this.lives--;
            this.tell("lose");
        }

        if (this.lives <= 0) {
            this.over = true;
            this.tell("over", { score: this.score });
            return;
        }

        this.wideLeft = 0;
        this.slowLeft = 0;
        this.resetBall();
        this.tell("score");
    }

    /**
     * Tells what happened (no sound in the demo but the level's change).
     */
    tell(name, data = {}) {
        this.onEvent(name, { ...data, demo: this.demo });
    }

    // ### Drawing ###############################################################

    /**
     * The bevel gradient of 'color' for a shape 'height' high, made once.
     */
    gradientOf(color, height) {
        const key = `${color.join(",")}/${height}`;
        if (!this.gradients.has(key)) {
            this.gradients.set(key, bevelGradient(color, height));
        }

        return this.gradients.get(key);
    }

    /**
     * The color of a brick: its row's, darker the more hits it takes; steel.
     */
    brickColor(brick) {
        if (brick.steel) {
            return STEEL;
        }

        const color = ROW_COLORS[brick.row % ROW_COLORS.length];
        return shade(color, -0.22 * (brick.hits - 1));
    }

    /**
     * The field in the field's coordinates (the caller places and scales
     * it): its frame, the bricks, the bonuses, the paddle, the balls, the
     * particles.
     */
    draw(g) {
        this.drawFrame(g);

        for (const brick of this.bricks) {
            this.drawBrick(g, brick);
        }

        for (const bonus of this.bonuses) {
            this.drawBonus(g, bonus);
        }

        this.drawPaddle(g);

        for (const ball of this.balls) {
            this.drawBall(g, ball);
        }

        for (const particle of this.particles) {
            const fade = 1 - particle.age / particle.life;
            const [red, green, blue] = particle.color;
            g.color(red, green, blue, fade);
            g.rectangle(particle.x - 2, particle.y - 2, 4, 4, 1);
        }
    }

    /**
     * The edges of the field: a thin light line on the sides and the top.
     */
    drawFrame(g) {
        g.color(0.4, 0.5, 0.8, 0.35);
        g.line(1, HUD_HEIGHT, 1, FIELD_HEIGHT, 2);
        g.line(FIELD_WIDTH - 1, HUD_HEIGHT, FIELD_WIDTH - 1, FIELD_HEIGHT, 2);
        g.line(0, HUD_HEIGHT, FIELD_WIDTH, HUD_HEIGHT, 2);
    }

    /**
     * A brick: its bevel gradient, a light line along its top; a brick that
     * takes more hits shows a white outline.
     */
    drawBrick(g, brick) {
        g.push();
        g.translate(brick.x, brick.y);
        g.gradient(this.gradientOf(this.brickColor(brick), BRICK_HEIGHT));
        g.rectangle(0, 0, BRICK_WIDTH, BRICK_HEIGHT, 5);
        g.color(1, 1, 1, 0.35);
        g.line(5, 2, BRICK_WIDTH - 5, 2, 1);
        if (!brick.steel && brick.hits > 1) {
            g.color(1, 1, 1, 0.12 * brick.hits);
            g.line(4, BRICK_HEIGHT - 2, BRICK_WIDTH - 4, BRICK_HEIGHT - 2, 2);
        }

        g.pop();
    }

    /**
     * A bonus: a pill of its color, its letter in its middle.
     */
    drawBonus(g, bonus) {
        g.push();
        g.translate(bonus.x - BONUS_WIDTH / 2, bonus.y - BONUS_HEIGHT / 2);
        g.gradient(this.gradientOf(bonus.color, BONUS_HEIGHT));
        g.rectangle(0, 0, BONUS_WIDTH, BONUS_HEIGHT, BONUS_HEIGHT / 2);
        if (this.font !== null) {
            const left = (BONUS_WIDTH - this.font.width(bonus.letter)) / 2;
            const top = (BONUS_HEIGHT - this.font.lineHeight) / 2;
            g.font(this.font);
            g.color(0.08, 0.1, 0.16);
            g.print(bonus.letter, left, top);
        }

        g.pop();
    }

    /**
     * The paddle: a bevelled pill, a glow under it while it is larger.
     */
    drawPaddle(g) {
        const width = this.paddleWidth();
        g.push();
        g.translate(this.paddleX - width / 2, PADDLE_Y);
        if (this.wideLeft > 0) {
            g.color(0.35, 0.75, 1, 0.25);
            g.rectangle(-6, -6, width + 12, PADDLE_HEIGHT + 12, PADDLE_HEIGHT);
        }

        g.gradient(this.gradientOf([0.82, 0.86, 0.95], PADDLE_HEIGHT));
        g.rectangle(0, 0, width, PADDLE_HEIGHT, PADDLE_HEIGHT / 2);
        g.color(0.26, 0.52, 0.96);
        g.rectangle(10, PADDLE_HEIGHT / 2 - 2, width - 20, 4, 2);
        g.pop();
    }

    /**
     * A ball: a shiny sphere (a radial gradient lit from its top left).
     */
    drawBall(g, ball) {
        if (this.ballGradient === undefined) {
            this.ballGradient = newRadialGradient(-3, -3, BALL_RADIUS * 1.6);
            this.ballGradient.addColorStop(0, [1, 1, 1]);
            this.ballGradient.addColorStop(0.35, [0.85, 0.92, 1]);
            this.ballGradient.addColorStop(1, [0.35, 0.5, 0.85]);
        }

        g.push();
        g.translate(ball.x, ball.y);
        g.color(0.6, 0.8, 1, 0.18);
        g.circle(0, 0, BALL_RADIUS + 5);
        g.gradient(this.ballGradient);
        g.circle(0, 0, BALL_RADIUS);
        g.pop();
    }
}
