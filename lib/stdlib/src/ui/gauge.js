/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A gauge (user, 2026-12-07): a value shown, never set by the mouse or the
// keyboard, as HTML's <meter>. Two kinds: "bar" (horizontal or vertical,
// filled from its start) and "dial" (an arc of 270 degrees, open at the
// bottom, filled clockwise, drawn by g.arc). Its fill takes the color of the
// zone the value is in, by HTML's rules on low, high and optimum: the style's
// accent in the optimum region, warning in a region next to it, danger in
// the far one. With the style's fill "gradient" (user, 2026-12-07: "un
// dégradé global"), the fill is instead a gradient spread over the WHOLE
// track, from the zones' colors at their places: the part filled shows the
// colors up to the value. An optional text (the program's) is written in its
// middle.
import { newLinearGradient, newConicGradient } from "qjsfx/graphics";
import { Component, setColor, drawText, textSize } from "stdlib/ui/component";

// The kinds and the orientations of a bar.
const KINDS = ["bar", "dial"];
const ORIENTATIONS = ["horizontal", "vertical"];

// Its size when none is given: the length of a bar, the side of a dial.
const BAR_LENGTH = 200;
const DIAL_SIZE = 120;

// The thickness of the bar or of the arc when the style gives none.
const DEFAULT_THICKNESS = 10;

// The dial's arc: from the bottom left, clockwise, three quarters of a turn.
// (Knob turns on the same arc.)
const DEGREES = Math.PI / 180;
export const DIAL_FROM = 135 * DEGREES;
export const DIAL_TURN = 270 * DEGREES;

// The part of a turn the dial's arc covers (the offsets of a conic gradient).
const DIAL_PART = DIAL_TURN / (2 * Math.PI);

/**
 * 'value' within from..to.
 */
function clamp(value, from, to) {
    return Math.min(to, Math.max(from, value));
}

export class Gauge extends Component {
    /**
     * Component's options, kind ("bar" or "dial"), orientation of a bar
     * ("horizontal" or "vertical"), value, min (0), max (1), low (min), high
     * (max), optimum (the middle), text (""): HTML's <meter> defaults, each
     * bound as it bounds them. A TypeError for another kind or orientation.
     */
    constructor(options = {}) {
        super(options);

        // its form
        this.kind = options.kind ?? "bar";
        this.orientation = options.orientation ?? "horizontal";
        if (!KINDS.includes(this.kind)) {
            throw new TypeError(`Gauge: kind "${this.kind}" is not ${KINDS.join(" or ")}`);
        }

        if (!ORIENTATIONS.includes(this.orientation)) {
            throw new TypeError(`Gauge: orientation "${this.orientation}" is not ${ORIENTATIONS.join(" or ")}`);
        }

        // its range and its zones, bound as HTML's <meter> binds them
        this.min = options.min ?? 0;
        this.max = Math.max(this.min, options.max ?? 1);
        this.low = clamp(options.low ?? this.min, this.min, this.max);
        this.high = clamp(options.high ?? this.max, this.low, this.max);
        this.optimum = clamp(options.optimum ?? (this.min + this.max) / 2, this.min, this.max);

        // what it shows
        this.gaugeValue = clamp(options.value ?? this.min, this.min, this.max);
        this.gaugeText = options.text ?? "";

        // its gradient fill, made for a place and stops, kept until they change
        this.fillGradient = null;     // { key, gradient }; null: none made
    }

    styleKinds() {
        return ["Component", "Gauge"];
    }

    get value() {
        return this.gaugeValue;
    }

    /**
     * A new value, within min..max.
     */
    set value(value) {
        this.gaugeValue = clamp(value, this.min, this.max);
    }

    get text() {
        return this.gaugeText;
    }

    /**
     * A new text (a bar may grow to hold it).
     */
    set text(value) {
        this.gaugeText = String(value);
        this.invalidate();
    }

    /**
     * The part of its range the value fills, 0..1.
     */
    fraction() {
        const range = this.max - this.min;
        return range > 0 ? (this.gaugeValue - this.min) / range : 0;
    }

    /**
     * The style's color for the zone the value is in (HTML's <meter>):
     * accent in the optimum region, warning in a region next to it, danger
     * in the far one.
     */
    zoneColor(style) {
        const value = this.gaugeValue;
        const isBelow = value < this.low;
        const isAbove = value > this.high;
        const isBetween = !isBelow && !isAbove;

        // the optimum below low: low is good, the middle so-so, high bad
        if (this.optimum < this.low) {
            if (isBelow) {
                return style.accent;
            }

            return isBetween ? style.warning : style.danger;
        }

        // the optimum above high: the mirror
        if (this.optimum > this.high) {
            if (isAbove) {
                return style.accent;
            }

            return isBetween ? style.warning : style.danger;
        }

        // the optimum between them: the middle is good, both ends so-so
        return isBetween ? style.accent : style.warning;
    }

    /**
     * The stops of its gradient fill ([offset, color] along it, 0 its start),
     * from its zones as HTML's regions: the good end in accent, the middle
     * region in warning, the far end in danger; the optimum between low and
     * high: accent from low to high, warning at both ends.
     */
    gradientStops(style) {
        const range = this.max - this.min;
        const at = value => (range > 0 ? (value - this.min) / range : 0);
        const low = at(this.low);
        const high = at(this.high);
        const middle = (low + high) / 2;

        if (this.optimum < this.low) {
            return [[0, style.accent], [middle, style.warning], [1, style.danger]];
        }

        if (this.optimum > this.high) {
            return [[0, style.danger], [middle, style.warning], [1, style.accent]];
        }

        return [[0, style.warning], [low, style.accent], [high, style.accent], [1, style.warning]];
    }

    /**
     * Its gradient fill over its whole track: linear along a bar (from the
     * left, or from the bottom of a vertical one), conic around a dial from
     * its start ('area': where it is drawn). Made again only when its place
     * or its stops change.
     */
    gradientFill(style, area) {
        const stops = this.gradientStops(style);
        const key = JSON.stringify([this.kind, this.orientation, area, stops]);
        if (this.fillGradient !== null && this.fillGradient.key === key) {
            return this.fillGradient.gradient;
        }

        // the gradient along it; a dial's stops on the part of the turn its
        // arc covers, back to the first color at the turn's end (the pixels
        // just before the start, at the arc's first end, read the turn's end)
        let gradient;
        let offsetScale = 1;
        if (this.kind === "dial") {
            gradient = newConicGradient(area.x + area.width / 2, area.y + area.height / 2, DIAL_FROM);
            offsetScale = DIAL_PART;
        } else if (this.orientation === "horizontal") {
            gradient = newLinearGradient(area.x, area.y, area.x + area.width, area.y);
        } else {
            gradient = newLinearGradient(area.x, area.y + area.height, area.x, area.y);
        }

        for (const [offset, color] of stops) {
            gradient.addColorStop(offset * offsetScale, color);
        }

        if (this.kind === "dial") {
            gradient.addColorStop(1, stops[0][1]);
        }

        this.fillGradient = { key, gradient };
        return gradient;
    }

    /**
     * What fills it: its gradient over 'area' with the style's fill
     * "gradient", else the color of the value's zone.
     */
    setFill(g, style, area) {
        if (style.fill === "gradient") {
            g.gradient(this.gradientFill(style, area));
        } else {
            setColor(g, this.zoneColor(style));
        }
    }

    /**
     * The thickness of its bar or arc: the style's, else the default.
     */
    thickness() {
        return this.resolvedStyle().thickness ?? DEFAULT_THICKNESS;
    }

    measure() {
        // a dial: a square
        const style = this.resolvedStyle();
        const paddingX = style.paddingX ?? 0;
        const paddingY = style.paddingY ?? 0;
        if (this.kind === "dial") {
            return { width: DIAL_SIZE + 2 * paddingX, height: DIAL_SIZE + 2 * paddingY };
        }

        // a bar: thick enough for its text
        const hasText = this.gaugeText !== "";
        const textHeight = hasText ? textSize(style, this.gaugeText).height : 0;
        const across = Math.max(this.thickness(), textHeight);
        const isHorizontal = this.orientation === "horizontal";
        const width = isHorizontal ? BAR_LENGTH : across;
        const height = isHorizontal ? across : BAR_LENGTH;
        return { width: width + 2 * paddingX, height: height + 2 * paddingY };
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const area = this.contentArea();
        if (this.kind === "dial") {
            this.drawDial(g, style, area);
        } else {
            this.drawBar(g, style, area);
        }

        // the text in its middle (a color again: a gradient paints no text)
        if (this.gaugeText !== "") {
            const size = textSize(style, this.gaugeText);
            const left = area.x + (area.width - size.width) / 2;
            drawText(g, style, this.gaugeText, left, area.y, area.height);
        }
    }

    /**
     * The bar in 'area': its track, then its fill from its start (the left,
     * or the bottom of a vertical one).
     */
    drawBar(g, style, area) {
        const radius = style.radius ?? 0;
        setColor(g, style.track);
        g.rectangle(area.x, area.y, area.width, area.height, radius);

        // nothing filled: no fill (a rounded fill of no length would show)
        const fraction = this.fraction();
        if (fraction <= 0) {
            return;
        }

        this.setFill(g, style, area);
        if (this.orientation === "horizontal") {
            g.rectangle(area.x, area.y, area.width * fraction, area.height, radius);
        } else {
            const filled = area.height * fraction;
            g.rectangle(area.x, area.y + area.height - filled, area.width, filled, radius);
        }
    }

    /**
     * The dial in 'area': its whole arc as the track, then its fill from
     * the bottom left, clockwise.
     */
    drawDial(g, style, area) {
        const thickness = this.thickness();
        const centerX = area.x + area.width / 2;
        const centerY = area.y + area.height / 2;
        const radius = Math.min(area.width, area.height) / 2 - thickness / 2;
        if (radius <= 0) {
            return;
        }

        setColor(g, style.track);
        g.arc(centerX, centerY, radius, DIAL_FROM, DIAL_FROM + DIAL_TURN, thickness);

        const fraction = this.fraction();
        if (fraction <= 0) {
            return;
        }

        this.setFill(g, style, area);
        g.arc(centerX, centerY, radius, DIAL_FROM, DIAL_FROM + DIAL_TURN * fraction, thickness);
    }
}
