/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The simple components of stdlib/ui: Label, Button, Checkbox, Switch,
// Slider, ImageView. Their marks (the tick of a box, the knob of a slider)
// are drawn with g's shapes: no icon font.
import { Component, setColor, drawText, drawOutline, textSize } from "stdlib/ui/component";

// Sizes of the marks, in pixels.
const BOX_SIZE = 18;
const SWITCH_WIDTH = 40;
const SWITCH_HEIGHT = 22;
const SLIDER_WIDTH = 160;
const SLIDER_HEIGHT = 24;
const TRACK_HEIGHT = 6;
const KNOB_RADIUS = 9;

/**
 * A line of text.
 */
export class Label extends Component {
    /**
     * Component's options and text.
     */
    constructor(options = {}) {
        super(options);
        this.labelText = options.text ?? "";
    }

    styleKinds() {
        return ["Component", "Label"];
    }

    get text() {
        return this.labelText;
    }

    set text(value) {
        this.labelText = String(value);
        this.invalidate();
    }

    measure() {
        const style = this.resolvedStyle();
        const size = textSize(style, this.labelText);
        return { width: size.width + 2 * (style.paddingX ?? 0), height: size.height + 2 * (style.paddingY ?? 0) };
    }

    drawContent(g) {
        const area = this.contentArea();
        drawText(g, this.resolvedStyle(), this.labelText, area.x, area.y, area.height);
    }
}

/**
 * A button: its text centered; onClick() when clicked, or Enter / Space
 * while it has the focus.
 */
export class Button extends Component {
    /**
     * Component's options, text and onClick.
     */
    constructor(options = {}) {
        super(options);
        this.buttonText = options.text ?? "";
        this.onClickHandler = options.onClick ?? null;
    }

    styleKinds() {
        return ["Component", "Button"];
    }

    get focusable() {
        return true;
    }

    get interactive() {
        return true;
    }

    get text() {
        return this.buttonText;
    }

    set text(value) {
        this.buttonText = String(value);
        this.invalidate();
    }

    measure() {
        const style = this.resolvedStyle();
        const size = textSize(style, this.buttonText);
        return { width: size.width + 2 * (style.paddingX ?? 0), height: size.height + 2 * (style.paddingY ?? 0) };
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const size = textSize(style, this.buttonText);
        const { x, y, width, height } = this.bounds;
        drawText(g, style, this.buttonText, x + (width - size.width) / 2, y, height);
    }

    onClick() {
        this.onClickHandler?.(this);
    }

    onKey(key) {
        const activates = key === "return" || key === "space" || key === "keypad enter";
        if (activates) {
            this.onClick();
        }

        return activates;
    }
}

/**
 * A base of the components that are on or off (Checkbox, Switch): `checked`,
 * onChange(checked) when clicked or toggled by Enter / Space.
 */
class Toggle extends Component {
    constructor(options = {}) {
        super(options);
        this.toggleText = options.text ?? "";
        this.onChangeHandler = options.onChange ?? null;
        this.states.checked = options.checked ?? false;
    }

    get focusable() {
        return true;
    }

    get interactive() {
        return true;
    }

    get checked() {
        return this.states.checked;
    }

    set checked(value) {
        this.setState("checked", Boolean(value));
    }

    get text() {
        return this.toggleText;
    }

    set text(value) {
        this.toggleText = String(value);
        this.invalidate();
    }

    /**
     * The width x height of its mark (the box, the switch).
     */
    markSize() {
        return { width: 0, height: 0 };
    }

    measure() {
        const style = this.resolvedStyle();
        const mark = this.markSize();
        const label = textSize(style, this.toggleText);
        const gap = this.toggleText === "" ? 0 : style.gap ?? 8;
        return { width: mark.width + gap + label.width, height: Math.max(mark.height, label.height) };
    }

    /**
     * Toggled, said to onChange.
     */
    toggle() {
        this.checked = !this.checked;
        this.onChangeHandler?.(this.checked, this);
    }

    onClick() {
        this.toggle();
    }

    onKey(key) {
        const toggles = key === "return" || key === "space" || key === "keypad enter";
        if (toggles) {
            this.toggle();
        }

        return toggles;
    }

    /**
     * Its text after the mark.
     */
    drawLabel(g) {
        const style = this.resolvedStyle();
        const mark = this.markSize();
        const gap = style.gap ?? 8;
        drawText(g, style, this.toggleText, this.bounds.x + mark.width + gap, this.bounds.y, this.bounds.height);
    }

    /**
     * No background of its own: the style's border and background are those
     * of its mark (drawContent).
     */
    drawBackground(g) {
    }
}

/**
 * A box to check, with its text: `checked`, onChange(checked).
 */
export class Checkbox extends Toggle {
    styleKinds() {
        return ["Component", "Checkbox"];
    }

    markSize() {
        return { width: BOX_SIZE, height: BOX_SIZE };
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const x = this.bounds.x;
        const y = this.bounds.y + (this.bounds.height - BOX_SIZE) / 2;
        const radius = style.radius ?? 0;
        const border = style.borderWidth ?? 0;

        // the box: its outline, its border, then its inside (the accent when
        // checked)
        drawOutline(g, style, x, y, BOX_SIZE, BOX_SIZE, radius);
        setColor(g, style.borderColor ?? [1, 1, 1, 1]);
        g.rectangle(x, y, BOX_SIZE, BOX_SIZE, radius);
        setColor(g, this.checked ? style.accent : style.background ?? [0, 0, 0, 1]);
        g.rectangle(x + border, y + border, BOX_SIZE - 2 * border, BOX_SIZE - 2 * border, Math.max(0, radius - border));

        // the tick: two lines
        if (this.checked) {
            g.color(1, 1, 1, 1);
            g.line(x + 4, y + 9.5, x + 7.5, y + 13, 2.2);
            g.line(x + 7, y + 13, x + 14, y + 5, 2.2);
        }

        this.drawLabel(g);
    }
}

/**
 * A switch, on or off, with its text: `checked`, onChange(checked).
 */
export class Switch extends Toggle {
    styleKinds() {
        return ["Component", "Switch"];
    }

    markSize() {
        return { width: SWITCH_WIDTH, height: SWITCH_HEIGHT };
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const x = this.bounds.x;
        const y = this.bounds.y + (this.bounds.height - SWITCH_HEIGHT) / 2;
        const half = SWITCH_HEIGHT / 2;

        // the outline around the rail
        drawOutline(g, style, x, y, SWITCH_WIDTH, SWITCH_HEIGHT, half);

        // the rail (the accent when on), the knob at its end
        setColor(g, this.checked ? style.accent : style.track);
        g.rectangle(x, y, SWITCH_WIDTH, SWITCH_HEIGHT, half);
        setColor(g, style.thumb);
        const knobX = this.checked ? x + SWITCH_WIDTH - half : x + half;
        g.circle(knobX, y + half, half - 3);

        this.drawLabel(g);
    }
}

/**
 * A slider from `min` to `max` (with `step`, 0: any value): dragged with the
 * mouse, moved by the arrows while it has the focus; onChange(value).
 */
export class Slider extends Component {
    /**
     * Component's options, min (0), max (1), step (0), value, onChange.
     */
    constructor(options = {}) {
        super(options);
        this.min = options.min ?? 0;
        this.max = options.max ?? 1;
        this.step = options.step ?? 0;
        this.sliderValue = this.fit(options.value ?? this.min);
        this.onChangeHandler = options.onChange ?? null;
    }

    styleKinds() {
        return ["Component", "Slider"];
    }

    get focusable() {
        return true;
    }

    get interactive() {
        return true;
    }

    /**
     * Its knob follows the drag: a ScrollView around it never takes its press over.
     */
    get keepsDrag() {
        return true;
    }

    get value() {
        return this.sliderValue;
    }

    set value(value) {
        this.sliderValue = this.fit(value);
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
        if (fitted !== this.sliderValue) {
            this.sliderValue = fitted;
            this.onChangeHandler?.(fitted, this);
        }
    }

    measure() {
        return { width: SLIDER_WIDTH, height: SLIDER_HEIGHT };
    }

    /**
     * The rail's ends, in window pixels (the knob's center goes from one to
     * the other).
     */
    railEnds() {
        return { from: this.bounds.x + KNOB_RADIUS, to: this.bounds.x + this.bounds.width - KNOB_RADIUS };
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const { from, to } = this.railEnds();
        const middle = this.bounds.y + this.bounds.height / 2;
        const part = this.max > this.min ? (this.sliderValue - this.min) / (this.max - this.min) : 0;
        const knobX = from + (to - from) * part;

        // the rail, its part up to the knob in the accent
        setColor(g, style.track);
        g.rectangle(from, middle - TRACK_HEIGHT / 2, to - from, TRACK_HEIGHT, TRACK_HEIGHT / 2);
        setColor(g, style.accent);
        g.rectangle(from, middle - TRACK_HEIGHT / 2, knobX - from, TRACK_HEIGHT, TRACK_HEIGHT / 2);

        // the knob, its outline around it (a square of its size, round), its
        // ring (the style's borderColor: a white knob on a light theme)
        drawOutline(g, style, knobX - KNOB_RADIUS, middle - KNOB_RADIUS, 2 * KNOB_RADIUS, 2 * KNOB_RADIUS,
                    KNOB_RADIUS);

        const hasRing = style.borderColor !== undefined && style.borderColor !== null;
        if (hasRing) {
            setColor(g, style.borderColor);
            g.circle(knobX, middle, KNOB_RADIUS + 1);
        }

        setColor(g, style.thumb);
        g.circle(knobX, middle, KNOB_RADIUS);
    }

    /**
     * The value under the window x.
     */
    valueAt(x) {
        const { from, to } = this.railEnds();
        const part = to > from ? (x - from) / (to - from) : 0;
        return this.min + Math.min(1, Math.max(0, part)) * (this.max - this.min);
    }

    onPress(x) {
        this.change(this.valueAt(x));
    }

    onDrag(x) {
        this.change(this.valueAt(x));
    }

    onKey(key) {
        // a step, or a hundredth of the range without step
        const delta = this.step > 0 ? this.step : (this.max - this.min) / 100;
        if (key === "left" || key === "down") {
            this.change(this.sliderValue - delta);
            return true;
        }

        if (key === "right" || key === "up") {
            this.change(this.sliderValue + delta);
            return true;
        }

        if (key === "home") {
            this.change(this.min);
            return true;
        }

        if (key === "end") {
            this.change(this.max);
            return true;
        }

        return false;
    }

    /**
     * No background of its own: its rail and knob are its look.
     */
    drawBackground(g) {
    }
}

/**
 * An image of qjsfx/graphics, at its size (or the component's, scaled to fit
 * without distortion), centered in its bounds.
 */
export class ImageView extends Component {
    /**
     * Component's options and image.
     */
    constructor(options = {}) {
        super(options);
        this.viewImage = options.image ?? null;
    }

    styleKinds() {
        return ["Component", "ImageView"];
    }

    get image() {
        return this.viewImage;
    }

    set image(value) {
        this.viewImage = value;
        this.invalidate();
    }

    measure() {
        const image = this.viewImage;
        return image === null ? { width: 0, height: 0 } : { width: image.width, height: image.height };
    }

    drawContent(g) {
        const image = this.viewImage;
        if (image === null || image.width === 0 || image.height === 0) {
            return;
        }

        // scaled to fit, centered
        const area = this.contentArea();
        const factor = Math.min(area.width / image.width, area.height / image.height);
        g.color(1, 1, 1, 1);
        g.draw(image, area.x + area.width / 2, area.y + area.height / 2, 0, factor);
    }
}
