/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The base of every component of stdlib/ui: a node of the tree (its parent,
// its children), what it wants of the layout (a fixed size, its content's,
// a share of what is left: `grow`), where the layout put it (`bounds`, in
// window pixels), its states (hover, active, focus, disabled...) and
// its style, resolved again only when a state or an option changes
// (theme.js). A kind of component overrides:
//   measure()            the size its content wants (padding included)
//   arrange()            places its children in its bounds (boxes)
//   drawContent(g)       draws what it shows over its background
//   the input methods    onPress / onDrag / onRelease / onClick / onHover /
//                        onKey / onInput / onWheel, and `focusable`,
//                        `interactive`
// The Ui (ui.js) owns the tree shown: it lays it out, draws it, and gives it
// the input.
import { newLinearGradient } from "qjsfx/graphics";
import { resolveStyle } from "stdlib/ui/theme";

// The gradients of the graphics module made for the gradients of styles: by
// description (a style's object, shared by the components of a theme), then
// by the rectangle they span. At most GRADIENTS_KEPT rectangles a
// description (the oldest dropped): a ramp is not made again at each frame.
const madeGradients = new WeakMap();
const GRADIENTS_KEPT = 32;

// Two presses closer than this (ms and pixels) make a double click.
const DOUBLE_CLICK_MS = 400;
const DOUBLE_CLICK_DISTANCE = 4;

/**
 * Tells a double click among the presses on a component (TextField, Knob):
 * press(x, y) at each press, true for the second press of a double click
 * (a third press starts again).
 */
export class DoubleClick {
    constructor() {
        this.last = { time: 0, x: 0, y: 0 };   // the press before; time 0: none
    }

    /**
     * A press at (x, y): true when it ends a double click.
     */
    press(x, y) {
        const now = Date.now();
        const last = this.last;
        const isClose = Math.abs(x - last.x) <= DOUBLE_CLICK_DISTANCE && Math.abs(y - last.y) <= DOUBLE_CLICK_DISTANCE;
        const isDouble = now - last.time < DOUBLE_CLICK_MS && isClose;
        this.last = { time: isDouble ? 0 : now, x, y };
        return isDouble;
    }
}

export class Component {
    /**
     * A component from its options: id, x, y (a fixed place in the parent,
     * out of its flow), width, height (fixed sizes, else its content's), grow
     * (a share of the space left in a box), alignSelf (its own alignment
     * across a box, as CSS), visible, enabled, style (laid over the theme),
     * tooltip (a text shown when the mouse rests on it), children.
     */
    constructor(options = {}) {
        // the tree
        this.id = options.id ?? null;
        this.parent = null;
        this.children = [];
        this.ui = null;

        // what it wants of the layout, and where it was put
        this.x = options.x ?? null;
        this.y = options.y ?? null;
        this.fixedWidth = options.width ?? null;
        this.fixedHeight = options.height ?? null;
        this.grow = options.grow ?? 0;
        this.selfAlign = options.alignSelf ?? null;
        this.bounds = { x: 0, y: 0, width: 0, height: 0 };

        // its states and its style
        this.ownStyle = options.style ?? null;
        this.states = { hover: false, active: false, checked: false, focus: false, disabled: options.enabled === false };
        this.isVisible = options.visible ?? true;
        this.style = null;
        this.tooltip = options.tooltip ?? null;

        for (const child of options.children ?? []) {
            this.add(child);
        }
    }

    /**
     * The kinds of the theme it takes its style from, the most general first.
     */
    styleKinds() {
        return ["Component"];
    }

    /**
     * Whether it takes the keyboard (Tab stops on it).
     */
    get focusable() {
        return false;
    }

    /**
     * Whether it takes the mouse (else the mouse goes to what is under it).
     */
    get interactive() {
        return false;
    }

    /**
     * Whether it keeps a press that moves: false, a ScrollView around it
     * takes the press over once the mouse moved more than DRAG_THRESHOLD
     * (scroll.js; it then gets neither onClick nor onRelease); true for the
     * components that use the drag (a slider, a text field...).
     */
    get keepsDrag() {
        return false;
    }

    /**
     * Whether it is editable, as the web's contentEditable: the text typed
     * while it has the focus goes to it (onInput; the text input runs
     * meanwhile): a text field (user, 2026-12-07: a name of the web).
     */
    get editable() {
        return false;
    }

    // ### The tree ##############################################################

    /**
     * Adds 'child' at the end (or at 'index'); returns it.
     */
    add(child, index = this.children.length) {
        if (child.parent !== null) {
            child.parent.remove(child);
        }

        child.parent = this;
        this.children.splice(index, 0, child);
        child.attach(this.ui);
        this.invalidate();
        return child;
    }

    /**
     * Removes 'child' (nothing when it is not one).
     */
    remove(child) {
        const index = this.children.indexOf(child);
        if (index < 0) {
            return;
        }

        this.children.splice(index, 1);
        child.parent = null;
        child.attach(null);
        this.invalidate();
    }

    /**
     * Removes every child.
     */
    clear() {
        for (const child of [...this.children]) {
            this.remove(child);
        }
    }

    /**
     * The component of this id among itself and its descendants; null.
     */
    find(id) {
        if (this.id === id) {
            return this;
        }

        for (const child of this.children) {
            const found = child.find(id);
            if (found !== null) {
                return found;
            }
        }

        return null;
    }

    /**
     * It and its descendants now belong to 'ui' (null: to none); their
     * styles are resolved again.
     */
    attach(ui) {
        if (this.ui !== null && ui === null) {
            this.ui.forget(this);
        }

        this.ui = ui;
        this.style = null;

        for (const child of this.children) {
            child.attach(ui);
        }
    }

    // ### Options changed #######################################################

    /**
     * Its size or its content changed: the Ui lays the tree out again before
     * the next frame.
     */
    invalidate() {
        if (this.ui !== null) {
            this.ui.layoutNeeded = true;
        }
    }

    /**
     * A state changed (or the style option): its style and its children's are
     * resolved again at the next frame.
     */
    restyle() {
        this.style = null;

        for (const child of this.children) {
            child.restyle();
        }
    }

    /**
     * Sets a state; true when it changed.
     */
    setState(name, value) {
        if (this.states[name] === value) {
            return false;
        }

        this.states[name] = value;
        this.restyle();
        return true;
    }

    get visible() {
        return this.isVisible;
    }

    set visible(value) {
        this.isVisible = value;
        this.invalidate();
    }

    get enabled() {
        return !this.states.disabled;
    }

    set enabled(value) {
        this.setState("disabled", !value);
        this.invalidate();
    }

    /**
     * Whether it is enabled, its parents too.
     */
    get usable() {
        return this.enabled && (this.parent === null || this.parent.usable);
    }

    /**
     * Its style, resolved when needed (its parent's first: inherited).
     */
    resolvedStyle() {
        if (this.style === null) {
            const theme = this.ui !== null ? this.ui.theme : {};
            const parentStyle = this.parent !== null ? this.parent.resolvedStyle() : this.ui?.rootStyle ?? null;
            this.style = resolveStyle(theme, this.styleKinds(), this.ownStyle, this.states, parentStyle);
        }

        return this.style;
    }

    // ### Layout ################################################################

    /**
     * The size its content wants, padding included (a component with
     * nothing to show: 0 x 0).
     */
    measure() {
        return { width: 0, height: 0 };
    }

    /**
     * The size it wants: its fixed sizes, else its content's.
     */
    wantedSize() {
        const content = this.fixedWidth === null || this.fixedHeight === null ? this.measure() : null;
        return {
            width: this.fixedWidth ?? content.width,
            height: this.fixedHeight ?? content.height,
        };
    }

    /**
     * Places it at (x, y), width x height (window pixels), then its children.
     */
    place(x, y, width, height) {
        this.bounds.x = x;
        this.bounds.y = y;
        this.bounds.width = width;
        this.bounds.height = height;
        this.arrange();
    }

    /**
     * Places its children in its bounds: by default those with a fixed place
     * (x, y) there, at their wanted size; others at its whole content area.
     */
    arrange() {
        const area = this.contentArea();

        for (const child of this.children) {
            if (!child.visible) {
                continue;
            }

            const size = child.wantedSize();
            const fixedPlace = child.x !== null || child.y !== null;
            if (fixedPlace) {
                child.place(area.x + (child.x ?? 0), area.y + (child.y ?? 0), size.width, size.height);
            } else {
                child.place(area.x, area.y, area.width, area.height);
            }
        }
    }

    /**
     * Its bounds less its padding.
     */
    contentArea() {
        const style = this.resolvedStyle();
        const paddingX = style.paddingX ?? 0;
        const paddingY = style.paddingY ?? 0;
        return {
            x: this.bounds.x + paddingX,
            y: this.bounds.y + paddingY,
            width: Math.max(0, this.bounds.width - 2 * paddingX),
            height: Math.max(0, this.bounds.height - 2 * paddingY),
        };
    }

    /**
     * True when the window point (x, y) is in its bounds.
     */
    contains(x, y) {
        const { bounds } = this;
        return x >= bounds.x && y >= bounds.y && x < bounds.x + bounds.width && y < bounds.y + bounds.height;
    }

    /**
     * Its bounds less its border: what overflow "hidden" cuts to (CSS's
     * padding box).
     */
    paddingBox() {
        const border = this.resolvedStyle().borderWidth ?? 0;
        const { x, y, width, height } = this.bounds;
        return { x: x + border, y: y + border, width: Math.max(0, width - 2 * border),
                 height: Math.max(0, height - 2 * border) };
    }

    /**
     * True when its style cuts what it draws to its padding box (overflow
     * "hidden", as CSS's; not inherited).
     */
    get clipsOverflow() {
        return this.resolvedStyle().overflow === "hidden";
    }

    /**
     * The window rectangle its children are drawn (and found by the mouse)
     * in, or null: anywhere. Its padding box with overflow "hidden"; a view
     * that scrolls gives its own.
     */
    childClip() {
        return this.clipsOverflow ? this.paddingBox() : null;
    }

    // ### Drawing ###############################################################

    /**
     * Draws it and its children: its background and border, its content,
     * then the children (in their clip).
     */
    draw(g) {
        if (!this.visible) {
            return;
        }

        this.drawBackground(g);

        // its content, cut to its padding box with overflow "hidden" (its
        // children are, by childClip())
        const clipsContent = this.clipsOverflow;
        if (clipsContent) {
            this.ui.pushClip(g, this.paddingBox());
        }

        this.drawContent(g);
        if (clipsContent) {
            this.ui.popClip(g);
        }

        const clip = this.childClip();
        if (clip !== null) {
            this.ui.pushClip(g, clip);
        }

        for (const child of this.children) {
            child.draw(g);
        }

        if (clip !== null) {
            this.ui.popClip(g);
        }
    }

    /**
     * Its outline, its border and its background: rounded rectangles, each
     * drawn inside the previous one (the outline just outside its bounds).
     */
    drawBackground(g) {
        const style = this.resolvedStyle();
        const { x, y, width, height } = this.bounds;
        const radius = style.radius ?? 0;
        const border = style.borderColor !== null && style.borderColor !== undefined ? style.borderWidth ?? 0 : 0;

        drawOutline(g, style, x, y, width, height, radius);

        // the border, then the background inside it (each a color or a
        // gradient spread over its rectangle)
        if (border > 0) {
            setColor(g, style.borderColor, this.bounds);
            g.rectangle(x, y, width, height, radius);
        }

        if (style.background !== null && style.background !== undefined) {
            const inside = { x: x + border, y: y + border, width: width - 2 * border, height: height - 2 * border };
            setColor(g, style.background, inside);
            g.rectangle(inside.x, inside.y, inside.width, inside.height, Math.max(0, radius - border));
        }
    }

    /**
     * What it shows over its background (nothing by default).
     */
    drawContent(g) {
    }

    // ### Input (overridden by the components that take it) #####################

    onPress(x, y) {
    }

    onHover(x, y) {
    }

    onDrag(x, y) {
    }

    onRelease(x, y) {
    }

    onClick(x, y) {
    }

    onKey(key) {
        return false;
    }

    onInput(text) {
        return false;
    }

    onWheel(dx, dy) {
        return false;
    }

    onFocus() {
    }

    onBlur() {
    }
}

/**
 * True when the color of a style 'color' is a gradient: { gradient, stops }.
 */
export function isGradient(color) {
    return color !== null && typeof color === "object" && !Array.isArray(color);
}

/**
 * g.color() from a color of a style ([r, g, b] or [r, g, b, a]), or
 * g.gradient() from a gradient of a style ({ gradient: "horizontal" (left
 * to right, the default) or "vertical" (top to bottom), stops: [[offset,
 * color], ...] }) spread over 'rect' (window pixels). A gradient without
 * 'rect' (a text, a mark too small for it): the color of its first stop.
 */
export function setColor(g, color, rect) {
    if (!isGradient(color)) {
        g.color(color[0], color[1], color[2], color[3] ?? 1);
        return;
    }

    if (rect === undefined) {
        const first = color.stops[0]?.[1] ?? [0, 0, 0, 0];
        g.color(first[0], first[1], first[2], first[3] ?? 1);
        return;
    }

    g.gradient(gradientOf(color, rect));
}

/**
 * The gradient of the graphics module for the gradient of a style
 * 'description' over 'rect': made once, then kept (madeGradients).
 */
function gradientOf(description, rect) {
    // its gradients, by rectangle
    let byRect = madeGradients.get(description);
    if (byRect === undefined) {
        byRect = new Map();
        madeGradients.set(description, byRect);
    }

    const key = `${rect.x},${rect.y},${rect.width},${rect.height}`;
    const made = byRect.get(key);
    if (made !== undefined) {
        return made;
    }

    // a new one along its direction, its stops; the oldest dropped when too many
    const isVertical = description.gradient === "vertical";
    const endX = isVertical ? rect.x : rect.x + rect.width;
    const endY = isVertical ? rect.y + rect.height : rect.y;
    const gradient = newLinearGradient(rect.x, rect.y, endX, endY);
    for (const [offset, stopColor] of description.stops) {
        gradient.addColorStop(offset, stopColor);
    }

    if (byRect.size >= GRADIENTS_KEPT) {
        byRect.delete(byRect.keys().next().value);
    }

    byRect.set(key, gradient);
    return gradient;
}

/**
 * The outline of 'style' (outlineColor, outlineWidth) around the rectangle
 * (x, y, width, height) of corner 'radius': a rounded rectangle larger by
 * its width all round, to draw UNDER the shape it surrounds (which covers
 * its middle). Nothing without an outline.
 */
export function drawOutline(g, style, x, y, width, height, radius) {
    const size = style.outlineWidth ?? 0;
    const hasOutline = style.outlineColor !== null && style.outlineColor !== undefined && size > 0;
    if (!hasOutline) {
        return;
    }

    setColor(g, style.outlineColor);
    g.rectangle(x - size, y - size, width + 2 * size, height + 2 * size, radius + size);
}

/**
 * Draws 'text' with the font and color of 'style', its line centered in the
 * height 'height' from 'top', from 'left'. Nothing without a font.
 */
export function drawText(g, style, text, left, top, height) {
    const font = style.font;
    if (font === undefined || font === null) {
        return;
    }

    g.font(font);
    setColor(g, style.textColor ?? [1, 1, 1, 1]);
    g.print(text, Math.round(left), Math.round(top + (height - font.lineHeight) / 2));
}

/**
 * The width and height of a line of 'text' in the font of 'style' (0 x 0
 * without a font).
 */
export function textSize(style, text) {
    const font = style.font;
    if (font === undefined || font === null) {
        return { width: 0, height: 0 };
    }

    return { width: font.width(text), height: font.lineHeight };
}
