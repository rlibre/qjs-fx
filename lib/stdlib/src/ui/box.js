/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The boxes of stdlib/ui: they place their children in a row (HBox) or a
// column (VBox), as CSS's flex box does:
//   - along the box (its main axis): each child its wanted size, then the
//     space left shared between the children with `grow` (in proportion);
//     what remains placed by `justify`: "start", "center", "end",
//     "between" (spread, none at the ends);
//   - across: each child placed by its own `alignSelf`, else the box's `align`:
//     "start", "center", "end", "stretch" (the whole width or height);
//   - `gap` pixels between two children (style or option), the box's padding
//     around them;
//   - `wrap`: children that do not fit go on a new line (no grow then);
//   - a child with a fixed place (x, y) is out of the flow: at that place in
//     the box's content area.
// A Page is a column that fills the window; Ui shows one at a time.
import { Component } from "stdlib/ui/component";

export class Box extends Component {
    /**
     * A box: Component's options and direction ("row" | "column"), justify,
     * align, gap, wrap.
     */
    constructor(options = {}) {
        super(options);
        this.direction = options.direction ?? "column";
        this.justify = options.justify ?? "start";
        this.align = options.align ?? "stretch";
        this.optionGap = options.gap ?? null;
        this.wrap = options.wrap ?? false;
    }

    styleKinds() {
        return ["Component", "Box"];
    }

    /**
     * Its gap: the option, else the style's.
     */
    gap() {
        return this.optionGap ?? this.resolvedStyle().gap ?? 0;
    }

    /**
     * The children in its flow (visible, without a fixed place).
     */
    flowChildren() {
        return this.children.filter(child => child.visible && child.x === null && child.y === null);
    }

    /**
     * Its content's size: the children one after the other along, the
     * largest across, plus the gaps and the padding (on one line, even when
     * it wraps).
     */
    measure() {
        const style = this.resolvedStyle();
        const row = this.direction === "row";
        const children = this.flowChildren();
        let along = 0;
        let across = 0;

        for (const child of children) {
            const size = child.wantedSize();
            along += row ? size.width : size.height;
            across = Math.max(across, row ? size.height : size.width);
        }

        along += Math.max(0, children.length - 1) * this.gap();
        const paddingX = 2 * (style.paddingX ?? 0);
        const paddingY = 2 * (style.paddingY ?? 0);
        return row ? { width: along + paddingX, height: across + paddingY } : { width: across + paddingX, height: along + paddingY };
    }

    /**
     * Places the children: the lines (one without wrap), then in each line
     * along and across; the children with a fixed place apart.
     */
    arrange() {
        const area = this.contentArea();
        const row = this.direction === "row";
        const mainSize = row ? area.width : area.height;
        const gap = this.gap();

        // the children with a fixed place
        for (const child of this.children) {
            const fixedPlace = child.visible && (child.x !== null || child.y !== null);
            if (fixedPlace) {
                const size = child.wantedSize();
                child.place(area.x + (child.x ?? 0), area.y + (child.y ?? 0), size.width, size.height);
            }
        }

        // the others, line by line
        const lines = this.splitLines(this.flowChildren(), mainSize, gap);
        let crossStart = row ? area.y : area.x;
        const crossSize = row ? area.height : area.width;

        for (const line of lines) {
            const lineCross = lines.length === 1 ? crossSize : line.cross;
            this.arrangeLine(line, area, crossStart, lineCross, mainSize, gap);
            crossStart += lineCross + gap;
        }
    }

    /**
     * The children cut into lines that fit 'mainSize' (one line without
     * wrap): [{ children, sizes, cross }].
     */
    splitLines(children, mainSize, gap) {
        const row = this.direction === "row";
        const lines = [];
        let line = { children: [], sizes: [], along: 0, cross: 0 };

        for (const child of children) {
            const size = child.wantedSize();
            const along = row ? size.width : size.height;
            const needed = line.children.length === 0 ? along : line.along + gap + along;

            // a new line when it does not fit (never for the first of a line)
            if (this.wrap && line.children.length > 0 && needed > mainSize) {
                lines.push(line);
                line = { children: [], sizes: [], along: 0, cross: 0 };
            }

            line.along = line.children.length === 0 ? along : line.along + gap + along;
            line.cross = Math.max(line.cross, row ? size.height : size.width);
            line.children.push(child);
            line.sizes.push(size);
        }

        if (line.children.length > 0) {
            lines.push(line);
        }

        return lines;
    }

    /**
     * Places the children of one line: their sizes along (grown), their
     * start by `justify`, each across by its alignment.
     */
    arrangeLine(line, area, crossStart, crossSize, mainSize, gap) {
        const row = this.direction === "row";
        const count = line.children.length;

        // the space left, shared by grow (not when wrapping)
        const left = mainSize - line.along;
        const totalGrow = this.wrap ? 0 : line.children.reduce((sum, child) => sum + child.grow, 0);
        const alongSizes = line.sizes.map((size, i) => {
            const own = row ? size.width : size.height;
            const share = totalGrow > 0 && left > 0 ? left * line.children[i].grow / totalGrow : 0;
            return own + share;
        });

        // where the first starts, and the space between them, by justify
        const used = alongSizes.reduce((sum, size) => sum + size, 0) + Math.max(0, count - 1) * gap;
        const free = totalGrow > 0 ? 0 : Math.max(0, mainSize - used);
        let start = row ? area.x : area.y;
        let between = gap;
        if (this.justify === "center") {
            start += free / 2;
        } else if (this.justify === "end") {
            start += free;
        } else if (this.justify === "between" && count > 1) {
            between = gap + free / (count - 1);
        }

        // each child: along, then across by its alignment
        let along = start;

        line.children.forEach((child, i) => {
            const size = line.sizes[i];
            const ownCross = row ? size.height : size.width;
            const alignment = child.selfAlign ?? this.align;
            let cross = Math.min(ownCross, crossSize);
            let crossAt = crossStart;
            if (alignment === "stretch") {
                cross = crossSize;
            } else if (alignment === "center") {
                crossAt += (crossSize - cross) / 2;
            } else if (alignment === "end") {
                crossAt += crossSize - cross;
            }

            if (row) {
                child.place(Math.round(along), Math.round(crossAt), Math.round(alongSizes[i]), Math.round(cross));
            } else {
                child.place(Math.round(crossAt), Math.round(along), Math.round(cross), Math.round(alongSizes[i]));
            }

            along += alongSizes[i] + between;
        });
    }
}

/**
 * A column of children.
 */
export class VBox extends Box {
    constructor(options = {}) {
        super({ ...options, direction: "column" });
    }

    styleKinds() {
        return ["Component", "Box", "VBox"];
    }
}

/**
 * A row of children.
 */
export class HBox extends Box {
    constructor(options = {}) {
        super({ ...options, direction: "row" });
    }

    styleKinds() {
        return ["Component", "Box", "HBox"];
    }
}

/**
 * A page: a column that fills the window (Ui.show / push / pop). Its
 * children are centered by default (align and justify options to change).
 */
export class Page extends Box {
    constructor(options = {}) {
        super({ align: "center", ...options, direction: "column" });
    }

    styleKinds() {
        return ["Component", "Box", "Page"];
    }
}
