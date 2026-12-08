/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Prisme, a demo of qjsfx (user, 2026-12-08: a gallery of shaders, "des
// trucs amusants"): six effects, each a shader of the program in its own
// .wgsl file (src/shaders), drawn over the whole window with g.shader():
// caustics, ray tracing, a lava lamp, an aurora, a kaleidoscope of the
// banner, a synthwave landscape on an old screen. A panel of stdlib/ui
// chooses the effect and sets its sliders; the mouse plays with it (a
// click, a drag, the pointer). Escape shows or hides the panel.
//
// Every shader reads the same params (16 numbers here):
//   params[0]  time (s), mouse x, mouse y (pixels), mouse down (0 / 1)
//   params[1]  the last click x, y (pixels), seconds since it
//   params[2]  the camera's turn and height (radians: ray tracing)
//   params[3]  the four sliders of the effect
// The first argument of the program, a number, chooses the effect at start
// (qjsfx-run prisme.qjspkg 3: for captures).
import { newFont, newImage, newShader } from "qjsfx/graphics";
import { Ui, Page, VBox, Label, Button, Slider, List } from "stdlib/ui";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };
import bannerFile from "./images/banner.png" with { type: "bytes" };
import causticsCode from "./shaders/caustics.wgsl" with { type: "text" };
import raytraceCode from "./shaders/raytrace.wgsl" with { type: "text" };
import lavaCode from "./shaders/lava.wgsl" with { type: "text" };
import auroraCode from "./shaders/aurora.wgsl" with { type: "text" };
import kaleidoscopeCode from "./shaders/kaleidoscope.wgsl" with { type: "text" };
import synthwaveCode from "./shaders/synthwave.wgsl" with { type: "text" };

// The effects: their name, their WGSL, what the mouse does, their sliders
// (four at most: params[3]); 'image' true: drawn over the banner (its
// texel()), 'camera' true: a drag turns the camera.
const EFFECTS = [
    {
        name: "Caustiques",
        code: causticsCode,
        help: "Clic : une onde",
        sliders: [
            { name: "Profondeur", min: 0.3, max: 2, step: 0.05, value: 1 },
            { name: "Irisation", min: 0, max: 0.2, step: 0.01, value: 0.08 },
            { name: "Houle", min: 0, max: 1.5, step: 0.05, value: 0.5 },
            { name: "Lumière", min: 0.2, max: 2, step: 0.05, value: 1 },
        ],
    },
    {
        name: "Ray tracing",
        code: raytraceCode,
        help: "Glisser : tourner autour",
        camera: true,
        sliders: [
            { name: "Rebonds", min: 0, max: 2, step: 0.05, value: 1 },
            { name: "Brillance", min: 0, max: 0.9, step: 0.05, value: 0.35 },
            { name: "Hauteur du soleil", min: 0.2, max: 2, step: 0.05, value: 1 },
        ],
    },
    {
        name: "Lampe à lave",
        code: lavaCode,
        help: "La souris est une bulle chaude",
        sliders: [
            { name: "Vitesse", min: 0.2, max: 4, step: 0.1, value: 1 },
            { name: "Taille", min: 0.5, max: 2.5, step: 0.05, value: 1.05 },
            { name: "Lueur", min: 0, max: 2, step: 0.05, value: 0.6 },
            { name: "Couleurs", min: 0, max: 3, step: 1, value: 0 },
        ],
    },
    {
        name: "Aurore",
        code: auroraCode,
        help: "Une nuit au bord d'un lac",
        sliders: [
            { name: "Vitesse", min: 0.1, max: 4, step: 0.1, value: 1 },
            { name: "Éclat", min: 0.3, max: 2, step: 0.05, value: 1 },
            { name: "Couleurs", min: 0, max: 1, step: 0.05, value: 0.3 },
            { name: "Horizon", min: 0.1, max: 0.5, step: 0.01, value: 0.3 },
        ],
    },
    {
        name: "Kaléidoscope",
        code: kaleidoscopeCode,
        help: "La souris déplace l'image · Clic : une onde",
        image: true,
        sliders: [
            { name: "Miroirs", min: 3, max: 16, step: 1, value: 8 },
            { name: "Vitesse", min: 0, max: 3, step: 0.1, value: 1 },
            { name: "Zoom", min: 0.3, max: 3, step: 0.05, value: 1 },
            { name: "Couleurs", min: 0, max: 1, step: 0.05, value: 0.3 },
        ],
    },
    {
        name: "Synthwave",
        code: synthwaveCode,
        help: "Un vieil écran, des années 80",
        sliders: [
            { name: "Vitesse", min: 0, max: 3, step: 0.1, value: 1 },
            { name: "Courbure", min: 0, max: 2, step: 0.05, value: 1 },
            { name: "Lignes de balayage", min: 0, max: 1, step: 0.05, value: 0.6 },
            { name: "Couleurs décalées", min: 0, max: 3, step: 0.1, value: 1 },
        ],
    },
];

// How much a drag turns the camera (radians a pixel), its height's bounds.
const TURN_PER_PIXEL = 0.008;
const LOWEST_CAMERA = 0.05;
const HIGHEST_CAMERA = 1.3;

let ui;
let titleFont;
let banner;
let current = 0;
let panelShown = true;

// The shaders by effect (null: did not compile), the errors to show.
const shaders = [];
const errors = [];

// What the shaders read: the time, the mouse, the last click, the camera.
const params = new Float32Array(16);
const state = {
    time: 0,
    mouseX: 0,
    mouseY: 0,
    mouseDown: false,
    clickX: -1000,
    clickY: -1000,
    clickTime: -100,
    turn: 0.6,
    height: 0.35,
};

// ### Effects ######################################################################

/**
 * The shaders of the effects, compiled; a shader that does not compile is
 * null, its message kept to be shown.
 */
function compileShaders() {
    for (const effect of EFFECTS) {
        try {
            shaders.push(newShader(effect.code));
            errors.push(null);
        } catch (error) {
            shaders.push(null);
            errors.push(String(/** @type {Error} */ (error).message));
        }
    }
}

/**
 * The effect 'index' from now: its panel.
 */
function choose(index) {
    current = index;
    ui.show(panelPage());
}

/**
 * The params of this frame for the current effect.
 */
function fillParams() {
    const sliders = EFFECTS[current].sliders;
    params[0] = state.time;
    params[1] = state.mouseX;
    params[2] = state.mouseY;
    params[3] = state.mouseDown ? 1 : 0;
    params[4] = state.clickX;
    params[5] = state.clickY;
    params[6] = state.time - state.clickTime;
    params[8] = state.turn;
    params[9] = state.height;

    for (let i = 0; i < 4; i++) {
        params[12 + i] = i < sliders.length ? sliders[i].value : 0;
    }
}

// ### Panel ########################################################################

/**
 * The style of the panel: the theme's background, translucent, round.
 */
function panelStyle() {
    const [red, green, blue] = ui.background ?? [0.1, 0.1, 0.12];
    /** @type {import("stdlib/ui").Color} */
    const background = [red, green, blue, 0.8];
    return { background, radius: 14, paddingX: 20, paddingY: 16 };
}

/**
 * A slider of the effect under its label showing its value.
 */
function sliderOf(setting) {
    const format = value => `${setting.name} : ${Number(value.toFixed(2))}`;
    const label = new Label({ text: format(setting.value) });
    const slider = new Slider({
        min: setting.min,
        max: setting.max,
        step: setting.step,
        value: setting.value,
        onChange: value => {
            setting.value = value;
            label.text = format(value);
        },
    });
    return [label, slider];
}

/**
 * The page: a panel at the top left (the effects, the help, the sliders of
 * the one chosen, its error if its shader did not compile); or, hidden, a
 * button to show it.
 */
function panelPage() {
    const pageStyle = { paddingX: 16, paddingY: 16 };
    if (!panelShown) {
        return new Page({
            align: "start",
            justify: "start",
            style: pageStyle,
            children: [new Button({ text: "Prisme", onClick: toggle })],
        });
    }

    const effect = EFFECTS[current];
    const children = [
        new Label({ text: "Prisme", alignSelf: "center", style: { font: titleFont } }),
        new Label({ text: "Des shaders WGSL pour qjsfx", alignSelf: "center" }),
        new List({ items: EFFECTS.map(entry => entry.name), selected: current, height: 170, onSelect: choose }),
        new Label({ text: effect.help, alignSelf: "center", style: { paddingY: 4 } }),
        ...effect.sliders.flatMap(sliderOf),
    ];

    if (errors[current] !== null) {
        children.push(new Label({ text: errors[current].split("\n")[0], style: { textColor: [1, 0.4, 0.4] } }));
    }

    children.push(new Button({ text: "Masquer (Échap)", onClick: toggle }));
    const panel = new VBox({ width: 300, gap: 6, align: "stretch", style: panelStyle(), children });
    return new Page({ align: "start", justify: "start", style: pageStyle, children: [panel] });
}

/**
 * Shows or hides the panel.
 */
function toggle() {
    panelShown = !panelShown;
    ui.show(panelPage());
}

// ### Callbacks ####################################################################

export function load() {
    titleFont = newFont(boldFile, 24);
    ui = new Ui({ font: newFont(regularFile, 16), titleFont: newFont(boldFile, 20) });
    banner = newImage(bannerFile);
    compileShaders();

    // the effect of the command line, if any
    const asked = Number(process.argv[2]);
    const isEffect = Number.isInteger(asked) && asked >= 0 && asked < EFFECTS.length;
    current = isEffect ? asked : 0;
    ui.show(panelPage());
}

export function update(dt) {
    state.time += dt;
}

export function draw(g) {
    const effect = EFFECTS[current];
    const shader = shaders[current];

    // the effect over the whole window: the banner, covering it, or a
    // rectangle; nothing but a dark background if its shader did not compile
    g.clear(0.05, 0.05, 0.08);
    if (shader !== null) {
        fillParams();
        g.shader(shader, params);
        if (effect.image) {
            const cover = Math.max(g.width / banner.width, g.height / banner.height);
            g.draw(banner, g.width / 2, g.height / 2, 0, cover);
        } else {
            g.rectangle(0, 0, g.width, g.height);
        }

        g.shader(null);
    }

    ui.draw(g);
}

export function mousemoved(x, y) {
    // a drag of the ray tracing turns its camera
    const dx = x - state.mouseX;
    const dy = y - state.mouseY;
    const dragsCamera = state.mouseDown && EFFECTS[current].camera === true;
    if (dragsCamera) {
        state.turn -= dx * TURN_PER_PIXEL;
        state.height = Math.min(HIGHEST_CAMERA, Math.max(LOWEST_CAMERA, state.height + dy * TURN_PER_PIXEL));
    }

    state.mouseX = x;
    state.mouseY = y;
    ui.mousemoved(x, y);
}

export function mousepressed(x, y, button) {
    // the interface first; else a click for the effect
    const used = ui.mousepressed(x, y, button);
    if (used) {
        return;
    }

    state.mouseDown = true;
    state.clickX = x;
    state.clickY = y;
    state.clickTime = state.time;
}

export function mousereleased(x, y, button) {
    state.mouseDown = false;
    ui.mousereleased(x, y, button);
}

export function wheelmoved(dx, dy) {
    ui.wheelmoved(dx, dy);
}

export function keypressed(key, scancode, repeat) {
    // the interface first; else Escape shows or hides the panel
    const used = ui.keypressed(key, scancode, repeat);
    if (!used && key === "escape") {
        toggle();
    }
}

export function textinput(text) {
    ui.textinput(text);
}
