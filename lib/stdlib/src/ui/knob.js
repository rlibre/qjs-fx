/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The Knob of stdlib/ui: a value from min to max turned as a knob of an
// audio device. Its look: the arc of Gauge's dial (270 degrees, open at the
// bottom) as its track, the part up to the value in the accent, a round body
// in the middle with a mark that points at the value; the value's text under
// it when the program gives a format. The mouse turns it by a vertical drag
// (up: more; the whole range over DRAG_RANGE pixels, ten times slower with
// Shift), the wheel and the keys by steps; a double click gives back its
// default value.
import { isKeyDown } from "qjsfx/input";
import { Component, DoubleClick, setColor, drawText, textSize } from "stdlib/ui/component";
import { DIAL_FROM, DIAL_TURN } from "stdlib/ui/gauge";

// Its size when none is given: the side of the dial (pixels).
const DEFAULT_SIZE = 48;

// The share of the dial's side its arc's band takes, and the body's radius
// within the arc (shares of the dial's half side).
const THICKNESS_SHARE = 1 / 12;
const BODY_SHARE = 0.7;

// The mark on the body: from and to (shares of the body's radius), its
// width (a share of the dial's side, at least MARK_MIN_WIDTH pixels).
const MARK_FROM = 0.35;
const MARK_TO = 0.85;
const MARK_SHARE = 0.045;
const MARK_MIN_WIDTH = 1.5;

// The pixels of a vertical drag over the whole range; how much slower with
// Shift held.
const DRAG_RANGE = 200;
const FINE_FACTOR = 10;

// The steps of the keys Page Up / Page Down.
const PAGE_STEPS = 10;

// The room between the dial and its text, and around the focus ring.
const TEXT_GAP = 4;
const FOCUS_GAP = 3;

/**
 * True while Shift is held.
 */
function isShiftDown() {
    return isKeyDown("left shift", "right shift");
}

export class Knob extends Component {
    /**
     * Component's options, min (0), max (1), step (0: any value), value,
     * defaultValue (a double click gives it back; default: value), size (the
     * dial's side, pixels), format ((value) => text written under it; none:
     * no text), onChange.
     */
    constructor(options = {}) {
        super(options);
        this.min = options.min ?? 0;
        this.max = options.max ?? 1;
        this.step = options.step ?? 0;
        this.knobValue = this.fit(options.value ?? this.min);
        this.defaultValue = this.fit(options.defaultValue ?? this.knobValue);
        this.size = options.size ?? DEFAULT_SIZE;
        this.format = options.format ?? null;
        this.onChangeHandler = options.onChange ?? null;
        this.doubleClick = new DoubleClick();
        this.anchor = null;          // a drag: { y, value, fine } where it was last anchored
    }

    styleKinds() {
        return ["Component", "Knob"];
    }

    get focusable() {
        return true;
    }

    get interactive() {
        return true;
    }

    /**
     * It follows the drag: a ScrollView around it never takes its press over.
     */
    get keepsDrag() {
        return true;
    }

    get value() {
        return this.knobValue;
    }

    set value(value) {
        this.knobValue = this.fit(value);
        this.textChanged();
    }

    /**
     * 'value' within min..max, on a step.
     */
    fit(value) {
        const steps = this.step > 0 ? Math.round((value - this.min) / this.step) * this.step + this.min : value;
        return Math.min(this.max, Math.max(this.min, steps));
    }

    /**
     * A new value, said to onChange when it changed.
     */
    change(value) {
        const fitted = this.fit(value);
        if (fitted !== this.knobValue) {
            this.knobValue = fitted;
            this.textChanged();
            this.onChangeHandler?.(fitted, this);
        }
    }

    /**
     * Its text may be wider or narrower now: laid out again (only with a
     * format).
     */
    textChanged() {
        if (this.format !== null) {
            this.invalidate();
        }
    }

    /**
     * The text under the dial; "" without a format.
     */
    valueText() {
        return this.format !== null ? String(this.format(this.knobValue)) : "";
    }

    /**
     * The part of the range up to the value, 0 to 1.
     */
    fraction() {
        return this.max > this.min ? (this.knobValue - this.min) / (this.max - this.min) : 0;
    }

    /**
     * A step of the keys and the wheel: the step, or a hundredth of the
     * range without step.
     */
    keyStep() {
        return this.step > 0 ? this.step : (this.max - this.min) / 100;
    }

    measure() {
        // the dial, its text under it, the padding around
        const style = this.resolvedStyle();
        const text = this.valueText();
        const label = text === "" ? { width: 0, height: 0 } : textSize(style, text);
        const textHeight = text === "" ? 0 : TEXT_GAP + label.height;
        const width = Math.max(this.size, label.width) + 2 * (style.paddingX ?? 0);
        const height = this.size + textHeight + 2 * (style.paddingY ?? 0);
        return { width, height };
    }

    /**
     * Where the dial is: its center and the radius of its arc's band, the
     * band's thickness (the style's, else a share of its side).
     */
    dial() {
        const style = this.resolvedStyle();
        const area = this.contentArea();
        const thickness = style.thickness ?? Math.max(2, this.size * THICKNESS_SHARE);
        const centerX = area.x + area.width / 2;
        const centerY = area.y + this.size / 2;
        const radius = this.size / 2 - thickness / 2;
        return { centerX, centerY, radius, thickness };
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const { centerX, centerY, radius, thickness } = this.dial();
        const angle = DIAL_FROM + DIAL_TURN * this.fraction();

        // the focus: a ring around the dial
        const hasFocusRing = style.outlineColor !== undefined && style.outlineColor !== null;
        if (hasFocusRing) {
            setColor(g, style.outlineColor);
            const ringWidth = style.outlineWidth ?? 2;
            g.arc(centerX, centerY, radius + thickness / 2 + FOCUS_GAP + ringWidth / 2, 0, 2 * Math.PI, ringWidth);
        }

        // the track, then the part up to the value in the accent (round ends)
        setColor(g, style.track);
        drawRoundArc(g, centerX, centerY, radius, DIAL_FROM, DIAL_FROM + DIAL_TURN, thickness);
        setColor(g, style.accent);
        drawRoundArc(g, centerX, centerY, radius, DIAL_FROM, angle, thickness);

        // the body, its border, its mark pointing at the value
        const body = (radius - thickness / 2) * BODY_SHARE;
        setColor(g, style.borderColor ?? style.track);
        g.circle(centerX, centerY, body + 1);
        setColor(g, style.background ?? style.track);
        g.circle(centerX, centerY, body);
        setColor(g, style.mark);
        const markWidth = Math.max(MARK_MIN_WIDTH, this.size * MARK_SHARE);
        g.line(centerX + Math.cos(angle) * body * MARK_FROM, centerY + Math.sin(angle) * body * MARK_FROM,
               centerX + Math.cos(angle) * body * MARK_TO, centerY + Math.sin(angle) * body * MARK_TO, markWidth);

        // the value's text, centered under it
        const text = this.valueText();
        if (text !== "") {
            const size = textSize(style, text);
            drawText(g, style, text, centerX - size.width / 2, centerY + this.size / 2 + TEXT_GAP, size.height);
        }
    }

    /**
     * No background of its own: the body takes the style's background
     * (drawContent).
     */
    drawBackground(g) {
    }

    onPress(x, y) {
        // a double click: its default value
        if (this.doubleClick.press(x, y)) {
            this.anchor = null;
            this.change(this.defaultValue);
            return;
        }

        // else a drag starts from here
        this.anchor = { y, value: this.knobValue, fine: isShiftDown() };
    }

    onDrag(x, y) {
        if (this.anchor === null) {
            return;
        }

        // Shift pressed or let go: anchored again here, so the value goes on
        // from where it is instead of jumping
        const fine = isShiftDown();
        if (fine !== this.anchor.fine) {
            this.anchor = { y, value: this.knobValue, fine };
        }

        // up: more; the whole range over DRAG_RANGE pixels (slower: fine)
        const pixels = fine ? DRAG_RANGE * FINE_FACTOR : DRAG_RANGE;
        const moved = (this.anchor.y - y) / pixels * (this.max - this.min);
        this.change(this.anchor.value + moved);
    }

    onRelease() {
        this.anchor = null;
    }

    onWheel(dx, dy) {
        // a step a notch, up: more
        if (dy === 0) {
            return false;
        }

        this.change(this.knobValue + Math.sign(dy) * this.keyStep());
        return true;
    }

    onKey(key) {
        const step = this.keyStep();
        const moves = {
            "up": this.knobValue + step,
            "right": this.knobValue + step,
            "down": this.knobValue - step,
            "left": this.knobValue - step,
            "pageup": this.knobValue + PAGE_STEPS * step,
            "pagedown": this.knobValue - PAGE_STEPS * step,
            "home": this.min,
            "end": this.max,
        };

        const isMove = key in moves;
        if (isMove) {
            this.change(moves[key]);
        }

        return isMove;
    }
}

/**
 * An arc of g.arc with round ends: a disc of its band's width at each end.
 */
function drawRoundArc(g, x, y, radius, from, to, width) {
    if (to <= from) {
        return;
    }

    g.arc(x, y, radius, from, to, width);
    g.circle(x + Math.cos(from) * radius, y + Math.sin(from) * radius, width / 2);
    g.circle(x + Math.cos(to) * radius, y + Math.sin(to) * radius, width / 2);
}
