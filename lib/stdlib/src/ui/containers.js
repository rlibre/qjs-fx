/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The containers of stdlib/ui (user, 2026-12-07):
//   - Tabs: a row of tabs over the content of the one chosen;
//   - ScrollView: one child larger than its place, scrolled with the wheel,
//     by dragging it (with inertia: scroll.js), even from a button in it
//     (Ui hands it the press once it moves); the keyboard focus scrolls it
//     to show the component that gets it; its bars are indicators only,
//     never grabbed (scroll.js);
//   - Grid: children in rows and columns, each column as wide as its
//     widest, the space left to the columns that grow.
import { isKeyDown } from "qjsfx/input";
import { Component, setColor } from "stdlib/ui/component";
import { Box, HBox } from "stdlib/ui/box";
import { Button } from "stdlib/ui/controls";
import { Drag, Indicator } from "stdlib/ui/scroll";

// ### Tabs #####################################################################

// The bar under the tab chosen: its height in pixels.
const TAB_BAR_HEIGHT = 3;

/**
 * A tab of a Tabs: a flat button, "checked" while its content is shown; the
 * arrows choose the tab beside it.
 */
class TabButton extends Button {
    constructor(tabs, index, title) {
        super({ text: title, onClick: () => tabs.select(index) });
        this.tabs = tabs;
        this.index = index;
    }

    styleKinds() {
        return ["Component", "Tab"];
    }

    drawContent(g) {
        super.drawContent(g);

        // the bar under the tab chosen
        if (this.states.checked) {
            const style = this.resolvedStyle();
            const { x, y, width, height } = this.bounds;
            setColor(g, style.accent ?? [0.3, 0.5, 1, 1]);
            g.rectangle(x + 4, y + height - TAB_BAR_HEIGHT, width - 8, TAB_BAR_HEIGHT, TAB_BAR_HEIGHT / 2);
        }
    }

    onKey(key) {
        if (key === "left" || key === "right") {
            const step = key === "left" ? -1 : 1;
            this.tabs.select(this.index + step);
            this.tabs.focusTab();
            return true;
        }

        return super.onKey(key);
    }
}

export class Tabs extends Box {
    /**
     * Component's options, tabs ([{ title, content }]: content a
     * component), selected (an index, default 0), onChange(index).
     */
    constructor(options = {}) {
        super({ ...options, direction: "column", align: "stretch", children: [] });
        this.optionGap = options.gap ?? 0;
        this.onChangeHandler = options.onChange ?? null;
        this.header = this.add(new HBox({ gap: 2, align: "end" }));
        this.buttons = [];
        this.contents = [];

        // a button and a content per tab, the content taking the place left
        (options.tabs ?? []).forEach((tab, index) => {
            const button = this.header.add(new TabButton(this, index, tab.title));
            const content = this.add(tab.content);
            content.grow = content.grow || 1;
            this.buttons.push(button);
            this.contents.push(content);
        });

        this.chosen = -1;
        this.select(options.selected ?? 0, false);
    }

    styleKinds() {
        return ["Component", "Box", "Tabs"];
    }

    /**
     * The index of the tab shown.
     */
    get selected() {
        return this.chosen;
    }

    set selected(index) {
        this.select(index, false);
    }

    /**
     * Shows tab 'index' (within the tabs); onChange told when 'notify' and
     * it changed.
     */
    select(index, notify = true) {
        const bounded = Math.min(this.contents.length - 1, Math.max(0, index));
        if (bounded === this.chosen || this.contents.length === 0) {
            return;
        }

        this.chosen = bounded;
        this.buttons.forEach((button, i) => button.setState("checked", i === bounded));
        this.contents.forEach((content, i) => {
            content.visible = i === bounded;
        });

        if (notify) {
            this.onChangeHandler?.(bounded, this);
        }
    }

    /**
     * The keyboard focus to the tab shown (after the arrows).
     */
    focusTab() {
        this.ui?.setFocus(this.buttons[this.chosen] ?? null);
    }
}

// ### ScrollView ###############################################################

// Pixels a notch of the wheel scrolls.
const WHEEL_STEP = 40;

// The scroll indicators: their width, their margin from the edge, their
// least length.
const BAR_WIDTH = 6;
const BAR_MARGIN = 2;
const BAR_MIN_LENGTH = 20;

// Its size when none is given.
const DEFAULT_SIZE = { width: 300, height: 200 };

export class ScrollView extends Component {
    /**
     * Component's options; its one child (children[0], or `content`) is
     * shown at its wanted size, at least the view's, and scrolls.
     */
    constructor(options = {}) {
        const children = options.content !== undefined ? [options.content] : options.children ?? [];
        super({ ...options, children });
        this.scrollX = 0;
        this.scrollY = 0;
        this.drag = new Drag();
        this.pressScroll = { x: 0, y: 0 };   // the scroll at the press
        this.indicator = new Indicator();
    }

    styleKinds() {
        return ["Component", "ScrollView"];
    }

    get interactive() {
        return true;
    }

    /**
     * It scrolls when dragged: a ScrollView around it never takes its press
     * over.
     */
    get keepsDrag() {
        return true;
    }

    /**
     * Its content: its first child; null.
     */
    get content() {
        return this.children[0] ?? null;
    }

    measure() {
        return { ...DEFAULT_SIZE };
    }

    /**
     * Its inside (its bounds less its border): what is seen of the content.
     */
    inside() {
        const border = this.resolvedStyle().borderWidth ?? 0;
        const { x, y, width, height } = this.bounds;
        return { x: x + border, y: y + border, width: Math.max(0, width - 2 * border),
                 height: Math.max(0, height - 2 * border) };
    }

    /**
     * The size of the content: its wanted size, at least the inside's.
     */
    contentSize() {
        const inside = this.inside();
        const wanted = this.content?.wantedSize() ?? { width: 0, height: 0 };
        return { width: Math.max(inside.width, wanted.width), height: Math.max(inside.height, wanted.height) };
    }

    /**
     * The largest scrolls: { x, y }.
     */
    maxScroll() {
        const inside = this.inside();
        const size = this.contentSize();
        return { x: Math.max(0, size.width - inside.width), y: Math.max(0, size.height - inside.height) };
    }

    /**
     * Places the content at its size, moved by the scroll.
     */
    arrange() {
        const content = this.content;
        if (content === null || !content.visible) {
            return;
        }

        // the scroll within its bounds, the content there
        const max = this.maxScroll();
        this.scrollX = Math.min(max.x, Math.max(0, this.scrollX));
        this.scrollY = Math.min(max.y, Math.max(0, this.scrollY));
        const inside = this.inside();
        const size = this.contentSize();
        content.place(Math.round(inside.x - this.scrollX), Math.round(inside.y - this.scrollY), size.width,
                      size.height);
    }

    /**
     * Scrolls to (x, y) (within its bounds), the content placed again, its
     * indicators shown; true when it moved.
     */
    scrollTo(x, y) {
        const max = this.maxScroll();
        const newX = Math.min(max.x, Math.max(0, x));
        const newY = Math.min(max.y, Math.max(0, y));
        if (newX === this.scrollX && newY === this.scrollY) {
            return false;
        }

        this.scrollX = newX;
        this.scrollY = newY;
        this.arrange();
        this.indicator.show();
        return true;
    }

    /**
     * Shows its indicators briefly (Ui: a page shown, a layer opened).
     */
    flashIndicator() {
        this.indicator.show();
    }

    /**
     * Scrolls so that 'component' (one of its descendants) is seen whole
     * (Ui.setFocus).
     */
    revealComponent(component) {
        const inside = this.inside();
        const box = component.bounds;
        let x = this.scrollX;
        let y = this.scrollY;

        if (box.y < inside.y) {
            y -= inside.y - box.y;
        } else if (box.y + box.height > inside.y + inside.height) {
            y += box.y + box.height - (inside.y + inside.height);
        }

        if (box.x < inside.x) {
            x -= inside.x - box.x;
        } else if (box.x + box.width > inside.x + inside.width) {
            x += box.x + box.width - (inside.x + inside.width);
        }

        this.scrollTo(x, y);
    }

    childClip() {
        return this.inside();
    }

    /**
     * The indicators: { x: { at, length, track } | null, y: ... } in window
     * pixels (null: no scroll on that axis).
     */
    bars() {
        const inside = this.inside();
        const size = this.contentSize();
        const max = this.maxScroll();
        const bar = (seen, total, maxScroll, scroll, start) => {
            if (maxScroll <= 0) {
                return null;
            }

            const length = Math.max(BAR_MIN_LENGTH, seen * seen / total);
            return { at: start + (seen - length) * scroll / maxScroll, length, track: seen - length };
        };

        return {
            x: bar(inside.width, size.width, max.x, this.scrollX, inside.x),
            y: bar(inside.height, size.height, max.y, this.scrollY, inside.y),
        };
    }

    drawContent() {
        // the glide moves the content before it is drawn
        this.drag.glide((dx, dy) => this.scrollTo(this.scrollX + dx, this.scrollY + dy));
    }

    /**
     * Draws it, its content (cut to its inside), then its indicators over
     * them while they are seen.
     */
    draw(g) {
        super.draw(g);
        if (!this.visible) {
            return;
        }

        const style = this.resolvedStyle();
        const barColor = this.indicator.color(style.track ?? [0.5, 0.5, 0.5, 0.6]);
        if (barColor === null) {
            return;
        }

        const inside = this.inside();
        const bars = this.bars();
        setColor(g, barColor);

        if (bars.y !== null) {
            g.rectangle(inside.x + inside.width - BAR_WIDTH - BAR_MARGIN, bars.y.at, BAR_WIDTH, bars.y.length,
                        BAR_WIDTH / 2);
        }

        if (bars.x !== null) {
            g.rectangle(bars.x.at, inside.y + inside.height - BAR_WIDTH - BAR_MARGIN, bars.x.length, BAR_WIDTH,
                        BAR_WIDTH / 2);
        }
    }

    onPress(x, y) {
        // the content may be dragged from here (a glide stops)
        this.drag.start(x, y);
        this.pressScroll = { x: this.scrollX, y: this.scrollY };
    }

    onDrag(x, y) {
        // the content follows the mouse once it drags
        this.drag.move(x, y);
        if (this.drag.dragging) {
            const offset = this.drag.offset();
            this.scrollTo(this.pressScroll.x - offset.x, this.pressScroll.y - offset.y);
        }
    }

    onRelease() {
        this.drag.end();
    }

    // ### A press on a child, watched (Ui) ######################################

    /**
     * True while its content goes on by itself (a press then stops it, and
     * Ui gives that press to it, not to the child under the mouse).
     */
    get gliding() {
        return this.drag.gliding;
    }

    /**
     * A press on one of its children that does not keep its drag: it may
     * drag the content from there.
     */
    watchPress(x, y) {
        this.onPress(x, y);
    }

    /**
     * The mouse moved during a watched press: true when it went far enough
     * to drag (Ui then takes the press from the child and gives it to it).
     */
    watchDrag(x, y) {
        return this.drag.beyondThreshold(x, y);
    }

    /**
     * The watched press ended in the child (it did not drag).
     */
    endWatch() {
        this.drag.end();
    }

    onWheel(dx, dy) {
        // the wheel takes over from the glide; with Shift, a wheel that only
        // turns up and down scrolls across (a mouse with one wheel)
        this.drag.stop();
        const across = dx === 0 && isKeyDown("left shift", "right shift");
        const scrollDx = across ? dy : dx;
        const scrollDy = across ? 0 : dy;
        return this.scrollTo(this.scrollX - scrollDx * WHEEL_STEP, this.scrollY - scrollDy * WHEEL_STEP);
    }
}

// ### Grid #####################################################################

export class Grid extends Component {
    /**
     * Component's options, columns (default 2), gap (between rows and
     * columns; else the style's), columnGrow (an array: the share of the
     * width left each column takes, default none), align (in its cell, up
     * and down: "start", "center" (default), "end", "stretch"). The children
     * go row by row; each fills the width of its column.
     */
    constructor(options = {}) {
        super(options);
        this.columns = Math.max(1, options.columns ?? 2);
        this.optionGap = options.gap ?? null;
        this.columnGrow = options.columnGrow ?? [];
        this.cellAlign = options.align ?? "center";
    }

    styleKinds() {
        return ["Component", "Grid"];
    }

    /**
     * Its gap: the option, else the style's.
     */
    gap() {
        return this.optionGap ?? this.resolvedStyle().gap ?? 8;
    }

    /**
     * The children in the grid (visible, without a fixed place).
     */
    cells() {
        return this.children.filter(child => child.visible && child.x === null && child.y === null);
    }

    /**
     * The widths of the columns and the heights of the rows the children
     * want, and their sizes.
     */
    tracks() {
        const cells = this.cells();
        const sizes = cells.map(child => child.wantedSize());
        const rows = Math.ceil(cells.length / this.columns);
        const widths = new Array(this.columns).fill(0);
        const heights = new Array(rows).fill(0);

        sizes.forEach((size, i) => {
            const column = i % this.columns;
            const row = Math.floor(i / this.columns);
            widths[column] = Math.max(widths[column], size.width);
            heights[row] = Math.max(heights[row], size.height);
        });

        return { cells, sizes, widths, heights };
    }

    measure() {
        const style = this.resolvedStyle();
        const gap = this.gap();
        const { widths, heights } = this.tracks();
        const width = widths.reduce((sum, w) => sum + w, 0) + Math.max(0, widths.length - 1) * gap;
        const height = heights.reduce((sum, h) => sum + h, 0) + Math.max(0, heights.length - 1) * gap;
        return { width: width + 2 * (style.paddingX ?? 0), height: height + 2 * (style.paddingY ?? 0) };
    }

    arrange() {
        super.arrange();
        const area = this.contentArea();
        const gap = this.gap();
        const { cells, sizes, widths, heights } = this.tracks();

        // the width left, shared by the columns that grow
        const used = widths.reduce((sum, w) => sum + w, 0) + Math.max(0, widths.length - 1) * gap;
        const totalGrow = widths.reduce((sum, _, i) => sum + (this.columnGrow[i] ?? 0), 0);
        const left = Math.max(0, area.width - used);
        const columnWidths = widths.map((w, i) => w + (totalGrow > 0 ? left * (this.columnGrow[i] ?? 0) / totalGrow : 0));

        // where each column and each row starts
        const columnStarts = [];
        let x = area.x;
        for (const width of columnWidths) {
            columnStarts.push(x);
            x += width + gap;
        }

        const rowStarts = [];
        let y = area.y;
        for (const height of heights) {
            rowStarts.push(y);
            y += height + gap;
        }

        // each cell: the width of its column, up and down by the alignment
        cells.forEach((child, i) => {
            const column = i % this.columns;
            const row = Math.floor(i / this.columns);
            const rowHeight = heights[row];
            const height = this.cellAlign === "stretch" ? rowHeight : sizes[i].height;
            let top = rowStarts[row];
            if (this.cellAlign === "center") {
                top += (rowHeight - height) / 2;
            } else if (this.cellAlign === "end") {
                top += rowHeight - height;
            }

            child.place(Math.round(columnStarts[column]), Math.round(top), Math.round(columnWidths[column]),
                        Math.round(height));
        });
    }
}
