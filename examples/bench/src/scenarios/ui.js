/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Scenario "ui": the components of stdlib/ui, as a program uses them (its
// public API only). The size is the count of components (of lines for the
// variant "list"). The harness times the case's update (the program's work
// on the interface: building, changing, events sent) apart from its draw
// (ui.draw: the layout when something changed, then the painting: stdlib/ui
// does both in ui.draw, they are not told apart). A tree is a page with a
// view that scrolls, holding rows of ROW_LENGTH components (a label, a
// button, a box to check, in turn): most of it is out of the window, as in a
// long form.
import { newFont } from "qjsfx/graphics";
import { Button, Checkbox, Grid, HBox, Label, List, Page, ScrollView, Ui, VBox } from "stdlib/ui";
import regularFile from "../fonts/OpenSans-Regular.ttf" with { type: "bytes" };

// The components of a row of a tree, the columns of the grid.
const ROW_LENGTH = 10;

// The size of the text, pixels.
const FONT_SIZE = 16;

// The background when the theme has none.
const DEFAULT_BACKGROUND = [0.1, 0.1, 0.12];

// Frames the list scrolls one way, then the other.
const SCROLL_FRAMES = 30;

// The font of the components, made once by prepare().
let font = null;

/**
 * The font (in load()).
 */
function prepare() {
    font = newFont(regularFile, FONT_SIZE);
}

/**
 * The component 'index' of a tree: a label, a button, a box to check, in
 * turn; the labels and buttons also go into 'made'.
 */
function newLeaf(index, made) {
    switch (index % 3) {
        case 0: {
            const label = new Label({ text: `Label ${index}` });
            made.labels.push(label);
            return label;
        }
        case 1: {
            const button = new Button({ text: `Button ${index}` });
            made.buttons.push(button);
            return button;
        }
        default: {
            return new Checkbox({ text: `Box ${index}`, checked: index % 2 === 0 });
        }
    }
}

/**
 * A page of 'count' components in rows of ROW_LENGTH, in a view that
 * scrolls: { page, labels, buttons }.
 */
function newTreePage(count) {
    const made = { page: null, labels: [], buttons: [] };
    const rows = [];

    for (let start = 0; start < count; start += ROW_LENGTH) {
        const end = Math.min(start + ROW_LENGTH, count);
        const children = [];

        for (let index = start; index < end; index++) {
            children.push(newLeaf(index, made));
        }

        rows.push(new HBox({ children }));
    }

    const content = new VBox({ children: rows });
    made.page = new Page({ children: [new ScrollView({ grow: 1, alignSelf: "stretch", content })] });
    return made;
}

/**
 * A page of 'count' labels in a grid of ROW_LENGTH columns, in a view that
 * scrolls.
 */
function newGridPage(count) {
    const labels = [];

    for (let index = 0; index < count; index++) {
        labels.push(new Label({ text: `Cell ${index}` }));
    }

    const grid = new Grid({ columns: ROW_LENGTH, children: labels });
    return new Page({ children: [new ScrollView({ grow: 1, alignSelf: "stretch", content: grid })] });
}

/**
 * A case showing 'page' in a Ui of its own; 'work(ui, frame, ratio)', when
 * given, is the program's work of each update (frame: 0, 1, 2...; ratio: the
 * display scale of the last frame drawn, for the window points of the
 * mouse). The checksum is 'count' (the components made).
 */
function newUiCase(page, count, work) {
    const ui = new Ui({ font });
    ui.show(page);
    let frame = 0;
    let ratio = 1;

    return {
        update() {
            if (work !== undefined) {
                work(ui, frame, ratio);
            }

            frame++;
        },
        draw(g) {
            const background = ui.background ?? DEFAULT_BACKGROUND;
            g.clear(background[0], background[1], background[2]);
            ui.draw(g);
            ratio = g.devicePixelRatio;
        },
        checksum() {
            return count;
        },
    };
}

/**
 * The window point (x, y) at the middle of 'component', from its bounds
 * (the interface's pixels) and the display scale 'ratio'; null before its
 * first layout.
 */
function middleOf(component, ratio) {
    const bounds = component.bounds;
    if (bounds.width <= 0) {
        return null;
    }

    return { x: (bounds.x + bounds.width / 2) * ratio, y: (bounds.y + bounds.height / 2) * ratio };
}

/**
 * A case of a tree whose every label gets a new text at each frame.
 */
function newTextUpdateCase(count) {
    const made = newTreePage(count);

    return newUiCase(made.page, count, (ui, frame) => {
        made.labels.forEach((label, index) => {
            label.text = `Label ${index}: ${frame}`;
        });
    });
}

/**
 * A case of a tree where one component asks for a new layout at each frame
 * (another each frame).
 */
function newRelayoutCase(count) {
    const made = newTreePage(count);
    const leaves = [...made.labels, ...made.buttons];

    return newUiCase(made.page, count, (ui, frame) => {
        leaves[frame % leaves.length].invalidate();
    });
}

/**
 * A case of a tree that gets, at each frame, the mouse moved over a button
 * (another each frame, among the first ones: those in the window) and the
 * key Tab (the focus to the next component).
 */
function newEventsCase(count) {
    const made = newTreePage(count);
    const shown = Math.min(made.buttons.length, ROW_LENGTH * 4);

    return newUiCase(made.page, count, (ui, frame, ratio) => {
        // the mouse over a button, once the layout placed it
        const button = made.buttons[frame % shown];
        const point = button !== undefined ? middleOf(button, ratio) : null;
        if (point !== null) {
            ui.mousemoved(point.x, point.y);
        }

        ui.keypressed("tab", "tab", false);
    });
}

/**
 * A case of a list of 'count' lines scrolled by the wheel at each frame,
 * SCROLL_FRAMES frames down, then as many up.
 */
function newListCase(count) {
    const items = Array.from({ length: count }, (_, index) => `Line ${index}`);
    const list = new List({ items, grow: 1, alignSelf: "stretch" });
    const page = new Page({ children: [list] });

    return newUiCase(page, count, (ui, frame, ratio) => {
        // the mouse over the list, once it is placed, then a notch of the wheel
        const point = middleOf(list, ratio);
        if (point === null) {
            return;
        }

        const goesDown = Math.floor(frame / SCROLL_FRAMES) % 2 === 0;
        ui.mousemoved(point.x, point.y);
        ui.wheelmoved(0, goesDown ? -1 : 1);
    });
}

export const uiScenario = {
    name: "ui",
    unit: "components",
    needsGpu: true,
    defaultSizes: [10, 100, 1000],
    prepare,
    variants: [
        {
            name: "static",
            description: "a tree (VBox of HBox rows: Label, Button, Checkbox) in a ScrollView, nothing changes",
            create: count => newUiCase(newTreePage(count).page, count),
        },
        {
            name: "grid",
            description: `labels in a Grid of ${ROW_LENGTH} columns in a ScrollView, nothing changes`,
            create: count => newUiCase(newGridPage(count), count),
        },
        {
            name: "build",
            description: "the tree made again and shown at each frame (update: the making; draw: layout and painting)",
            create: count => newUiCase(newTreePage(count).page, count, ui => ui.show(newTreePage(count).page)),
        },
        {
            name: "text-update",
            description: "every label of the tree gets a new text at each frame",
            create: count => newTextUpdateCase(count),
        },
        {
            name: "relayout",
            description: "one component of the tree calls invalidate() at each frame (the whole page is laid out again)",
            create: count => newRelayoutCase(count),
        },
        {
            name: "events",
            description: "the tree gets a mouse move over a button and the key Tab at each frame",
            create: count => newEventsCase(count),
        },
        {
            name: "list",
            description: "a List of N lines scrolled by the wheel at each frame",
            create: count => newListCase(count),
        },
    ],
};
