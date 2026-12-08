/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The game of Empilo, falling blocks of our own (user, 2026-12-08): pieces
// of 3 to 5 cells (pieces.js) come in at the top of the well (well.js),
// drawn from a shuffled bag that holds more pieces of 5 cells level after
// level. They move, turn, fall faster or all at once; a full row goes, in a
// flash and particles. The next pieces are shown, one may be kept aside (the
// reserve), a ghost shows where the piece falls. Its field is FIELD_WIDTH x
// FIELD_HEIGHT, the band of HUD_HEIGHT at its top left to the interface. It
// tells what happens through onEvent(name, data) (the sounds and the
// interface listen). In "demo" it plays alone (the menu's background,
// ai.js), and a lost demo starts again.
import { newLinearGradient } from "qjsfx/graphics";
import { PIECES, SMALL_PIECES, LARGE_PIECES } from "./pieces.js";
import { COLUMNS, ROWS, HIDDEN, TOTAL_ROWS, emptyRow, newWell, fits, landingRow, fullRows, spawnPlace } from "./well.js";
import { bestPlacement } from "./ai.js";

// The field, and the band at its top where the interface's HUD is.
export const FIELD_WIDTH = 960;
export const FIELD_HEIGHT = 640;
const HUD_HEIGHT = 56;

// The well on the field: its cells' side, its place.
const CELL = 25;
const WELL_WIDTH = COLUMNS * CELL;
const WELL_HEIGHT = ROWS * CELL;
const WELL_X = (FIELD_WIDTH - WELL_WIDTH) / 2;
const WELL_Y = HUD_HEIGHT + 18;

// The panels at its sides: the reserve on the left, the next pieces on the
// right; the cells of the pieces they show.
const PANEL_WIDTH = 130;
const PANEL_GAP = 40;
const HOLD_X = WELL_X - PANEL_GAP - PANEL_WIDTH;
const NEXT_X = WELL_X + WELL_WIDTH + PANEL_GAP;
const PANEL_TITLE = 34;
const SLOT_HEIGHT = 92;
const PREVIEW_CELL = 19;
const NEXT_SHOWN = 3;

// The fall: seconds a row at level 1, faster by GRAVITY_FACTOR each level,
// never under GRAVITY_MIN; the soft drop's. A piece that touches down locks
// LOCK_DELAY seconds later; moving or turning it puts that off, LOCK_RESETS
// times at most.
const GRAVITY_START = 0.8;
const GRAVITY_FACTOR = 0.82;
const GRAVITY_MIN = 0.04;
const SOFT_DROP_INTERVAL = 0.03;
const LOCK_DELAY = 0.5;
const LOCK_RESETS = 15;

// A side key held: a first move, then again after DAS_DELAY seconds, then
// each DAS_REPEAT seconds.
const DAS_DELAY = 0.16;
const DAS_REPEAT = 0.045;

// Where a turned piece may go when its place is taken: the moves tried, in
// order (columns, rows; up is negative).
const KICKS = [[0, 0], [-1, 0], [1, 0], [0, -1], [-2, 0], [2, 0], [-1, -1], [1, -1]];

// The levels: rows to clear for the next one; the pieces of 5 cells in a
// bag at level 1, one more each LEVELS_PER_LARGE levels.
const LINES_PER_LEVEL = 10;
const LARGE_AT_START = 2;
const LEVELS_PER_LARGE = 2;

// The points: rows cleared at once (up to 5, the long piece of 5 cells
// standing), times the level; each clear in a row after the first; a row of
// soft drop, of hard drop.
const LINE_POINTS = [0, 100, 300, 500, 800, 1200];
const COMBO_POINTS = 50;
const SOFT_POINTS = 1;
const HARD_POINTS = 2;

// What a clear of several rows is called.
const CLEAR_NAMES = ["", "", "Double", "Triple", "Quadruple", "Quintuple !"];

// The effects: the time full rows take to go, the particles of a cell, the
// floating texts, the trail of a hard drop, the grey that climbs the well
// at the end (rows a second).
const CLEAR_SECONDS = 0.35;
const PARTICLES_PER_CELL = 4;
const PARTICLE_GRAVITY = 600;
const TEXT_SECONDS = 1.2;
const TRAIL_SECONDS = 0.25;
const GREY_SPEED = 30;
const GREY = [0.36, 0.38, 0.44];

// The demo: its level, the time between two moves of its player, how long
// a lost demo stays before the next.
const DEMO_LEVEL = 3;
const DEMO_STEP = 0.08;
const DEMO_RESTART = 2.5;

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
    gradient.addColorStop(0, shade(color, 0.5));
    gradient.addColorStop(0.5, color);
    gradient.addColorStop(1, shade(color, -0.4));
    return gradient;
}

/**
 * 'items' in a random order (Fisher-Yates), in place.
 */
function shuffle(items) {
    for (let i = items.length - 1; i > 0; i--) {
        const j = Math.floor(Math.random() * (i + 1));
        [items[i], items[j]] = [items[j], items[i]];
    }

    return items;
}

/**
 * The left of a column of the well on the field.
 */
function columnX(column) {
    return WELL_X + column * CELL;
}

/**
 * The top of a row of the well on the field (the hidden rows above it).
 */
function rowY(row) {
    return WELL_Y + (row - HIDDEN) * CELL;
}

export class Game {
    /**
     * A game, its sounds and interface told by 'onEvent(name, data)':
     * "move", "rotate", "drop", "lock", "hold", "clear" ({ count }),
     * "level" ({ level }), "over" ({ score }).
     */
    constructor(onEvent) {
        this.onEvent = onEvent;
        this.font = null;                // the titles of the panels; null: none drawn
        this.textFont = null;            // the help of the keys
        this.bigFont = null;             // the floating texts
        this.showGhost = true;           // the ghost of where the piece falls
        this.gradients = new Map();      // the bevel gradients, by color and height
        this.newDemo();
    }

    // ### Starting ##############################################################

    /**
     * A new game: 'demo' (played alone, started again when lost), at
     * 'startLevel' (1 and more).
     */
    newGame(demo, startLevel) {
        this.demo = demo;
        this.startLevel = startLevel;
        this.level = startLevel;
        this.score = 0;
        this.lines = 0;
        this.combo = 0;
        this.well = newWell();
        this.bag = [];
        this.queue = [];
        this.held = null;                // index of the piece in reserve
        this.holdUsed = false;           // the reserve was used for this piece
        this.piece = null;               // { index, rotation, x, y }: the box's place
        this.clearing = null;            // { rows, time }: full rows going
        this.over = false;
        this.overTime = 0;
        this.restartIn = 0;
        this.das = { direction: 0, timer: 0 };
        this.plan = null;                // the demo's { rotation, x }
        this.demoTimer = 0;
        this.particles = [];
        this.texts = [];
        this.trails = [];
        this.shake = 0;
        this.fillQueue();
        this.spawnNext();
    }

    /**
     * A new game played alone, at DEMO_LEVEL.
     */
    newDemo() {
        this.newGame(true, DEMO_LEVEL);
    }

    /**
     * The queue holds at least the next pieces shown and the one after,
     * from bags shuffled one after the other.
     */
    fillQueue() {
        while (this.queue.length <= NEXT_SHOWN) {
            if (this.bag.length === 0) {
                this.bag = this.newBag();
            }

            this.queue.push(this.bag.pop());
        }
    }

    /**
     * A bag: each piece of 3 and 4 cells once, and some pieces of 5 cells
     * taken at random (more as the levels go), shuffled.
     */
    newBag() {
        const largeCount = LARGE_AT_START + Math.floor((this.level - 1) / LEVELS_PER_LARGE);
        const large = shuffle([...LARGE_PIECES]).slice(0, Math.min(largeCount, LARGE_PIECES.length));
        return shuffle([...SMALL_PIECES, ...large]);
    }

    /**
     * The next piece of the queue comes in.
     */
    spawnNext() {
        const index = this.queue.shift();
        this.fillQueue();
        this.spawn(index);
    }

    /**
     * The piece 'index' comes in at the top; no room for it: the game is
     * over. In the demo, its player chooses where it goes.
     */
    spawn(index) {
        const place = spawnPlace(PIECES[index]);
        this.piece = { index, rotation: 0, x: place.x, y: place.y };
        this.gravityTimer = 0;
        this.lockTimer = 0;
        this.lockResets = 0;
        this.lowestY = place.y;

        const hasRoom = fits(this.well, this.cellsOf(this.piece), place.x, place.y);
        if (!hasRoom) {
            this.gameOver();
            return;
        }

        if (this.demo) {
            this.plan = bestPlacement(this.well, PIECES[index], place.y);
            this.demoTimer = DEMO_STEP * 2;
        }
    }

    // ### Control ###############################################################

    /**
     * The cells of the box of 'piece' (its rotation's), [column, row] in it.
     */
    cellsOf(piece) {
        return PIECES[piece.index].rotations[piece.rotation];
    }

    /**
     * True when a piece can be moved now (one falls, the game goes on).
     */
    canControl() {
        return this.piece !== null && this.clearing === null && !this.over;
    }

    /**
     * True when the piece cannot fall one more row.
     */
    isGrounded() {
        return !fits(this.well, this.cellsOf(this.piece), this.piece.x, this.piece.y + 1);
    }

    /**
     * The piece moved by 'dx' columns and 'dy' rows if it fits there; true
     * if it moved.
     */
    tryMove(dx, dy) {
        const x = this.piece.x + dx;
        const y = this.piece.y + dy;
        if (!fits(this.well, this.cellsOf(this.piece), x, y)) {
            return false;
        }

        this.piece.x = x;
        this.piece.y = y;
        this.putOffLock();
        return true;
    }

    /**
     * A move or a turn of a piece that touches down puts its lock off, a
     * few times only.
     */
    putOffLock() {
        const canPutOff = this.isGrounded() && this.lockResets < LOCK_RESETS;
        if (canPutOff) {
            this.lockTimer = 0;
            this.lockResets++;
        }
    }

    /**
     * The piece one column to the left (-1) or right (1).
     */
    shift(direction) {
        const moved = this.tryMove(direction, 0);
        if (moved) {
            this.tell("move");
        }

        return moved;
    }

    /**
     * The piece turned a quarter, clockwise (1) or not (-1), moved aside or
     * up a little when its place is taken (KICKS).
     */
    rotate(direction) {
        if (!this.canControl()) {
            return false;
        }

        const rotation = (this.piece.rotation + direction + 4) % 4;
        const cells = PIECES[this.piece.index].rotations[rotation];

        for (const [dx, dy] of KICKS) {
            const x = this.piece.x + dx;
            const y = this.piece.y + dy;
            if (!fits(this.well, cells, x, y)) {
                continue;
            }

            this.piece = { ...this.piece, rotation, x, y };
            this.putOffLock();
            this.tell("rotate");
            return true;
        }

        return false;
    }

    /**
     * The piece falls all the way down and locks there at once.
     */
    hardDrop() {
        if (!this.canControl()) {
            return;
        }

        // down, its trail behind it
        const from = this.piece.y;
        const to = landingRow(this.well, this.cellsOf(this.piece), this.piece.x, from);
        this.addTrail(from, to);
        this.piece.y = to;

        // the points of the fall, a jolt
        if (!this.demo) {
            this.score += HARD_POINTS * (to - from);
        }

        this.shake = Math.max(this.shake, 3);
        this.tell("drop");
        this.lock(false);
    }

    /**
     * The piece put in reserve, the one there (if any) coming in in its
     * place; once for each piece.
     */
    hold() {
        const canHold = this.canControl() && !this.holdUsed;
        if (!canHold) {
            return;
        }

        const current = this.piece.index;
        const kept = this.held;
        this.held = current;
        this.tell("hold");

        if (kept === null) {
            this.spawnNext();
        } else {
            this.spawn(kept);
        }

        this.holdUsed = true;
    }

    // ### Update ################################################################

    /**
     * 'dt' seconds of the game; 'keys' the keys held ({ left, right, down }).
     */
    update(dt, keys) {
        this.updateEffects(dt);

        // over: the grey climbs; the demo starts again
        if (this.over) {
            this.overTime += dt;
            this.restartIn -= dt;
            const restarts = this.demo && this.restartIn <= 0;
            if (restarts) {
                this.newDemo();
            }

            return;
        }

        // full rows going: nothing else moves
        if (this.clearing !== null) {
            this.clearing.time -= dt;
            if (this.clearing.time <= 0) {
                this.finishClear();
            }

            return;
        }

        // the moves: the keys, or the demo's player
        if (this.demo) {
            this.playAlone(dt);
        } else {
            this.handleKeys(dt, keys);
        }

        // the fall (the piece may be locked already by a drop)
        if (!this.canControl()) {
            return;
        }

        const soft = !this.demo && keys.down;
        this.fall(dt, soft);
    }

    /**
     * The side keys: a move at the press, then again while held (DAS_DELAY,
     * then DAS_REPEAT).
     */
    handleKeys(dt, keys) {
        const direction = (keys.right ? 1 : 0) - (keys.left ? 1 : 0);

        // none, or both: no move
        if (direction === 0) {
            this.das = { direction: 0, timer: 0 };
            return;
        }

        // a new direction: a move at once
        if (direction !== this.das.direction) {
            this.das = { direction, timer: DAS_DELAY };
            this.shift(direction);
            return;
        }

        // held: the repeats due
        this.das.timer -= dt;
        while (this.das.timer <= 0) {
            this.das.timer += DAS_REPEAT;
            if (!this.shift(direction)) {
                break;
            }
        }
    }

    /**
     * The seconds a row now (the level's).
     */
    gravityInterval() {
        return Math.max(GRAVITY_MIN, GRAVITY_START * GRAVITY_FACTOR ** (this.level - 1));
    }

    /**
     * The piece falls for 'dt' seconds ('soft': faster, a point a row);
     * once it touches down, it locks LOCK_DELAY seconds later.
     */
    fall(dt, soft) {
        // touching down: the lock comes
        if (this.isGrounded()) {
            this.gravityTimer = 0;
            this.lockTimer += dt;
            if (this.lockTimer >= LOCK_DELAY) {
                this.lock(true);
            }

            return;
        }

        // falling: the rows due
        const interval = soft ? Math.min(SOFT_DROP_INTERVAL, this.gravityInterval()) : this.gravityInterval();
        this.lockTimer = 0;
        this.gravityTimer += dt;

        while (this.gravityTimer >= interval && !this.isGrounded()) {
            this.gravityTimer -= interval;
            this.piece.y++;
            if (soft) {
                this.score += SOFT_POINTS;
            }

            // lower than ever: its lock may be put off again
            if (this.piece.y > this.lowestY) {
                this.lowestY = this.piece.y;
                this.lockResets = 0;
            }
        }
    }

    /**
     * The demo's player: each DEMO_STEP, a turn toward its plan, else a
     * column toward it, else the drop.
     */
    playAlone(dt) {
        this.demoTimer -= dt;
        if (this.demoTimer > 0) {
            return;
        }

        this.demoTimer = DEMO_STEP;

        // no place found: down as it is
        if (this.plan === null) {
            this.hardDrop();
            return;
        }

        // the turn first (given up when it cannot turn)
        if (this.piece.rotation !== this.plan.rotation) {
            if (!this.rotate(1)) {
                this.plan.rotation = this.piece.rotation;
            }

            return;
        }

        // then the column, then down
        const direction = Math.sign(this.plan.x - this.piece.x);
        const moved = direction !== 0 && this.shift(direction);
        if (!moved) {
            this.hardDrop();
        }
    }

    // ### Rows ##################################################################

    /**
     * The piece set in the well ('quiet': no sound, a hard drop made one);
     * locked above the well: over. Full rows start to go, else the next
     * piece comes in.
     */
    lock(quiet) {
        // its cells, lit
        const piece = PIECES[this.piece.index];
        const cells = this.cellsOf(this.piece);
        for (const [cellX, cellY] of cells) {
            this.well[this.piece.y + cellY][this.piece.x + cellX] = { color: piece.color, flash: 1 };
        }

        const boxY = this.piece.y;
        this.piece = null;
        this.holdUsed = false;
        if (!quiet) {
            this.tell("lock");
        }

        // all above the well: over
        const allAbove = cells.every(([, cellY]) => boxY + cellY < HIDDEN);
        if (allAbove) {
            this.gameOver();
            return;
        }

        // full rows go; else the next piece
        const full = fullRows(this.well);
        if (full.length === 0) {
            this.combo = 0;
            this.spawnNext();
            return;
        }

        this.clearing = { rows: full, time: CLEAR_SECONDS };
        this.burstRows(full);
        this.scoreRows(full.length);
        this.tell("clear", { count: full.length });
    }

    /**
     * The full rows taken out, the rows above coming down, empty rows at the
     * top; the next piece.
     */
    finishClear() {
        const going = new Set(this.clearing.rows);
        const kept = this.well.filter((row, index) => !going.has(index));
        const added = Array.from({ length: going.size }, emptyRow);
        this.well = [...added, ...kept];
        this.clearing = null;
        this.spawnNext();
    }

    /**
     * The points of 'count' rows at once (and of a clear in a row), the
     * rows counted, the level; what it was, floating over the well.
     */
    scoreRows(count) {
        // the points
        this.combo++;
        const points = LINE_POINTS[count] * this.level + COMBO_POINTS * (this.combo - 1) * this.level;
        if (!this.demo) {
            this.score += points;
        }

        // the floating texts: what it was, the combo
        const middle = WELL_X + WELL_WIDTH / 2;
        const y = WELL_Y + WELL_HEIGHT * 0.38;
        const name = CLEAR_NAMES[count];
        const label = name === "" ? `+${points}` : `${name}  +${points}`;
        this.addText(label, middle, y, [1, 1, 1]);
        if (this.combo > 1) {
            this.addText(`Combo ×${this.combo}`, middle, y + 40, [1, 0.8, 0.35]);
        }

        if (count >= 3) {
            this.shake = Math.max(this.shake, 2 + count * 1.5);
        }

        // the rows, the level (the demo's stays: faster, its player could
        // not follow)
        this.lines += count;
        const level = this.startLevel + Math.floor(this.lines / LINES_PER_LEVEL);
        const levelsUp = level > this.level && !this.demo;
        if (levelsUp) {
            this.level = level;
            this.addText(`Niveau ${level}`, middle, y - 50, [0.45, 0.9, 1]);
            this.tell("level", { level });
        }
    }

    /**
     * The game is over: the grey climbs the well; the demo starts again a
     * little later.
     */
    gameOver() {
        this.over = true;
        this.piece = null;
        this.overTime = 0;
        this.restartIn = DEMO_RESTART;
        this.tell("over", { score: this.score });
    }

    /**
     * Tells what happened.
     */
    tell(name, data = {}) {
        this.onEvent(name, { ...data, demo: this.demo });
    }

    // ### Effects ###############################################################

    /**
     * The particles of the cells of 'rows', flying off.
     */
    burstRows(rows) {
        for (const row of rows) {
            for (let column = 0; column < COLUMNS; column++) {
                this.burstCell(column, row, this.well[row][column].color);
            }
        }
    }

    /**
     * The particles of one cell.
     */
    burstCell(column, row, color) {
        for (let i = 0; i < PARTICLES_PER_CELL; i++) {
            const angle = Math.random() * 2 * Math.PI;
            const speed = 80 + Math.random() * 260;
            this.particles.push({
                x: columnX(column) + Math.random() * CELL,
                y: rowY(row) + Math.random() * CELL,
                vx: Math.cos(angle) * speed,
                vy: Math.sin(angle) * speed - 160,
                life: 0.5 + Math.random() * 0.5,
                age: 0,
                color,
            });
        }
    }

    /**
     * A text floating up over the well, then fading.
     */
    addText(text, x, y, color) {
        this.texts.push({ text, x, y, color, age: 0 });
    }

    /**
     * The trail of a hard drop from row 'from' to 'to': a streak over each
     * column of the piece.
     */
    addTrail(from, to) {
        const piece = PIECES[this.piece.index];
        const cells = this.cellsOf(this.piece);
        const columns = new Set(cells.map(([x]) => this.piece.x + x));
        const top = Math.min(...cells.map(([, y]) => y));
        for (const column of columns) {
            this.trails.push({ column, from: from + top, to: to + top, color: piece.color, age: 0 });
        }
    }

    /**
     * The effects age: particles, texts, trails, the light of locked cells,
     * the jolt.
     */
    updateEffects(dt) {
        // the particles move and fall
        for (const particle of this.particles) {
            particle.age += dt;
            particle.vy += PARTICLE_GRAVITY * dt;
            particle.x += particle.vx * dt;
            particle.y += particle.vy * dt;
        }

        this.particles = this.particles.filter(particle => particle.age < particle.life);

        // the texts and the trails
        for (const text of this.texts) {
            text.age += dt;
        }

        this.texts = this.texts.filter(text => text.age < TEXT_SECONDS);

        for (const trail of this.trails) {
            trail.age += dt;
        }

        this.trails = this.trails.filter(trail => trail.age < TRAIL_SECONDS);

        // the cells just locked lose their light; the jolt calms down
        for (const row of this.well) {
            for (const cell of row) {
                if (cell !== null && cell.flash > 0) {
                    cell.flash = Math.max(0, cell.flash - dt * 3);
                }
            }
        }

        this.shake = Math.max(0, this.shake - dt * 30);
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
     * The field in the field's coordinates (the caller places and scales
     * it): the well and what is in it (jolted), the panels, the help.
     */
    draw(g) {
        // the jolt
        const dx = (Math.random() - 0.5) * this.shake;
        const dy = (Math.random() - 0.5) * this.shake;
        g.push();
        g.translate(dx, dy);

        // the well, its cells, the piece and its ghost
        this.drawWell(g);
        this.drawCells(g);
        this.drawTrails(g);
        if (this.piece !== null) {
            this.drawPiece(g);
        }

        // the particles, the texts
        this.drawParticles(g);
        this.drawTexts(g);
        g.pop();

        // around it
        this.drawHold(g);
        this.drawNext(g);
        this.drawHelp(g);
    }

    /**
     * A panel: a neon frame (a glow, a lit border, a dark inside), rounded.
     */
    drawFrame(g, x, y, width, height) {
        g.color(0.35, 0.8, 1, 0.07);
        g.rectangle(x - 14, y - 14, width + 28, height + 28, 20);
        g.color(0.4, 0.85, 1, 0.55);
        g.rectangle(x - 4, y - 4, width + 8, height + 8, 10);
        g.color(0.03, 0.04, 0.09, 0.9);
        g.rectangle(x - 2, y - 2, width + 4, height + 4, 8);
    }

    /**
     * The well: its frame, faint lines between its cells.
     */
    drawWell(g) {
        this.drawFrame(g, WELL_X, WELL_Y, WELL_WIDTH, WELL_HEIGHT);

        g.color(0.5, 0.7, 1, 0.06);
        for (let column = 1; column < COLUMNS; column++) {
            g.line(columnX(column), WELL_Y, columnX(column), WELL_Y + WELL_HEIGHT, 1);
        }

        for (let row = 1; row < ROWS; row++) {
            const y = WELL_Y + row * CELL;
            g.line(WELL_X, y, WELL_X + WELL_WIDTH, y, 1);
        }
    }

    /**
     * A cell, a crystal: a glow, a bevel, a lighter facet in its middle, a
     * shine along its top; 'flash' (0..1) lights it white. 'size' is its
     * side, (x, y) its top left.
     */
    drawCell(g, x, y, size, color, flash) {
        const side = size - 2;
        const radius = side * 0.22;
        const [red, green, blue] = color;
        g.push();
        g.translate(x + 1, y + 1);

        // the glow, the body
        g.color(red, green, blue, 0.16);
        g.rectangle(-3, -3, side + 6, side + 6, radius + 3);
        g.gradient(this.gradientOf(color, side));
        g.rectangle(0, 0, side, side, radius);

        // the facet, the shine
        const [facetRed, facetGreen, facetBlue] = shade(color, 0.35);
        g.color(facetRed, facetGreen, facetBlue, 0.5);
        g.rectangle(side * 0.27, side * 0.27, side * 0.46, side * 0.46, side * 0.1);
        g.color(1, 1, 1, 0.5);
        g.line(side * 0.22, 1.5, side * 0.78, 1.5, 1);

        // the light of a cell just locked or going
        if (flash > 0) {
            g.color(1, 1, 1, flash * 0.75);
            g.rectangle(0, 0, side, side, radius);
        }

        g.pop();
    }

    /**
     * The cells of the well (the rows shown): the full rows going shrink
     * and light up; at the end the grey climbs from the bottom.
     */
    drawCells(g) {
        const going = this.clearing === null ? new Set() : new Set(this.clearing.rows);
        const left = this.clearing === null ? 1 : Math.max(0, this.clearing.time / CLEAR_SECONDS);
        const greyRows = this.over ? Math.floor(this.overTime * GREY_SPEED) : 0;

        for (let row = HIDDEN; row < TOTAL_ROWS; row++) {
            const isGoing = going.has(row);
            const isGrey = TOTAL_ROWS - 1 - row < greyRows;

            for (let column = 0; column < COLUMNS; column++) {
                const cell = this.well[row][column];
                if (cell === null) {
                    continue;
                }

                // a row going: smaller, whiter
                const size = isGoing ? CELL * left : CELL;
                const offset = (CELL - size) / 2;
                const flash = isGoing ? 1 - left : cell.flash;
                const color = isGrey ? GREY : cell.color;
                this.drawCell(g, columnX(column) + offset, rowY(row) + offset, size, color, flash);
            }
        }
    }

    /**
     * The falling piece (its cells in the rows shown) and, under it, its
     * ghost: where it falls, outlined.
     */
    drawPiece(g) {
        const piece = PIECES[this.piece.index];
        const cells = this.cellsOf(this.piece);

        // the ghost
        const ghostY = landingRow(this.well, cells, this.piece.x, this.piece.y);
        const showsGhost = this.showGhost && ghostY !== this.piece.y;
        if (showsGhost) {
            this.drawGhost(g, cells, this.piece.x, ghostY, piece.color);
        }

        // the piece
        for (const [cellX, cellY] of cells) {
            const row = this.piece.y + cellY;
            if (row < HIDDEN) {
                continue;
            }

            this.drawCell(g, columnX(this.piece.x + cellX), rowY(row), CELL, piece.color, 0);
        }
    }

    /**
     * The ghost of 'cells' with their box at ('x', 'y'): each cell faintly
     * filled, outlined in 'color'.
     */
    drawGhost(g, cells, x, y, color) {
        const [red, green, blue] = color;

        for (const [cellX, cellY] of cells) {
            const row = y + cellY;
            if (row < HIDDEN) {
                continue;
            }

            const left = columnX(x + cellX) + 2;
            const top = rowY(row) + 2;
            const side = CELL - 4;
            g.color(red, green, blue, 0.5);
            g.rectangle(left, top, side, side, 4);
            g.color(0.03, 0.04, 0.09, 0.82);
            g.rectangle(left + 1.5, top + 1.5, side - 3, side - 3, 3);
        }
    }

    /**
     * The trails of the hard drops: a streak fading over each column.
     */
    drawTrails(g) {
        for (const trail of this.trails) {
            const fade = 1 - trail.age / TRAIL_SECONDS;
            const top = rowY(Math.max(trail.from, HIDDEN));
            const bottom = rowY(trail.to);
            if (bottom <= top) {
                continue;
            }

            const [red, green, blue] = trail.color;
            g.color(red, green, blue, 0.22 * fade);
            g.rectangle(columnX(trail.column) + 3, top, CELL - 6, bottom - top, 4);
        }
    }

    /**
     * The particles, small squares fading.
     */
    drawParticles(g) {
        for (const particle of this.particles) {
            const fade = 1 - particle.age / particle.life;
            const [red, green, blue] = particle.color;
            g.color(red, green, blue, fade);
            g.rectangle(particle.x - 2.5, particle.y - 2.5, 5, 5, 1.5);
        }
    }

    /**
     * The floating texts, rising and fading, centered on their x.
     */
    drawTexts(g) {
        if (this.bigFont === null) {
            return;
        }

        g.font(this.bigFont);

        for (const text of this.texts) {
            const progress = text.age / TEXT_SECONDS;
            const fade = Math.min(1, (1 - progress) * 2.5);
            const x = text.x - this.bigFont.width(text.text) / 2;
            const y = text.y - progress * 40;
            const [red, green, blue] = text.color;
            g.color(0, 0, 0, 0.5 * fade);
            g.print(text.text, x + 2, y + 2);
            g.color(red, green, blue, fade);
            g.print(text.text, x, y);
        }
    }

    /**
     * A title centered at the top of a panel at 'x', 'y'.
     */
    drawTitle(g, text, x, y) {
        if (this.font === null) {
            return;
        }

        g.font(this.font);
        g.color(0.6, 0.85, 1, 0.9);
        g.print(text, x + (PANEL_WIDTH - this.font.width(text)) / 2, y + 9);
    }

    /**
     * The piece 'index' shown in a slot of a panel (its box at 'x', 'y',
     * PANEL_WIDTH x SLOT_HEIGHT), centered, with cells of 'size'; 'dim':
     * darker (the reserve already used).
     */
    drawPreview(g, index, x, y, size, dim) {
        const piece = PIECES[index];
        const cells = piece.rotations[0];
        const color = dim ? shade(piece.color, -0.55) : piece.color;

        // the size of the shape, to center it
        const columns = cells.map(([cellX]) => cellX);
        const rows = cells.map(([, cellY]) => cellY);
        const left = Math.min(...columns);
        const top = Math.min(...rows);
        const width = (Math.max(...columns) - left + 1) * size;
        const height = (Math.max(...rows) - top + 1) * size;
        const originX = x + (PANEL_WIDTH - width) / 2;
        const originY = y + (SLOT_HEIGHT - height) / 2;

        for (const [cellX, cellY] of cells) {
            this.drawCell(g, originX + (cellX - left) * size, originY + (cellY - top) * size, size, color, 0);
        }
    }

    /**
     * The reserve: its panel, the piece kept (darker once used).
     */
    drawHold(g) {
        const height = PANEL_TITLE + SLOT_HEIGHT;
        this.drawFrame(g, HOLD_X, WELL_Y, PANEL_WIDTH, height);
        this.drawTitle(g, "RÉSERVE", HOLD_X, WELL_Y);
        if (this.held !== null) {
            this.drawPreview(g, this.held, HOLD_X, WELL_Y + PANEL_TITLE, PREVIEW_CELL, this.holdUsed);
        }
    }

    /**
     * The next pieces: their panel, the first larger.
     */
    drawNext(g) {
        const height = PANEL_TITLE + NEXT_SHOWN * SLOT_HEIGHT;
        this.drawFrame(g, NEXT_X, WELL_Y, PANEL_WIDTH, height);
        this.drawTitle(g, "SUIVANTES", NEXT_X, WELL_Y);

        for (let i = 0; i < NEXT_SHOWN; i++) {
            const size = i === 0 ? PREVIEW_CELL + 3 : PREVIEW_CELL - 2;
            const y = WELL_Y + PANEL_TITLE + i * SLOT_HEIGHT;
            this.drawPreview(g, this.queue[i], NEXT_X, y, size, false);
        }
    }

    /**
     * The keys, under the reserve.
     */
    drawHelp(g) {
        if (this.textFont === null) {
            return;
        }

        const lines = [
            "Gauche, droite : déplacer",
            "Bas : descendre",
            "Haut, X : tourner",
            "Z, W : tourner à gauche",
            "Espace : lâcher",
            "C : réserve",
            "Échap : pause",
        ];
        const lineHeight = this.textFont.lineHeight + 4;
        const right = HOLD_X + PANEL_WIDTH;
        let y = WELL_Y + WELL_HEIGHT - lines.length * lineHeight;
        g.font(this.textFont);
        g.color(0.7, 0.8, 0.95, 0.6);

        for (const line of lines) {
            g.print(line, right - this.textFont.width(line), y);
            y += lineHeight;
        }
    }
}
