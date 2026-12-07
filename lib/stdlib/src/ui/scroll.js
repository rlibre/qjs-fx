/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Scrolling by dragging, with inertia (user, 2026-12-07), shared by List and
// ScrollView: the drag follows the mouse once it moved more than
// DRAG_THRESHOLD; released while moving, the content goes on at the speed of
// the last MOMENTUM_WINDOW_MS, slowed down as e^(-t / MOMENTUM_DECAY_MS),
// until it is slow, reaches an end, or is pressed again.
//
// A Drag knows nothing of what scrolls: it says how far the content should
// be from where it was at the press (offset()), and, after the release,
// how much it moves at each frame (glide()).
//
// The scroll bars are INDICATORS only, as on iOS (user, 2026-12-07): never
// grabbed, shown while the content scrolls, kept INDICATOR_SHOWN_MS after
// the last move, then faded out in INDICATOR_FADE_MS; flashed the same way
// when a page is shown or a layer opens (Ui).

// Pixels a press must move before it drags.
export const DRAG_THRESHOLD = 4;

// The indicator: how long it stays after the last move, how long it fades (ms).
const INDICATOR_SHOWN_MS = 500;
const INDICATOR_FADE_MS = 300;

// Inertia: the time the speed is taken over at the release, the time it
// takes to lose 63 % of it, the speed it stops below (pixels per second).
const MOMENTUM_WINDOW_MS = 100;
const MOMENTUM_DECAY_MS = 325;
const MOMENTUM_STOP = 20;

export class Drag {
    constructor() {
        this.press = null;       // { x, y, dragging, stopped } while pressed
        this.samples = [];       // { time, x, y }: the last MOMENTUM_WINDOW_MS of the drag
        this.velocityX = 0;      // pixels per second of the content, while it glides
        this.velocityY = 0;
        this.movedAt = 0;        // when the glide last moved it (ms)
    }

    /**
     * True while the content goes on by itself.
     */
    get gliding() {
        return this.velocityX !== 0 || this.velocityY !== 0;
    }

    /**
     * True while the press drags (it moved more than DRAG_THRESHOLD).
     */
    get dragging() {
        return this.press?.dragging ?? false;
    }

    /**
     * True when the press stopped a glide (it then does nothing else).
     */
    get stoppedGlide() {
        return this.press?.stopped ?? false;
    }

    /**
     * A press at (x, y): a glide stops.
     */
    start(x, y) {
        const stopped = this.gliding;
        this.stop();
        this.press = { x, y, dragging: false, stopped };
        this.samples = [{ time: Date.now(), x, y }];
    }

    /**
     * True when the window point (x, y) is far enough from the press to drag
     * (false when not pressed).
     */
    beyondThreshold(x, y) {
        if (this.press === null) {
            return false;
        }

        const moved = Math.max(Math.abs(x - this.press.x), Math.abs(y - this.press.y));
        return moved > DRAG_THRESHOLD;
    }

    /**
     * The mouse at (x, y) while pressed; it drags once far enough.
     */
    move(x, y) {
        if (this.press === null) {
            return;
        }

        if (this.beyondThreshold(x, y)) {
            this.press.dragging = true;
        }

        // the positions of the last moments, for the speed at the release
        const now = Date.now();
        this.samples.push({ time: now, x, y });
        while (this.samples.length > 2 && now - this.samples[0].time > MOMENTUM_WINDOW_MS) {
            this.samples.shift();
        }
    }

    /**
     * How far the mouse moved since the press: { x, y } (0, 0 until it drags).
     */
    offset() {
        const last = this.samples[this.samples.length - 1];
        const dragging = this.dragging && last !== undefined;
        return dragging ? { x: last.x - this.press.x, y: last.y - this.press.y } : { x: 0, y: 0 };
    }

    /**
     * The release: released while dragging, it glides at the speed of the
     * last moments (the content moves AGAINST the mouse's way, as it scrolls).
     */
    end() {
        const first = this.samples[0];
        const last = this.samples[this.samples.length - 1];
        const elapsed = last !== undefined ? last.time - first.time : 0;
        const recent = last !== undefined && Date.now() - last.time < MOMENTUM_WINDOW_MS;
        if (this.dragging && elapsed > 0 && recent) {
            this.velocityX = -(last.x - first.x) * 1000 / elapsed;
            this.velocityY = -(last.y - first.y) * 1000 / elapsed;
            this.movedAt = Date.now();
        }

        this.press = null;
        this.samples = [];
    }

    /**
     * Stops the glide.
     */
    stop() {
        this.velocityX = 0;
        this.velocityY = 0;
    }

    /**
     * At each frame: how far the glide moves the scroll since the last frame,
     * { x, y }; slower each time. 'scrollBy(dx, dy)' applies it and returns
     * whether it moved (false at an end: the glide stops).
     */
    glide(scrollBy) {
        if (!this.gliding) {
            return;
        }

        // the time since the last move, the move, the speed lowered
        const now = Date.now();
        const seconds = (now - this.movedAt) / 1000;
        this.movedAt = now;
        const moved = scrollBy(this.velocityX * seconds, this.velocityY * seconds);
        const kept = Math.exp(-seconds * 1000 / MOMENTUM_DECAY_MS);
        this.velocityX *= kept;
        this.velocityY *= kept;

        // stopped: slow, or held by an end
        const slow = Math.hypot(this.velocityX, this.velocityY) < MOMENTUM_STOP;
        if (slow || (!moved && seconds > 0)) {
            this.stop();
        }
    }
}

// ### The indicator ############################################################

export class Indicator {
    constructor() {
        this.shownAt = -Infinity;   // when it was last shown (ms): never yet
    }

    /**
     * Shows it from now (the content moved, or a flash); it fades out later.
     */
    show() {
        this.shownAt = Date.now();
    }

    /**
     * Its opacity now: 1 while shown, then down to 0 as it fades.
     */
    opacity() {
        const fadingFor = Date.now() - this.shownAt - INDICATOR_SHOWN_MS;
        if (fadingFor <= 0) {
            return 1;
        }

        return Math.max(0, 1 - fadingFor / INDICATOR_FADE_MS);
    }

    /**
     * 'color' ([r, g, b, a?]) at its opacity now; null when it is not seen.
     */
    color(color) {
        const opacity = this.opacity();
        if (opacity <= 0) {
            return null;
        }

        return [color[0], color[1], color[2], (color[3] ?? 1) * opacity];
    }
}
