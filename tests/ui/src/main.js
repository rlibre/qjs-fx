/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of stdlib/ui, run in draw(g) with a real g: each part builds its page,
// lays it out by drawing it (ui.draw), then gives the Ui the events a player
// would (the mouse at the components' places, keys, text) and checks what
// changed. Parts: flex layout and grid, styles by state and theme, the mouse
// on the controls, the focus and Tab, the keys of a list, the editing of a
// text field, the dropdown, the context menu, the dialogs, the ScrollView,
// the tabs, the pages.
//
// Not covered: what needs a modifier key held (Shift+Tab, Shift+arrows,
// Ctrl+A / C / X / V): qjsfx/input reads the real keyboard; the inertia
// (it depends on time between frames); the tooltips (600 ms of rest); the
// fading of the scroll indicators (only shown / not shown is checked).
import { newFont, newLinearGradient, newRadialGradient, newConicGradient } from "qjsfx/graphics";
import { setCursor } from "qjsfx/input";
import {
    Ui, defaultTheme, darkTheme, lightTheme, Component, Page, VBox, HBox, Label, Button, Checkbox, Switch, Slider, List, TextField,
    Dropdown, Tabs, ScrollView, Grid, Canvas, Gauge, Knob,
} from "stdlib/ui";
import { Tests } from "test/assert";
import fontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };

const t = new Tests("ui");

// The mouse button that presses components.
const LEFT = 1;

let font = null;
let finished = false;

// ### Helpers ###################################################################

/**
 * A Ui showing 'page', laid out by a first drawing.
 */
function newUi(g, page, pixelRatio = 1) {
    // at a known display scale, whatever the screen running the tests
    const ui = new Ui({ font });
    ui.fixedPixelRatio = pixelRatio;
    ui.show(page);
    ui.draw(g);
    return ui;
}

/**
 * The middle of a component, window pixels.
 */
function center(component) {
    const { x, y, width, height } = component.bounds;
    return { x: x + width / 2, y: y + height / 2 };
}

/**
 * A click (press and release) at the window point (x, y).
 */
function clickAt(ui, x, y) {
    ui.mousepressed(x, y, LEFT);
    ui.mousereleased(x, y, LEFT);
}

/**
 * A click in the middle of a component.
 */
function click(ui, component) {
    const at = center(component);
    clickAt(ui, at.x, at.y);
}

/**
 * The bounds of 'component' from the top left of 'origin': [x, y, width,
 * height].
 */
function placeIn(component, origin) {
    const { x, y, width, height } = component.bounds;
    return [x - origin.bounds.x, y - origin.bounds.y, width, height];
}

/**
 * A component of a fixed size that shows nothing.
 */
function block(width, height, options = {}) {
    return new Component({ width, height, ...options });
}

/**
 * A window point where no component is (the bottom right corner: every
 * page of this test is laid out from the top left).
 */
function emptyPoint(g) {
    return { x: g.width - 2, y: g.height - 2 };
}

// ### Layout ####################################################################

function testFlex(g) {
    // a row: sizes, grow, align across, alignSelf
    const a = block(50, 20);
    const b = block(60, 30, { grow: 1 });
    const c = block(40, 20, { alignSelf: "end" });
    const row = new HBox({ width: 300, height: 50, gap: 10, align: "center", children: [a, b, c] });

    // a column: justify "between", stretched across
    const d = block(30, 20);
    const e = block(30, 20);
    const f = block(30, 20);
    const column = new VBox({ width: 120, height: 200, gap: 0, justify: "between", children: [d, e, f] });

    // justify "center" and "end"
    const centered = block(20, 20);
    const ended = block(20, 20);
    const centerBox = new VBox({ width: 50, height: 100, justify: "center", align: "start", children: [centered] });
    const endBox = new VBox({ width: 50, height: 100, justify: "end", align: "start", children: [ended] });

    // wrap: the third does not fit on the first line
    const w1 = block(40, 20);
    const w2 = block(40, 20);
    const w3 = block(40, 20);
    const wrapped = new HBox({ width: 100, height: 60, gap: 10, wrap: true, align: "start", children: [w1, w2, w3] });

    // a hidden child takes no room
    const h1 = block(50, 20);
    const hidden = block(50, 20, { visible: false });
    const h3 = block(50, 20);
    const withHidden = new HBox({ width: 200, height: 20, gap: 0, children: [h1, hidden, h3] });

    const page = new Page({ align: "start", children: [row, column, centerBox, endBox, wrapped, withHidden] });
    newUi(g, page);

    t.equal("row: first", placeIn(a, row), [0, 15, 50, 20]);
    t.equal("row: grown", placeIn(b, row), [60, 10, 190, 30]);
    t.equal("row: alignSelf end", placeIn(c, row), [260, 30, 40, 20]);
    t.equal("column between: first", placeIn(d, column), [0, 0, 120, 20]);
    t.equal("column between: middle", placeIn(e, column), [0, 90, 120, 20]);
    t.equal("column between: last", placeIn(f, column), [0, 180, 120, 20]);
    t.equal("justify center", placeIn(centered, centerBox), [0, 40, 20, 20]);
    t.equal("justify end", placeIn(ended, endBox), [0, 80, 20, 20]);
    t.equal("wrap: second on the first line", placeIn(w2, wrapped), [50, 0, 40, 20]);
    t.equal("wrap: third on a new line", placeIn(w3, wrapped), [0, 30, 40, 20]);
    t.equal("hidden child: no room", placeIn(h3, withHidden), [50, 0, 50, 20]);
}

function testGrid(g) {
    // two columns, the second grows: widths 70 and 80 wanted, 140 left
    const ga = block(50, 20);
    const gb = block(80, 30);
    const gc = block(70, 20);
    const gd = block(60, 20);
    const grid = new Grid({ width: 300, columns: 2, columnGrow: [0, 1], gap: 10, children: [ga, gb, gc, gd] });
    newUi(g, new Page({ align: "start", children: [grid] }));

    t.equal("grid: centered in its row", placeIn(ga, grid), [0, 5, 70, 20]);
    t.equal("grid: column that grows", placeIn(gb, grid), [80, 0, 220, 30]);
    t.equal("grid: second row", placeIn(gc, grid), [0, 40, 70, 20]);
    t.equal("grid: second row, second column", placeIn(gd, grid), [80, 40, 220, 20]);
    t.equal("grid: its height", grid.bounds.height, 60);
}

// ### Styles ####################################################################

function testStyles(g) {
    const button = new Button({ text: "Bouton" });
    const styled = new Button({ text: "Rouge", style: { background: [1, 0, 0, 1], hover: { background: [0, 1, 0, 1] } } });
    const other = new Button({ text: "Autre" });
    const label = new Label({ text: "Texte" });
    const field = new TextField();
    const follower = new Button({ text: "Suit", style: { textColor: "inherit" } });
    const orange = [1, 0.5, 0, 1];
    const colored = new VBox({ style: { textColor: orange }, children: [label, field, follower] });
    const rootLabel = new Label({ text: "Racine" });
    const ui = newUi(g, new Page({ align: "start", children: [button, styled, other, colored, rootLabel] }));
    const themed = defaultTheme.Button;

    // the states of the theme, by the mouse
    t.equal("base", button.resolvedStyle().background, themed.base.background);
    const at = center(button);
    ui.mousemoved(at.x, at.y);
    t.equal("hover", button.resolvedStyle().background, themed.hover.background);
    ui.mousepressed(at.x, at.y, LEFT);
    t.equal("active (pressed)", button.resolvedStyle().background, themed.active.background);
    t.equal("focus: the outline", button.resolvedStyle().outlineWidth, themed.focus.outlineWidth);
    ui.mousereleased(at.x, at.y, LEFT);
    t.equal("released: hover again", button.resolvedStyle().background, themed.hover.background);
    button.enabled = false;
    t.equal("disabled", button.resolvedStyle().background, themed.disabled.background);

    // its own style over the theme's, by state too
    t.equal("own style", styled.resolvedStyle().background, [1, 0, 0, 1]);
    const styledAt = center(styled);
    ui.mousemoved(styledAt.x, styledAt.y);
    t.equal("own style: hover", styled.resolvedStyle().background, [0, 1, 0, 1]);

    // inherited from the parent: the text color, the Ui's font; the root's
    // color from the theme's entry Ui
    t.equal("inherited text color", label.resolvedStyle().textColor, orange);
    t.check("inherited font", label.resolvedStyle().font === font);
    t.equal("text color of the root", rootLabel.resolvedStyle().textColor, defaultTheme.Ui.base.textColor);

    // a field paints its background: its own color; "inherit" takes the parent's
    t.equal("own text color of a field in a colored parent", field.resolvedStyle().textColor,
            defaultTheme.TextField.base.textColor);
    t.equal("\"inherit\": the parent's over the theme's", follower.resolvedStyle().textColor, orange);
    const badInherit = new Label({ text: "Mauvais", style: { paddingX: "inherit" } });
    t.throws("\"inherit\" on another property", () => badInherit.resolvedStyle(), "TypeError", "paddingX");

    // another theme while running, the root's color too
    const blue = [0, 0, 1, 1];
    const green = [0, 1, 0, 1];
    ui.theme = {
        ...defaultTheme,
        Ui: { base: { textColor: green } },
        Button: { ...themed, base: { ...themed.base, background: blue } },
    };
    t.equal("theme changed", other.resolvedStyle().background, blue);
    t.equal("theme changed: the root's text color", rootLabel.resolvedStyle().textColor, green);
    t.check("a theme without a window background: none", ui.background === null);

    // the two themes of stdlib/ui, the dark one by default: the window's
    // background from "Ui", the root and the components following a switch
    t.check("the default theme: the dark one", defaultTheme === darkTheme);
    ui.theme = lightTheme;
    t.equal("light theme: the window's background", ui.background, lightTheme.Ui.base.background);
    t.equal("light theme: the root's text color", rootLabel.resolvedStyle().textColor,
            lightTheme.Ui.base.textColor);
    t.equal("light theme: a button", other.resolvedStyle().background, lightTheme.Button.base.background);
    ui.theme = darkTheme;
    t.equal("dark theme: the window's background", ui.background, darkTheme.Ui.base.background);
}

// ### The mouse cursor ##########################################################

function testCursor(g) {
    const button = new Button({ text: "Bouton" });
    const off = new Button({ text: "Éteint", enabled: false });
    const field = new TextField();
    const own = new Label({ text: "Main", tooltip: "main", style: { cursor: "pointer" } });
    const inner = new Label({ text: "Hérite", tooltip: "hérite" });
    const box = new VBox({ style: { cursor: "text" }, children: [inner] });
    const ui = newUi(g, new Page({ align: "start", children: [button, off, field, own, box] }));

    // the cursor shown once the mouse is over 'component' and a frame drawn
    const cursorOver = component => {
        const at = center(component);
        ui.mousemoved(at.x, at.y);
        ui.draw(g);
        return ui.cursorShown;
    };

    // the theme's: the hand on what is clicked, the I-beam on a text field,
    // the arrow on a disabled one and on nothing
    t.equal("cursor: a button", cursorOver(button), "pointer");
    t.equal("cursor: a text field", cursorOver(field), "text");
    t.equal("cursor: a disabled button", cursorOver(off), "default");
    ui.mousemoved(g.width - 1, g.height - 1);
    ui.draw(g);
    t.equal("cursor: nothing under the mouse", ui.cursorShown, "default");

    // its own style; inherited from its parent, as in CSS
    t.equal("cursor: own style", cursorOver(own), "pointer");
    t.equal("cursor: inherited", cursorOver(inner), "text");

    // a press keeps the cursor of the component pressed, even off it
    const at = center(button);
    ui.mousemoved(at.x, at.y);
    ui.mousepressed(at.x, at.y, LEFT);
    ui.mousemoved(g.width - 1, g.height - 1);
    ui.draw(g);
    t.equal("cursor: pressed, then off it", ui.cursorShown, "pointer");
    ui.mousereleased(g.width - 1, g.height - 1, LEFT);
    ui.draw(g);
    t.equal("cursor: released off it", ui.cursorShown, "default");

    // over nothing that takes the mouse: the page's ("none": hidden, a game)
    const hidden = new Page({ align: "start", style: { cursor: "none" }, children: [new Button({ text: "Main" })] });
    const hiddenUi = newUi(g, hidden);
    hiddenUi.mousemoved(g.width - 1, g.height - 1);
    hiddenUi.draw(g);
    t.equal("cursor: a page's \"none\" over nothing", hiddenUi.cursorShown, "none");
    const hiddenButton = hidden.children[0];
    const hiddenAt = center(hiddenButton);
    hiddenUi.mousemoved(hiddenAt.x, hiddenAt.y);
    hiddenUi.draw(g);
    t.equal("cursor: a button on that page", hiddenUi.cursorShown, "pointer");
    setCursor("default");

    // qjsfx/input: CSS's names only
    t.throws("setCursor: unknown name", () => setCursor(/** @type {any} */ ("main")), "TypeError", "main");
}

// ### Overflow ##################################################################

function testOverflow(g) {
    // a row narrower than its button (a box does not shrink its children
    // along it): "visible" lets the button out (it is clicked out of the
    // box), "hidden" cuts it at the box's padding box
    let clicks = 0;
    const onClick = () => { clicks++; };
    const outButton = new Button({ text: "Dehors", width: 200, onClick });
    const cutButton = new Button({ text: "Coupé", width: 200, onClick });
    const open = new HBox({ width: 60, children: [outButton] });
    const cut = new HBox({ width: 60, style: { overflow: "hidden", borderWidth: 2 }, children: [cutButton] });
    const ui = newUi(g, new Page({ align: "start", children: [open, cut] }));

    t.check("overflow: visible by default", !open.clipsOverflow && open.childClip() === null);
    t.check("overflow hidden: cuts", cut.clipsOverflow);
    t.equal("overflow hidden: its padding box", cut.childClip(),
            { x: cut.bounds.x + 2, y: cut.bounds.y + 2, width: 56, height: cut.bounds.height - 4 });
    t.check("overflow: not inherited", !cutButton.clipsOverflow);

    // a click out of each box, on its button
    const outsideX = open.bounds.x + 150;
    clickAt(ui, outsideX, center(outButton).y);
    t.equal("overflow visible: the part out of the box is clicked", clicks, 1);
    clickAt(ui, outsideX, center(cutButton).y);
    t.equal("overflow hidden: the part cut is not", clicks, 1);
    click(ui, cut);
    t.equal("overflow hidden: the part in the box is", clicks, 2);

    // drawn without error, its content cut
    ui.draw(g);
}

// ### Gauge #####################################################################

function testGauge(g) {
    // HTML's <meter> defaults, and its bounds
    const plain = new Gauge();
    t.equal("gauge: defaults", [plain.min, plain.max, plain.value, plain.low, plain.high, plain.optimum],
            [0, 1, 0, 0, 1, 0.5]);
    const bounded = new Gauge({ min: 10, max: 5, value: 20, low: -3, high: 50 });
    t.equal("gauge: bounds as HTML's", [bounded.max, bounded.value, bounded.low, bounded.high], [10, 10, 10, 10]);
    const high = new Gauge({ low: 0.6, high: 0.3 });
    t.equal("gauge: high at least low", high.high, 0.6);
    plain.value = 3;
    t.equal("gauge: value set, bounded", plain.value, 1);
    t.throws("gauge: unknown kind", () => new Gauge({ kind: /** @type {any} */ ("needle") }), "TypeError", "needle");
    t.throws("gauge: unknown orientation", () => new Gauge({ orientation: /** @type {any} */ ("up") }),
             "TypeError", "up");

    // the zones' colors, in a Ui (the theme's style)
    const middle = new Gauge({ low: 0.3, high: 0.7 });
    const highBest = new Gauge({ low: 0.3, high: 0.7, optimum: 0.9 });
    const lowBest = new Gauge({ low: 0.3, high: 0.7, optimum: 0.1 });
    const bar = new Gauge({ value: 0.5, text: "50 %" });
    const vertical = new Gauge({ orientation: "vertical", value: 1 });
    const dial = new Gauge({ kind: "dial", value: 0.75, text: "75" });
    const ui = newUi(g, new Page({ align: "start", children: [middle, highBest, lowBest, bar, vertical, dial] }));
    const theme = defaultTheme.Gauge.base;
    const zoneOf = (gauge, value) => {
        gauge.value = value;
        return gauge.zoneColor(gauge.resolvedStyle());
    };

    t.equal("zones, optimum between: in", zoneOf(middle, 0.5), theme.accent);
    t.equal("zones, optimum between: below", zoneOf(middle, 0.1), theme.warning);
    t.equal("zones, optimum between: above", zoneOf(middle, 0.9), theme.warning);
    t.equal("zones, optimum high: high", zoneOf(highBest, 0.8), theme.accent);
    t.equal("zones, optimum high: middle", zoneOf(highBest, 0.5), theme.warning);
    t.equal("zones, optimum high: low", zoneOf(highBest, 0.1), theme.danger);
    t.equal("zones, optimum low: low", zoneOf(lowBest, 0.1), theme.accent);
    t.equal("zones, optimum low: high", zoneOf(lowBest, 0.9), theme.danger);
    t.equal("zones, on low itself: the middle region", zoneOf(lowBest, 0.3), theme.warning);

    // the sizes: a bar's length and thickness (thicker for its text), a
    // vertical one, a dial
    t.equal("bar: size", [middle.bounds.width, middle.bounds.height], [200, theme.thickness]);
    t.check("bar with a text: as high as it", bar.bounds.height >= font.lineHeight);
    t.equal("vertical bar: size", [vertical.bounds.width, vertical.bounds.height], [theme.thickness, 200]);
    t.equal("dial: size", [dial.bounds.width, dial.bounds.height], [120, 120]);

    // drawn without error (empty, full, a dial)
    plain.value = 0;
    ui.draw(g);

    // the gradient fill: the stops from the zones, the best end in accent;
    // made once for a place, again when the value of a zone moves
    const filled = new Gauge({ kind: "dial", value: 0.8, low: 0.25, high: 0.6, optimum: 1,
                               style: { fill: "gradient" } });
    const fillUi = newUi(g, new Page({ align: "start", children: [filled] }));
    const fillStyle = filled.resolvedStyle();
    t.equal("gradient fill: stops, best high", filled.gradientStops(fillStyle),
            [[0, theme.danger], [0.425, theme.warning], [1, theme.accent]]);
    const area = filled.contentArea();
    const first = filled.gradientFill(fillStyle, area);
    t.check("gradient fill: kept while nothing changes", filled.gradientFill(fillStyle, area) === first);
    t.check("gradient fill: made again for another place",
            filled.gradientFill(fillStyle, { ...area, x: area.x + 1 }) !== first);
    fillUi.draw(g);
}

// ### The screen's display scale ################################################

function testPixelRatio(g) {
    // at 150 %: laid out in the interface's pixels (the window's over 1.5)
    let clicks = 0;
    const button = new Button({ text: "Échelle", onClick: () => { clicks++; } });
    const page = new Page({ align: "start", children: [button] });
    const ui = newUi(g, page, 1.5);
    t.near("150 %: the page, the window's width over 1.5", page.bounds.width, g.width / 1.5, 0.01);
    t.near("150 %: the page, the window's height over 1.5", page.bounds.height, g.height / 1.5, 0.01);

    // the mouse in the window's points: the interface's times 1.5
    const at = center(button);
    ui.mousemoved(at.x * 1.5, at.y * 1.5);
    t.near("150 %: the mouse in the interface's pixels", ui.mouseX, at.x, 0.01);
    t.check("150 %: the button hovered", button.states.hover);
    ui.mousepressed(at.x * 1.5, at.y * 1.5, LEFT);
    ui.mousereleased(at.x * 1.5, at.y * 1.5, LEFT);
    t.equal("150 %: clicked at its place in the window", clicks, 1);

    // a context menu at a window point: placed in the interface's pixels
    // (laid out at the next frame); drawn scaled, without error
    const menu = ui.popupMenu(300, 150, [{ text: "Un" }]);
    ui.draw(g);
    t.near("150 %: popupMenu at the window point over 1.5", menu.root.bounds.x, 200, 1);
}

// ### Gradients #################################################################

function testGradients(g) {
    // the graphics module's: the stops' checks; g.gradient wants a Gradient
    const linear = newLinearGradient(0, 0, 100, 0);
    linear.addColorStop(0, [1, 0, 0]);
    linear.addColorStop(1, [0, 0, 1, 0.5]);
    t.throws("addColorStop: offset out of 0..1", () => linear.addColorStop(1.5, [1, 1, 1]), "RangeError", "offset");
    t.throws("addColorStop: not a color", () => linear.addColorStop(0, /** @type {any} */ ([1, 1])), "TypeError",
             "3 or 4");
    t.throws("addColorStop: not an array", () => linear.addColorStop(0, /** @type {any} */ ("red")), "TypeError",
             "array");
    t.throws("g.gradient: not a Gradient", () => g.gradient(/** @type {any} */ ({})), "TypeError", "g.gradient");
    const radial = newRadialGradient(50, 50, 20);
    radial.addColorStop(0, [1, 1, 1]);
    const conic = newConicGradient(50, 50, 0);

    // shapes painted with each (a conic one without stops: transparent),
    // then a color again
    g.gradient(linear);
    g.rectangle(0, 0, 100, 10);
    g.gradient(radial);
    g.circle(50, 50, 20);
    g.gradient(conic);
    g.arc(50, 50, 20, 0, Math.PI, 4);
    g.color(1, 1, 1);
    g.rectangle(0, 0, 1, 1);
    t.check("shapes painted with gradients", true);

    // a style's gradient: a background spread over the component, made once
    // for its rectangle (the same description and place: the same gradient)
    const description = { gradient: "vertical", stops: [[0, [1, 1, 1]], [1, [0, 0, 0]]] };
    const button = new Button({ text: "Dégradé", style: { background: description } });
    const ui = newUi(g, new Page({ align: "start", children: [button] }));
    ui.draw(g);
    ui.draw(g);
    t.check("style gradient: drawn twice", button.resolvedStyle().background === description);
}

// ### The mouse on the controls #################################################

function testMouse(g) {
    let clicks = 0;
    const toggles = [];
    const values = [];
    let pressedAt = null;
    let drawnSize = null;

    const button = new Button({ text: "Clic", onClick: () => { clicks++; } });
    const checkbox = new Checkbox({ text: "Case", onChange: checked => { toggles.push(checked); } });
    const lever = new Switch({ text: "Interrupteur" });
    const slider = new Slider({ width: 220, min: 0, max: 10, step: 1, onChange: value => { values.push(value); } });
    const canvas = new Canvas({
        width: 100,
        height: 80,
        onPress: (x, y) => { pressedAt = [x, y]; },
        onDraw: (_, width, height) => { drawnSize = [width, height]; },
    });
    const ui = newUi(g, new Page({ align: "start", children: [button, checkbox, lever, slider, canvas] }));
    const empty = emptyPoint(g);

    // a click; released elsewhere: none; disabled: none
    click(ui, button);
    t.equal("click", clicks, 1);
    const at = center(button);
    ui.mousepressed(at.x, at.y, LEFT);
    ui.mousereleased(empty.x, empty.y, LEFT);
    t.equal("released outside: no click", clicks, 1);
    button.enabled = false;
    t.equal("disabled: press not used", ui.mousepressed(at.x, at.y, LEFT), false);
    ui.mousereleased(at.x, at.y, LEFT);
    t.equal("disabled: no click", clicks, 1);

    // the toggles: the mouse, then Enter and Space with the focus
    click(ui, checkbox);
    t.equal("checkbox clicked", checkbox.checked, true);
    t.check("checkbox focused by the press", ui.focused === checkbox);
    ui.keypressed("return");
    ui.keypressed("space");
    t.equal("checkbox: onChange", toggles, [true, false, true]);
    click(ui, lever);
    t.equal("switch clicked", lever.checked, true);

    // the slider: pressed at 30 % of its rail, dragged to its end, the keys
    const rail = slider.railEnds();
    const middle = center(slider).y;
    ui.mousepressed(rail.from + 0.3 * (rail.to - rail.from), middle, LEFT);
    t.equal("slider: pressed on a step", slider.value, 3);
    ui.mousemoved(rail.to + 50, middle);
    ui.mousereleased(rail.to + 50, middle, LEFT);
    t.equal("slider: dragged past its end", slider.value, 10);
    ui.keypressed("left");
    t.equal("slider: left, a step", slider.value, 9);
    ui.keypressed("home");
    ui.keypressed("end");
    t.equal("slider: onChange", values, [3, 10, 9, 0, 10]);

    // the canvas: its own coordinates
    const origin = canvas.bounds;
    clickAt(ui, origin.x + 10, origin.y + 20);
    t.equal("canvas: press in its coordinates", pressedAt, [10, 20]);
    ui.draw(g);
    t.equal("canvas: drawn at its size", drawnSize, [100, 80]);
}

// ### Knob ######################################################################

function testKnob(g) {
    const values = [];
    const knob = new Knob({ min: 0, max: 100, step: 1, value: 50, format: value => `${value} %`,
                            onChange: value => { values.push(value); } });
    const plain = new Knob();
    const ui = newUi(g, new Page({ align: "start", children: [knob, plain] }));

    // its size: the dial, its text under it (none without a format)
    t.equal("knob: default size", [plain.bounds.width, plain.bounds.height], [48, 48]);
    t.equal("knob: text under the dial", knob.bounds.height, 48 + 4 + font.lineHeight);
    t.equal("knob: its text", knob.valueText(), "50 %");
    t.equal("knob: default value: the value given", knob.defaultValue, 50);

    // a vertical drag: up 40 px of 200 for the range: +20; down from the
    // start: -20; released
    const at = center(knob);
    ui.mousepressed(at.x, at.y, LEFT);
    ui.mousemoved(at.x, at.y - 40);
    t.equal("knob: dragged up", knob.value, 70);
    ui.mousemoved(at.x + 30, at.y + 40);
    t.equal("knob: dragged down (across does nothing)", knob.value, 30);
    ui.mousereleased(at.x, at.y + 40, LEFT);
    t.check("knob: focused by the press", ui.focused === knob);

    // the wheel over it, the keys
    ui.mousemoved(at.x, at.y);
    t.equal("knob: the wheel is its own", ui.wheelmoved(0, 1), true);
    t.equal("knob: a notch up, a step", knob.value, 31);
    ui.keypressed("up");
    ui.keypressed("pagedown");
    t.equal("knob: up a step, page down ten", knob.value, 22);
    ui.keypressed("home");
    t.equal("knob: home", knob.value, 0);
    ui.keypressed("end");
    t.equal("knob: end", knob.value, 100);

    // a double click (away from the last press): its default value
    clickAt(ui, at.x + 10, at.y);
    clickAt(ui, at.x + 10, at.y);
    t.equal("knob: double click, default value", knob.value, 50);
    t.equal("knob: onChange", values, [70, 30, 31, 32, 22, 0, 100, 50]);

    // set by the program: fitted, onChange not called
    knob.value = 150;
    t.equal("knob: value set, within max", knob.value, 100);
    knob.value = 12.4;
    t.equal("knob: value set, on a step", knob.value, 12);
    t.equal("knob: no onChange when set", values.length, 8);

    // disabled: the mouse not used
    knob.enabled = false;
    t.equal("knob: disabled, press not used", ui.mousepressed(at.x, at.y, LEFT), false);
    ui.mousereleased(at.x, at.y, LEFT);
    ui.draw(g);
}

// ### The focus #################################################################

function testFocus(g) {
    let bClicks = 0;
    const a = new Button({ text: "A" });
    const field = new TextField();
    const disabled = new Checkbox({ text: "Inactive", enabled: false });
    const b = new Button({ text: "B", onClick: () => { bClicks++; } });
    const hidden = new Button({ text: "Cachée", visible: false });
    const ui = newUi(g, new Page({ align: "start", children: [a, new Label({ text: "Texte" }), field, disabled, b, hidden] }));
    const names = new Map([[a, "A"], [field, "champ"], [b, "B"]]);

    // Tab: in the order of the tree, the disabled and hidden ones skipped, round
    const order = [];
    for (let i = 0; i < 4; i++) {
        t.check(`Tab ${i + 1} used`, ui.keypressed("tab"));
        order.push(names.get(ui.focused) ?? "?");
    }
    t.equal("Tab order", order, ["A", "champ", "B", "A"]);

    // backwards (Shift+Tab does this)
    ui.moveFocus(true);
    t.check("backwards from the first: the last", ui.focused === b);

    // Enter presses the focused button
    t.equal("Enter on a button: used", ui.keypressed("return"), true);
    t.equal("Enter on a button: clicked", bClicks, 1);

    // a press on nothing drops the focus
    const empty = emptyPoint(g);
    ui.mousepressed(empty.x, empty.y, LEFT);
    ui.mousereleased(empty.x, empty.y, LEFT);
    t.check("press on nothing: no focus", ui.focused === null);
    t.equal("a key without focus: not used", ui.keypressed("return"), false);
}

// ### List ######################################################################

function testList(g) {
    const items = Array.from({ length: 20 }, (_, i) => `Ligne ${i + 1}`);
    const selects = [];
    let activated = -1;
    const list = new List({
        items,
        width: 200,
        height: 120,
        onSelect: index => { selects.push(index); },
        onActivate: index => { activated = index; },
    });
    const ui = newUi(g, new Page({ align: "start", children: [list] }));
    const lineHeight = list.lineHeight();
    const inside = list.inside();
    const linesSeen = Math.floor(inside.height / lineHeight);
    const lastScroll = items.length * lineHeight - inside.height;

    // a press selects the line under it at once
    ui.mousepressed(inside.x + 20, inside.y + 2.5 * lineHeight, LEFT);
    t.equal("press: line selected", list.selected, 2);
    ui.mousereleased(inside.x + 20, inside.y + 2.5 * lineHeight, LEFT);
    t.check("press: focused", ui.focused === list);

    // the keys
    ui.keypressed("down");
    t.equal("down", list.selected, 3);
    ui.keypressed("pagedown");
    t.equal("page down", list.selected, 3 + linesSeen);
    ui.keypressed("end");
    t.equal("end", list.selected, 19);
    t.equal("end: scrolled to the last line", list.scroll, lastScroll);
    ui.keypressed("home");
    t.equal("home", list.selected, 0);
    t.equal("home: scrolled to the top", list.scroll, 0);
    ui.keypressed("up");
    t.equal("up at the first: stays", list.selected, 0);
    ui.keypressed("return");
    t.equal("Enter: activated", activated, 0);
    t.equal("onSelect", selects, [2, 3, 3 + linesSeen, 19, 0]);

    // the wheel
    const at = center(list);
    ui.mousemoved(at.x, at.y);
    t.equal("wheel down: used", ui.wheelmoved(0, -1), true);
    t.equal("wheel down: scrolled", list.scroll, 40);
    ui.wheelmoved(0, 1);
    t.equal("wheel up: back", list.scroll, 0);

    // the lines styled by state as the web's: the one under the mouse
    // "hover", the selected one "selected" (the theme's ListRow), the others
    // plain; no line hovered once the mouse left
    t.equal("the line under the mouse", list.hoveredLine(), list.lineAt(at.y));
    const rowTheme = defaultTheme.ListRow;
    const listStyle = list.resolvedStyle();
    const rowStyles = new Map();
    const plain = list.rowStyle({ hover: false, selected: false, disabled: false }, listStyle, rowStyles);
    const hovered = list.rowStyle({ hover: true, selected: false, disabled: false }, listStyle, rowStyles);
    const selected = list.rowStyle({ hover: true, selected: true, disabled: false }, listStyle, rowStyles);
    t.check("line: no background", plain.background === null);
    t.equal("line: the list's text color", plain.textColor, listStyle.textColor);
    t.equal("line hovered", hovered.background, rowTheme.hover.background);
    t.equal("line selected, over hovered", selected.background, rowTheme.selected.background);
    t.equal("line selected: its text color", selected.textColor, rowTheme.selected.textColor);
    ui.mousemoved(0, 0);
    t.equal("the mouse left: no line hovered", list.hoveredLine(), -1);
    ui.mousemoved(at.x, at.y);

    // a drag scrolls it (the release starts a glide; no frame follows)
    ui.mousepressed(at.x, at.y, LEFT);
    ui.mousemoved(at.x, at.y - 30);
    t.equal("drag: follows the mouse", list.scroll, 30);
    ui.mousereleased(at.x, at.y - 30, LEFT);

    // fewer items: the selection kept within them
    list.selected = 5;
    list.items = ["un", "deux"];
    t.equal("fewer items: selection bounded", list.selected, 1);
}

// ### TextField #################################################################

function testTextField(g) {
    let changes = 0;
    let submitted = null;
    const field = new TextField({
        width: 300,
        onChange: () => { changes++; },
        onSubmit: text => { submitted = text; },
    });
    const short = new TextField({ maxLength: 5 });
    const ui = newUi(g, new Page({ align: "start", children: [field, short] }));

    // typing
    ui.setFocus(field);
    t.equal("text typed: used", ui.textinput("Bonjour monde"), true);
    t.equal("text typed", field.text, "Bonjour monde");
    t.equal("onChange", changes, 1);
    t.equal("keys used while a field has the focus", ui.keypressed("a"), true);

    // the selection replaced by what is typed
    field.select(0, 7);
    t.equal("selectedText", field.selectedText, "Bonjour");
    ui.textinput("Salut");
    t.equal("selection replaced", field.text, "Salut monde");

    // Delete, Backspace, the arrows
    ui.keypressed("home");
    ui.keypressed("delete");
    t.equal("Delete at the start", field.text, "alut monde");
    ui.keypressed("end");
    ui.keypressed("backspace");
    t.equal("Backspace at the end", field.text, "alut mond");
    field.select(2, 4);
    ui.keypressed("left");
    t.equal("left: the selection collapses", field.selectedText, "");
    ui.textinput("X");
    t.equal("left: caret at the selection's start", field.text, "alXut mond");
    ui.keypressed("right");
    ui.keypressed("right");
    ui.textinput("!");
    t.equal("right twice", field.text, "alXut! mond");

    // the mouse: a double click selects a word, a drag selects
    ui.draw(g);
    const area = field.contentArea();
    const y = center(field).y;
    const inWord = area.x + font.width("alXut! mo");
    clickAt(ui, inWord, y);
    clickAt(ui, inWord, y);
    t.equal("double click: the word", field.selectedText, "mond");
    ui.mousepressed(area.x, y, LEFT);
    ui.mousemoved(area.x + font.width("alXut"), y);
    ui.mousereleased(area.x + font.width("alXut"), y, LEFT);
    t.equal("drag: selected", field.selectedText, "alXut");

    // Enter
    ui.keypressed("return");
    t.equal("Enter: onSubmit", submitted, "alXut! mond");

    // maxLength
    ui.setFocus(short);
    ui.textinput("abcdefg");
    t.equal("maxLength", short.text, "abcde");
}

// ### Layers ####################################################################

function testDropdown(g) {
    const chosen = [];
    let afterClicks = 0;
    const dropdown = new Dropdown({
        items: ["Un", "Deux", "Trois"],
        placeholder: "Choisir",
        onSelect: (_, item) => { chosen.push(item); },
    });
    const after = new Button({ text: "Après", onClick: () => { afterClicks++; } });
    const ui = newUi(g, new Page({ align: "start", children: [new HBox({ align: "start", children: [dropdown, after] })] }));

    // Down without a choice opens the list, which gets the keys
    ui.setFocus(dropdown);
    ui.keypressed("down");
    const popup = ui.focused;
    t.check("opened: its list has the focus", popup !== dropdown && popup !== null);
    t.equal("opened: its items", popup?.items, ["Un", "Deux", "Trois"]);
    ui.keypressed("down");
    ui.keypressed("return");
    t.equal("Enter in the list: chosen", dropdown.selected, 0);
    t.check("closed: the focus back", ui.focused === dropdown);

    // Up / Down while closed
    ui.keypressed("down");
    t.equal("down while closed", dropdown.selected, 1);
    ui.keypressed("up");
    t.equal("up while closed", dropdown.selected, 0);

    // a click on a line of the list
    dropdown.open();
    ui.draw(g);
    const list = ui.focused;
    const inside = list.inside();
    clickAt(ui, inside.x + 10, inside.y + 2.5 * list.lineHeight());
    t.equal("click in the list: chosen", dropdown.selected, 2);
    t.check("click in the list: closed", ui.focused === dropdown);

    // a press outside closes it and goes no further
    dropdown.open();
    ui.draw(g);
    const afterAt = center(after);
    t.equal("press outside: used", ui.mousepressed(afterAt.x, afterAt.y, LEFT), true);
    ui.mousereleased(afterAt.x, afterAt.y, LEFT);
    t.check("press outside: closed", ui.focused === dropdown);
    t.equal("press outside: the button under it not clicked", afterClicks, 0);

    // Escape closes it
    dropdown.open();
    t.equal("Escape: used", ui.keypressed("escape"), true);
    t.check("Escape: closed", ui.focused === dropdown);
    t.equal("onSelect", chosen, ["Un", "Deux", "Un", "Trois"]);

    // the mouse opens it at the click, not the press (a ScrollView may take
    // the press over)
    const dropdownAt = center(dropdown);
    ui.mousepressed(dropdownAt.x, dropdownAt.y, LEFT);
    t.check("press on it: not opened yet", ui.focused === dropdown);
    ui.mousereleased(dropdownAt.x, dropdownAt.y, LEFT);
    t.check("click on it: opened", ui.focused !== dropdown && ui.focused !== null);
    ui.keypressed("escape");
}

function testMenu(g) {
    const calls = [];
    const items = [
        { text: "Un", onClick: () => calls.push("Un") },
        { text: "Inactif", enabled: false, onClick: () => calls.push("Inactif") },
        { text: "Trois", onClick: () => calls.push("Trois") },
    ];
    const ui = newUi(g, new Page({ align: "start", children: [new Label({ text: "Page" })] }));

    // the keys: the focus on the first item, Down skips the disabled one
    let layer = ui.popupMenu(20, 20, items);
    t.equal("menu: first item focused", ui.focused?.text, "Un");
    ui.keypressed("down");
    t.equal("menu: down skips the disabled", ui.focused?.text, "Trois");
    ui.keypressed("return");
    t.equal("menu: Enter", calls, ["Trois"]);
    t.check("menu: closed", layer.root.ui === null);

    // the mouse: an item, the disabled one (nothing, stays open)
    layer = ui.popupMenu(20, 20, items);
    ui.draw(g);
    click(ui, layer.root.children[0]);
    t.equal("menu: click", calls, ["Trois", "Un"]);
    layer = ui.popupMenu(20, 20, items);
    ui.draw(g);
    click(ui, layer.root.children[1]);
    t.equal("menu: click on the disabled one", calls, ["Trois", "Un"]);
    t.check("menu: still open", layer.root.ui === ui);
    t.equal("menu: the focus kept", ui.focused?.text, "Un");

    // a press in its padding: used (the game must not act on it), focus kept
    const edge = layer.root.bounds;
    t.equal("menu: press in its padding used", ui.mousepressed(edge.x + 1, edge.y + 1, LEFT), true);
    ui.mousereleased(edge.x + 1, edge.y + 1, LEFT);
    t.equal("menu: press in its padding, focus kept", ui.focused?.text, "Un");
    ui.keypressed("escape");
    t.check("menu: Escape closes", layer.root.ui === null);
}

function testDialog(g) {
    let underClicks = 0;
    const calls = [];
    const under = new Button({ text: "Dessous", onClick: () => { underClicks++; } });
    const ui = newUi(g, new Page({ align: "start", children: [under] }));

    // a modal dialog: focus on its last button; the page under it blocked
    ui.setFocus(under);
    ui.dialog({
        title: "Titre",
        content: "Message",
        buttons: [
            { text: "Annuler", onClick: () => { calls.push("annuler"); } },
            { text: "Garder", onClick: () => { calls.push("garder"); return false; } },
        ],
    });
    t.equal("dialog: last button focused", ui.focused?.text, "Garder");
    t.equal("dialog: any key used", ui.keypressed("x"), true);

    // a button that returns false keeps it open; Tab stays in it
    ui.keypressed("return");
    t.equal("dialog: onClick", calls, ["garder"]);
    t.equal("dialog: kept open", ui.focused?.text, "Garder");
    ui.keypressed("tab");
    t.equal("dialog: Tab within it", ui.focused?.text, "Annuler");

    // the page under it gets no press, which keeps the focus in the dialog
    ui.draw(g);
    const underAt = center(under);
    t.equal("dialog: press on the page used", ui.mousepressed(underAt.x, underAt.y, LEFT), true);
    ui.mousereleased(underAt.x, underAt.y, LEFT);
    t.equal("dialog: page not clicked", underClicks, 0);
    t.equal("dialog: focus kept after the press", ui.focused?.text, "Annuler");
    ui.keypressed("return");
    t.equal("dialog: the other button", calls, ["garder", "annuler"]);
    t.check("dialog: closed, focus back", ui.focused === under);

    // confirm: Escape says no, the mouse on "Oui" says yes
    const answers = [];
    const options = { onYes: () => answers.push("oui"), onNo: () => answers.push("non") };
    ui.confirm("Sûr ?", options);
    ui.keypressed("escape");
    const short = ui.confirm("Sûr ?", options);
    ui.draw(g);
    t.equal("confirm: a short message, the theme's least width", short.root.bounds.width,
            defaultTheme.Dialog.base.minWidth);
    click(ui, ui.focused);
    t.equal("confirm: Escape then Oui", answers, ["non", "oui"]);
}

// ### Containers ################################################################

function testScrollView(g) {
    // buttons: the focus scrolls to show them
    let clicks = 0;
    const onClick = () => { clicks++; };
    const rows = Array.from({ length: 10 }, (_, i) => new Button({ text: `Ligne ${i + 1}`, height: 40, onClick }));
    const view = new ScrollView({ width: 200, height: 100, content: new VBox({ gap: 10, children: rows }) });
    const ui = newUi(g, new Page({ align: "start", children: [view] }));
    const bottom = 10 * 40 + 9 * 10 - 100;

    const at = center(view);
    ui.mousemoved(at.x, at.y);
    t.equal("wheel: used", ui.wheelmoved(0, -1), true);
    t.equal("wheel: scrolled", view.scrollY, 40);
    view.scrollTo(0, 1000);
    t.equal("scrollTo: bounded", view.scrollY, bottom);
    ui.setFocus(rows[0]);
    t.equal("focus on the first: top", view.scrollY, 0);
    t.equal("focus on the first: seen", rows[0].bounds.y, view.bounds.y);
    ui.setFocus(rows[9]);
    t.equal("focus on the last: bottom", view.scrollY, bottom);
    ui.keypressed("tab");
    t.equal("Tab round to the first: top", view.scrollY, 0);

    // a drag that starts on a button: taken over by the view past 4 px, the
    // button not clicked, the focus back where it was (the first row, not
    // shown again: the view stays where the drag put it)
    const second = center(rows[1]);
    ui.mousepressed(second.x, second.y, LEFT);
    t.check("press on a button in it: active", rows[1].states.active);
    t.check("press on a button in it: focused", ui.focused === rows[1]);
    ui.mousemoved(second.x, second.y - 3);
    t.equal("moved 3 px: not scrolled", view.scrollY, 0);
    ui.mousemoved(second.x, second.y - 30);
    t.check("dragged: the button not active any more", !rows[1].states.active);
    t.equal("dragged: scrolled", view.scrollY, 30);
    t.check("dragged: the focus back where it was", ui.focused === rows[0]);
    ui.mousereleased(second.x, second.y - 30, LEFT);
    t.equal("dragged: no click", clicks, 0);

    // a click on a button still clicks
    view.drag.stop();
    click(ui, rows[1]);
    t.equal("click on a button in it", clicks, 1);

    // a press that stops a glide goes to the view, not to the button
    view.drag.velocityY = 500;
    const pressedAt = center(rows[1]);
    ui.mousepressed(pressedAt.x, pressedAt.y, LEFT);
    t.check("press stopping a glide: to the view", ui.captured === view && !view.gliding);
    ui.mousereleased(pressedAt.x, pressedAt.y, LEFT);
    t.equal("press stopping a glide: no click", clicks, 1);

    // a slider in it keeps its drag
    const slider = new Slider({ width: 220, min: 0, max: 10 });
    const sliderView = new ScrollView({ width: 300, height: 100,
                                        content: new VBox({ children: [slider, block(10, 300)] }) });
    const sliderUi = newUi(g, new Page({ align: "start", children: [sliderView] }));
    const rail = slider.railEnds();
    const railY = center(slider).y;
    sliderUi.mousepressed(rail.from, railY, LEFT);
    sliderUi.mousemoved(rail.to, railY + 20);
    t.check("slider in a view: keeps its drag", sliderUi.captured === slider);
    t.equal("slider in a view: dragged", slider.value, 10);
    t.equal("slider in a view: not scrolled", sliderView.scrollY, 0);
    sliderUi.mousereleased(rail.to, railY + 20, LEFT);

    // plain content: dragged; its indicator flashed when the page is shown
    const blocks = Array.from({ length: 10 }, () => block(10, 50));
    const plain = new ScrollView({ width: 200, height: 100, content: new VBox({ gap: 0, children: blocks }) });
    const plainUi = newUi(g, new Page({ align: "start", children: [plain] }));
    t.equal("indicator: flashed when the page is shown", plain.indicator.opacity(), 1);
    const plainAt = center(plain);
    plainUi.mousepressed(plainAt.x, plainAt.y, LEFT);
    plainUi.mousemoved(plainAt.x, plainAt.y - 30);
    t.equal("drag: follows the mouse", plain.scrollY, 30);
    plainUi.mousereleased(plainAt.x, plainAt.y - 30, LEFT);
    plain.scrollTo(0, 0);

    // the indicator: an indicator only (a press on it drags the content),
    // shown again when the content scrolls
    const bar = plain.bars().y;
    const barX = plain.bounds.x + plain.bounds.width - 4;
    plainUi.mousepressed(barX, bar.at + 10, LEFT);
    plainUi.mousemoved(barX, bar.at + 50);
    plainUi.mousereleased(barX, bar.at + 50, LEFT);
    t.equal("indicator: not grabbed", plain.scrollY, 0);
    plain.drag.stop();
    plain.indicator.shownAt = -Infinity;
    t.equal("indicator: faded long ago", plain.indicator.opacity(), 0);
    plain.scrollTo(0, 50);
    t.equal("indicator: shown by a scroll", plain.indicator.opacity(), 1);
}

function testTabs(g) {
    const changes = [];
    const inFirst = new Button({ text: "Dans 1" });
    const first = new VBox({ children: [inFirst] });
    const second = new VBox({ children: [new Button({ text: "Dans 2" })] });
    const third = new VBox({ children: [new Label({ text: "Trois" })] });
    const tabs = new Tabs({
        width: 400,
        height: 200,
        tabs: [{ title: "Un", content: first }, { title: "Deux", content: second }, { title: "Trois", content: third }],
        onChange: index => { changes.push(index); },
    });
    const ui = newUi(g, new Page({ align: "start", children: [tabs] }));

    t.equal("first shown", [first.visible, second.visible, third.visible], [true, false, false]);

    // the keyboard: Tab to the first tab, the arrows
    ui.keypressed("tab");
    t.equal("Tab: the first tab", ui.focused?.text, "Un");
    ui.keypressed("right");
    t.equal("right: the next tab", tabs.selected, 1);
    t.equal("right: its content shown", [first.visible, second.visible, third.visible], [false, true, false]);
    t.equal("right: the focus follows", ui.focused?.text, "Deux");

    // the mouse on a tab
    ui.draw(g);
    const header = tabs.children[0];
    click(ui, header.children[2]);
    t.equal("click on a tab", tabs.selected, 2);

    // set by the program: onChange not told
    tabs.selected = 0;
    t.equal("onChange", changes, [1, 2]);
    t.equal("set by the program", tabs.selected, 0);
}

// ### Pages #####################################################################

function testPages(g) {
    const first = new Button({ text: "Premier" });
    const pageOne = new Page({ children: [first] });
    const pageTwo = new Page({ children: [new Button({ text: "Second" })] });
    const ui = newUi(g, pageOne);

    ui.setFocus(first);
    ui.push(pageTwo);
    t.check("push: shown", ui.page === pageTwo);
    t.check("push: the focus left", ui.focused === null);
    ui.pop();
    t.check("pop: back", ui.page === pageOne);
    ui.pop();
    t.check("pop of the last: stays", ui.page === pageOne);

    // leaving a page closes its layers
    const dialog = ui.dialog({ content: "Message" });
    ui.push(pageTwo);
    t.check("push: the dialog closed", dialog.root.ui === null);
    ui.show(pageOne);
    t.check("show: alone", ui.page === pageOne);
    ui.pop();
    t.check("show then pop: stays", ui.page === pageOne);
}

// ### The program ###############################################################

export function load() {
    font = newFont(fontFile, 16);
}

export function draw(g) {
    if (finished) {
        return;
    }

    finished = true;
    g.clear(0.09, 0.1, 0.13);
    testFlex(g);
    testGrid(g);
    testStyles(g);
    testCursor(g);
    testOverflow(g);
    testGauge(g);
    testKnob(g);
    testGradients(g);
    testPixelRatio(g);
    testMouse(g);
    testFocus(g);
    testList(g);
    testTextField(g);
    testDropdown(g);
    testMenu(g);
    testDialog(g);
    testScrollView(g);
    testTabs(g);
    testPages(g);
    t.done();
}
