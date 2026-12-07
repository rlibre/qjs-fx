/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A list of lines of text, one selected, that scrolls: with the wheel, by
// dragging it (with inertia: scroll.js), with the arrows / Page Up / Page
// Down / Home / End while it has the focus. A press selects the line under
// it AT ONCE, as lists do with a mouse (user, 2026-12-07: selecting at the
// release felt late); a press that stops a glide selects nothing. Enter
// calls onActivate(index, item). Its lines are drawn by the list itself
// (not components), cut to its inside by g.clip(), each styled by the theme
// as a component by state (its entries of rowKinds(): "hover" for the one
// under the mouse, "selected", "disabled"). Its scroll bar is an indicator,
// never grabbed (scroll.js).
import { Component, setColor, drawText } from "stdlib/ui/component";
import { Drag, Indicator } from "stdlib/ui/scroll";
import { resolveStyle } from "stdlib/ui/theme";

// Pixels a notch of the wheel scrolls.
const WHEEL_STEP = 40;

// The scroll indicator: its width, its margin from the edge, its least length.
const BAR_WIDTH = 4;
const BAR_MARGIN = 3;
const BAR_MIN_LENGTH = 16;

// Its size when none is given: wide enough, a few lines.
const DEFAULT_WIDTH = 200;
const DEFAULT_LINES = 6;

export class List extends Component {
    /**
     * Component's options, items (strings), selected (an index, -1: none),
     * onSelect(index, item), onActivate(index, item) (Enter).
     */
    constructor(options = {}) {
        super(options);
        this.listItems = (options.items ?? []).map(String);
        this.selectedIndex = options.selected ?? -1;
        this.onSelectHandler = options.onSelect ?? null;
        this.onActivateHandler = options.onActivate ?? null;
        this.scroll = 0;
        this.drag = new Drag();
        this.pressScroll = 0;    // the scroll at the press
        this.indicator = new Indicator();
    }

    styleKinds() {
        return ["Component", "List"];
    }

    /**
     * The theme's entries of its lines, the most general first.
     */
    rowKinds() {
        return ["ListRow"];
    }

    get focusable() {
        return true;
    }

    get interactive() {
        return true;
    }

    /**
     * It scrolls itself when dragged: a ScrollView around it never takes its
     * press over.
     */
    get keepsDrag() {
        return true;
    }

    get items() {
        return this.listItems;
    }

    set items(value) {
        this.listItems = value.map(String);
        this.selectedIndex = Math.min(this.selectedIndex, this.listItems.length - 1);
        this.scrollTo(this.scroll);
    }

    get selected() {
        return this.selectedIndex;
    }

    set selected(index) {
        this.selectedIndex = Math.min(this.listItems.length - 1, Math.max(-1, index));
        this.reveal(this.selectedIndex);
    }

    /**
     * The height of a line: the font's, plus the padding above and below.
     */
    lineHeight() {
        const style = this.resolvedStyle();
        const font = style.font;
        return (font !== undefined && font !== null ? font.lineHeight : 16) + 2 * (style.paddingY ?? 0);
    }

    measure() {
        const border = this.resolvedStyle().borderWidth ?? 0;
        return { width: DEFAULT_WIDTH, height: DEFAULT_LINES * this.lineHeight() + 2 * border };
    }

    /**
     * Its inside (its bounds less its border): where the lines are.
     */
    inside() {
        const border = this.resolvedStyle().borderWidth ?? 0;
        const { x, y, width, height } = this.bounds;
        return { x: x + border, y: y + border, width: width - 2 * border, height: height - 2 * border };
    }

    /**
     * The largest scroll: the lines' height less what is seen.
     */
    maxScroll() {
        return Math.max(0, this.listItems.length * this.lineHeight() - this.inside().height);
    }

    /**
     * Scrolls to 'value' (within 0..maxScroll); true when it moved (its
     * indicator then shows).
     */
    scrollTo(value) {
        const before = this.scroll;
        this.scroll = Math.min(this.maxScroll(), Math.max(0, value));
        const moved = this.scroll !== before;
        if (moved) {
            this.indicator.show();
        }

        return moved;
    }

    /**
     * Shows its indicator briefly (Ui: a page shown, a layer opened).
     */
    flashIndicator() {
        this.indicator.show();
    }

    /**
     * Scrolls so that line 'index' is seen whole.
     */
    reveal(index) {
        if (index < 0) {
            return;
        }

        const lineHeight = this.lineHeight();
        const top = index * lineHeight;
        const seen = this.inside().height;
        if (top < this.scroll) {
            this.scrollTo(top);
        } else if (top + lineHeight > this.scroll + seen) {
            this.scrollTo(top + lineHeight - seen);
        }
    }

    /**
     * Selects line 'index' (said to onSelect when it changed).
     */
    select(index) {
        const bounded = Math.min(this.listItems.length - 1, Math.max(0, index));
        if (this.listItems.length === 0 || bounded === this.selectedIndex) {
            return;
        }

        this.selectedIndex = bounded;
        this.reveal(bounded);
        this.onSelectHandler?.(bounded, this.listItems[bounded], this);
    }

    /**
     * The line under the window y; -1 when none.
     */
    lineAt(y) {
        const inside = this.inside();
        const index = Math.floor((y - inside.y + this.scroll) / this.lineHeight());
        return index >= 0 && index < this.listItems.length ? index : -1;
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const inside = this.inside();
        const lineHeight = this.lineHeight();
        const paddingX = style.paddingX ?? 0;
        this.drag.glide((dx, dy) => this.scrollTo(this.scroll + dy));
        this.scrollTo(this.scroll);

        // the lines seen, cut to the inside, each in the style of its states
        this.ui.pushClip(g, inside);
        const first = Math.floor(this.scroll / lineHeight);
        const last = Math.min(this.listItems.length - 1, Math.floor((this.scroll + inside.height) / lineHeight));
        const rowStyles = new Map();
        const hoveredLine = this.hoveredLine();

        for (let i = first; i <= last; i++) {
            const top = inside.y + i * lineHeight - this.scroll;
            const states = { hover: i === hoveredLine, selected: i === this.selectedIndex, disabled: !this.usable };
            const rowStyle = this.rowStyle(states, style, rowStyles);
            if (rowStyle.background !== undefined && rowStyle.background !== null) {
                setColor(g, rowStyle.background);
                g.rectangle(inside.x, top, inside.width, lineHeight);
            }

            drawText(g, rowStyle, this.listItems[i], inside.x + paddingX, top, lineHeight);
        }

        // the scroll indicator, when it scrolls and is seen
        const maxScroll = this.maxScroll();
        const barColor = maxScroll > 0 ? this.indicator.color(style.track) : null;
        if (barColor !== null) {
            const total = maxScroll + inside.height;
            const length = Math.max(BAR_MIN_LENGTH, inside.height * inside.height / total);
            const at = inside.y + (inside.height - length) * this.scroll / maxScroll;
            setColor(g, barColor);
            g.rectangle(inside.x + inside.width - BAR_WIDTH - BAR_MARGIN, at, BAR_WIDTH, length, BAR_WIDTH / 2);
        }

        this.ui.popClip(g);
    }

    /**
     * The line under the mouse, while the list is hovered and usable; -1.
     */
    hoveredLine() {
        const isHovered = this.states.hover && this.usable;
        return isHovered ? this.lineAt(this.ui.mouseY) : -1;
    }

    /**
     * The style of a line in 'states' ({ hover, selected, disabled }): the
     * theme's rowKinds() over 'listStyle' (inherited); resolved once per
     * combination of states in 'cache' (a Map, one per frame).
     */
    rowStyle(states, listStyle, cache) {
        const key = `${states.hover}/${states.selected}/${states.disabled}`;
        if (!cache.has(key)) {
            cache.set(key, resolveStyle(this.ui.theme, this.rowKinds(), null, states, listStyle));
        }

        return cache.get(key);
    }

    onPress(x, y) {
        // a press stops a glide; else it selects the line under it
        this.drag.start(x, y);
        this.pressScroll = this.scroll;
        if (!this.drag.stoppedGlide) {
            const index = this.lineAt(y);
            if (index >= 0) {
                this.select(index);
            }
        }
    }

    onDrag(x, y) {
        // the list follows the mouse once it drags
        this.drag.move(x, y);
        if (this.drag.dragging) {
            this.scrollTo(this.pressScroll - this.drag.offset().y);
        }
    }

    onRelease() {
        this.drag.end();
    }

    onWheel(dx, dy) {
        // the wheel takes over from the glide
        this.drag.stop();
        return this.scrollTo(this.scroll - dy * WHEEL_STEP);
    }

    onKey(key) {
        // Enter: the line selected is activated
        if (key === "return" || key === "keypad enter") {
            const index = this.selectedIndex;
            if (index >= 0) {
                this.onActivateHandler?.(index, this.listItems[index], this);
            }

            return true;
        }

        // the lines a page holds
        const page = Math.max(1, Math.floor(this.inside().height / this.lineHeight()));
        const moves = {
            "up": this.selectedIndex - 1,
            "down": this.selectedIndex + 1,
            "pageup": this.selectedIndex - page,
            "pagedown": this.selectedIndex + page,
            "home": 0,
            "end": this.listItems.length - 1,
        };

        if (!(key in moves)) {
            return false;
        }

        this.select(moves[key]);
        return true;
    }
}
