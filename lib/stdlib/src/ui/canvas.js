/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A place of the interface the program draws itself (user, 2026-12-07: "un
// chart ou un oscillo sans tout casser"): at each frame onDraw(g, width,
// height) draws with g, its origin at the top left of the canvas's inside,
// cut to it (nothing drawn there goes over the rest of the interface); the
// mouse comes in the same local coordinates. The transform and the clip are
// put back after onDraw. The 3D (g.model) is not for a canvas: it is drawn
// under everything.
import { Component } from "stdlib/ui/component";

// Its size when none is given.
const DEFAULT_SIZE = { width: 200, height: 150 };

export class Canvas extends Component {
    /**
     * Component's options, onDraw(g, width, height, canvas), and, all in
     * pixels from its top left: onPress(x, y, canvas), onDrag(x, y,
     * canvas), onRelease(x, y, canvas), onHover(x, y, canvas), onWheel(dx,
     * dy, canvas) (true when used), onKey(key, canvas) (true when used),
     * focusable (default false: true to get the keys).
     */
    constructor(options = {}) {
        super(options);
        this.handlers = {
            draw: options.onDraw ?? null,
            press: options.onPress ?? null,
            drag: options.onDrag ?? null,
            release: options.onRelease ?? null,
            hover: options.onHover ?? null,
            wheel: options.onWheel ?? null,
            key: options.onKey ?? null,
        };
        this.takesKeys = options.focusable ?? false;
    }

    styleKinds() {
        return ["Component", "Canvas"];
    }

    get focusable() {
        return this.takesKeys;
    }

    get interactive() {
        const { press, drag, release, hover, wheel } = this.handlers;
        return [press, drag, release, hover, wheel].some(handler => handler !== null) || this.takesKeys;
    }

    /**
     * With an onDrag, the program uses the drag: a ScrollView around it
     * never takes its press over.
     */
    get keepsDrag() {
        return this.handlers.drag !== null;
    }

    measure() {
        return { ...DEFAULT_SIZE };
    }

    /**
     * The window point (x, y) in its inside's coordinates.
     */
    local(x, y) {
        const area = this.contentArea();
        return { x: x - area.x, y: y - area.y };
    }

    drawContent(g) {
        const draw = this.handlers.draw;
        if (draw === null) {
            return;
        }

        // its inside: the clip, and the origin there
        const area = this.contentArea();
        this.ui.pushClip(g, area);
        g.push();
        g.translate(area.x, area.y);
        draw(g, area.width, area.height, this);
        g.pop();
        this.ui.popClip(g);
    }

    onPress(x, y) {
        const at = this.local(x, y);
        this.handlers.press?.(at.x, at.y, this);
    }

    onDrag(x, y) {
        const at = this.local(x, y);
        this.handlers.drag?.(at.x, at.y, this);
    }

    onRelease(x, y) {
        const at = this.local(x, y);
        this.handlers.release?.(at.x, at.y, this);
    }

    onHover(x, y) {
        const at = this.local(x, y);
        this.handlers.hover?.(at.x, at.y, this);
    }

    onWheel(dx, dy) {
        return this.handlers.wheel?.(dx, dy, this) === true;
    }

    onKey(key) {
        return this.handlers.key?.(key, this) === true;
    }
}
