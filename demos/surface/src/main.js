/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Surface, a demo of qjsfx (user, 2026-12-08: "évaluateur de formule avec
// affichage en 3D, à la MATLAB"): a formula typed in a field is parsed here
// (formula.js: no eval in qjsfx-run) and drawn by what it is:
//   - f(x, y) without "=": a surface z = f(x, y) in 3D (surface3d.js), turned
//     by a drag, zoomed by the wheel;
//   - f(x) without "=": a curve y = f(x) (plot2d.js), several separated by
//     ";", moved by a drag, zoomed by the wheel;
//   - an equation with "=": its curve in the plane, as a 2D curve.
// t is the time, for formulas that move. The panel (stdlib/ui, light theme):
// the formula, examples, the settings of the view. The first argument of the
// program, a number, chooses the example at start, and a second, "help",
// opens the help (both for captures).
import { newFont } from "qjsfx/graphics";
import { Ui, Page, VBox, HBox, Grid, ScrollView, Label, Button, TextField, Switch, Slider, Dropdown, lightTheme } from "stdlib/ui";
import { compileFormulas, FormulaError } from "./formula.js";
import { SurfaceView } from "./surface3d.js";
import { PlotView } from "./plot2d.js";
import { COLORMAPS } from "./axes.js";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };

// The examples: their name, their formula.
const EXAMPLES = [
    { name: "peaks", formula: "peaks(x, y)" },
    { name: "Ondulation", formula: "sin(3 sqrt(x^2 + y^2)) / (sqrt(x^2 + y^2) + 0.5)" },
    { name: "Selle", formula: "(x^2 - y^2) / 4" },
    { name: "Vagues (animé)", formula: "sin(x + t) cos(y - t)" },
    { name: "Goutte d'eau (animé)", formula: "sin(4 sqrt(x^2 + y^2) - 4t) / (1 + sqrt(x^2 + y^2))" },
    { name: "Boîte à œufs", formula: "sin(2x) cos(2y) exp(-(x^2 + y^2) / 8)" },
    { name: "Volcan", formula: "(x^2 + y^2) exp(1 - (x^2 + y^2) / 2)" },
    { name: "Courbes", formula: "sin(x); cos(x); sin(x) / x" },
    { name: "Onde qui voyage (animé)", formula: "sin(2x - 3t) exp(-x^2 / 20)" },
    { name: "Tangente", formula: "tan(x)" },
    { name: "Cercle et parabole", formula: "x^2 + y^2 = 4; y = x^2 / 2 - 2" },
    { name: "Cœur", formula: "((x/2)^2 + (y/2)^2 - 1)^3 = (x/2)^2 (y/2)^3" },
    { name: "Folium de Descartes", formula: "x^3 + y^3 = 6 x y" },
    { name: "Courbe elliptique", formula: "y^2 = x^3 - 4x + 1" },
    { name: "Hypnose (animé)", formula: "sin(x^2 + y^2 - t) = cos(x y)" },
];

// The help: what may be written in a formula, by section, each line what
// is written and what it means.
const HELP = [
    {
        title: "Ce qui est tracé",
        lines: [
            ["sin(x) cos(y)", "x et y : une surface en 3D"],
            ["sin(x) / x", "x seul : une courbe y = f(x)"],
            ["x^2 + y^2 = 4", "une égalité : la courbe où elle est vraie"],
            ["sin(x); cos(x)", "; sépare plusieurs courbes, tracées ensemble"],
            ["", "une seule surface à la fois, jamais avec des courbes"],
        ],
    },
    {
        title: "Variables et constantes",
        lines: [
            ["x   y", "les coordonnées"],
            ["t", "le temps en secondes, qui avance avec « Animer t »"],
            ["pi   e", "3,14159… et 2,71828…"],
        ],
    },
    {
        title: "Opérateurs",
        lines: [
            ["+   -   *   /", "les quatre opérations"],
            ["^", "la puissance : x^2 ; 2^3^2 vaut 2^9"],
            ["( )", "les parenthèses"],
            ["2x   sin(x) cos(y)", "la multiplication sous-entendue"],
            [".*   ./   .^", "comme dans MATLAB : *, / et ^"],
        ],
    },
    {
        title: "Fonctions",
        lines: [
            ["sin   cos   tan", "trigonométrie, en radians"],
            ["asin   acos   atan", "leurs réciproques"],
            ["sinh   cosh   tanh", "hyperboliques"],
            ["sqrt   exp", "racine carrée, exponentielle"],
            ["log   log10", "logarithme népérien, décimal"],
            ["abs   sign", "valeur absolue, signe"],
            ["floor   ceil   round", "arrondis : en dessous, au-dessus, au plus près"],
            ["atan2(y, x)", "l'angle du point (x, y)"],
            ["min(a, b)   max(a, b)", "le plus petit, le plus grand"],
            ["pow(a, b)", "a puissance b"],
            ["mod(a, b)", "le reste de a par b, du signe de b"],
            ["peaks(x, y)", "la surface d'exemple de MATLAB"],
        ],
    },
    {
        title: "Souris",
        lines: [
            ["en 3D", "glisser : tourner ; molette : zoom"],
            ["en 2D", "glisser : déplacer ; molette : zoom au pointeur"],
        ],
    },
];

// The help's size (pixels): its width, the height of its text, which scrolls,
// the width of what is written (the same in every section: aligned).
const HELP_WIDTH = 600;
const HELP_HEIGHT = 440;
const HELP_CODE_WIDTH = 170;

// The panel's width and the margins of the plot (its ticks' values).
const PANEL_WIDTH = 300;
const PLOT_LEFT = PANEL_WIDTH + 80;
const PLOT_TOP = 56;
const PLOT_RIGHT = 30;
const PLOT_BOTTOM = 44;

// How much a notch of the wheel zooms.
const WHEEL_ZOOM = 1.15;

let ui;
let font;
let titleFont;
let codeFont;                    // what is written, in the help
let sectionFont;                 // the titles of the help's sections
let field;
let errorLabel;
let formulaText = EXAMPLES[0].formula;
let formulas = [];
let mode = "surface";            // "surface" or "plot"
let usesTime = false;
let animate = true;
let time = 0;
let example = 0;
const surface = new SurfaceView();
const plot = new PlotView();
const pointer = { x: 0, y: 0, dragging: false };
let windowSize = { width: 1280, height: 760 };

// ### Formulas #####################################################################

/**
 * Draws 'text' from now: its formulas parsed, the view chosen by what they
 * are; a mistake shown under the field instead (the drawing stays).
 */
function plotFormula(text) {
    // parsed, else the mistake and its column
    let parsed;
    try {
        parsed = compileFormulas(text);
    } catch (error) {
        const isFormula = error instanceof FormulaError;
        errorLabel.text = isFormula ? `Colonne ${error.column} : ${error.message}` : String(error);
        return;
    }

    // a surface alone, or curves and equations
    const surfaces = parsed.filter(formula => !formula.equation && formula.uses.has("y"));
    const flat = parsed.filter(formula => formula.equation || !formula.uses.has("y"));
    if (surfaces.length > 0 && flat.length > 0) {
        errorLabel.text = "Une surface ne se trace pas avec des courbes";
        return;
    }

    if (surfaces.length > 1) {
        errorLabel.text = "Une seule surface à la fois";
        return;
    }

    // its view
    formulaText = text;
    formulas = parsed;
    usesTime = parsed.some(formula => formula.uses.has("t"));
    const nextMode = surfaces.length === 1 ? "surface" : "plot";
    if (nextMode === "surface") {
        surface.setFunction(surfaces[0].evaluate);
    } else {
        plot.setFormulas(parsed);
    }

    // the panel when the mode changes (its settings are not the same)
    const changed = nextMode !== mode;
    mode = nextMode;
    errorLabel.text = "";
    if (changed) {
        ui.show(panelPage());
    }
}

/**
 * The example 'index' in the field, drawn.
 */
function chooseExample(index) {
    example = index;
    field.text = EXAMPLES[index].formula;
    plotFormula(field.text);
}

// ### Help #########################################################################

/**
 * The help in a dialog: HELP, a grid per section, in a view that scrolls.
 */
function showHelp() {
    // each section: its title, then its lines (what is written, what it means)
    const sections = HELP.flatMap(section => {
        const cells = section.lines.flatMap(([code, meaning]) => [
            new Label({ text: code, width: HELP_CODE_WIDTH, style: { font: codeFont } }),
            new Label({ text: meaning }),
        ]);
        return [
            new Label({ text: section.title, style: { font: sectionFont, paddingY: 6 } }),
            new Grid({ columns: 2, columnGrow: [0, 1], gap: 4, children: cells }),
        ];
    });

    const text = new VBox({ gap: 4, style: { paddingX: 4, paddingY: 4 }, children: sections });
    ui.dialog({
        title: "Ce qu'on peut écrire",
        content: new ScrollView({ height: HELP_HEIGHT, content: text }),
        buttons: [{ text: "Fermer" }],
        width: HELP_WIDTH,
    });
}

// ### Panel ########################################################################

/**
 * The style of the panel: the theme's background, round.
 */
function panelStyle() {
    const [red, green, blue] = ui.background ?? [0.95, 0.95, 0.96];
    /** @type {import("stdlib/ui").Color} */
    const background = [red, green, blue, 0.97];
    return { background, radius: 14, paddingX: 18, paddingY: 16 };
}

/**
 * A slider under its label, which shows its value ('format'); 'apply' gets
 * each new value.
 */
function settingSlider(format, min, max, step, value, apply) {
    const label = new Label({ text: format(value) });
    const slider = new Slider({
        min,
        max,
        step,
        value,
        onChange: newValue => {
            apply(newValue);
            label.text = format(newValue);
        },
    });
    return [label, slider];
}

/**
 * The settings of the 3D view.
 */
function surfaceSettings() {
    return [
        new Label({ text: "Glisser : tourner · Molette : zoom", style: { paddingY: 4 } }),
        ...settingSlider(value => `Grille : ${value} × ${value}`, 10, 80, 1, surface.size,
                         value => { surface.size = value; surface.dirty = true; }),
        ...settingSlider(value => `x et y de -${value} à ${value}`, 1, 10, 0.5, surface.range,
                         value => { surface.range = value; surface.dirty = true; }),
        new Label({ text: "Palette" }),
        new Dropdown({
            items: COLORMAPS.map(colormap => colormap.name),
            selected: surface.colormap,
            onSelect: index => { surface.colormap = index; surface.dirty = true; },
        }),
        new Switch({ text: "Maillage", checked: surface.mesh, onChange: checked => { surface.mesh = checked; surface.dirty = true; } }),
        new Switch({ text: "Barre de couleurs", checked: surface.colorbar, onChange: checked => { surface.colorbar = checked; } }),
    ];
}

/**
 * The settings of the 2D view.
 */
function plotSettings() {
    return [
        new Label({ text: "Glisser : déplacer · Molette : zoom", style: { paddingY: 4 } }),
        new Button({ text: "Recentrer", onClick: () => plot.reset() }),
    ];
}

/**
 * The panel at the left: the formula, its mistake, the examples, the
 * settings of the view drawn.
 */
function panelPage() {
    field = new TextField({ text: formulaText, onSubmit: () => plotFormula(field.text) });
    errorLabel = new Label({ text: "", style: { textColor: [0.8, 0.15, 0.15] } });
    const settings = mode === "surface" ? surfaceSettings() : plotSettings();
    const panel = new VBox({
        width: PANEL_WIDTH - 32,
        gap: 7,
        align: "stretch",
        style: panelStyle(),
        children: [
            new Label({ text: "Surface", alignSelf: "center", style: { font: titleFont } }),
            new HBox({
                align: "center",
                children: [
                    new Label({ text: "Formule (Entrée pour tracer)", grow: 1 }),
                    new Button({ text: "?", tooltip: "Ce qu'on peut écrire", onClick: showHelp }),
                ],
            }),
            field,
            errorLabel,
            new Label({ text: "Exemples" }),
            new Dropdown({ items: EXAMPLES.map(entry => entry.name), selected: example, onSelect: chooseExample }),
            ...settings,
            new Switch({ text: "Animer t", checked: animate, onChange: checked => { animate = checked; } }),
        ],
    });

    return new Page({ align: "start", justify: "start", style: { paddingX: 16, paddingY: 16 }, children: [panel] });
}

// ### The plot #####################################################################

/**
 * Where the view is drawn in the window (pixels).
 */
function plotRect() {
    return {
        x: PLOT_LEFT,
        y: PLOT_TOP,
        width: Math.max(100, windowSize.width - PLOT_LEFT - PLOT_RIGHT),
        height: Math.max(100, windowSize.height - PLOT_TOP - PLOT_BOTTOM),
    };
}

/**
 * True when the pixel (x, y) is on the plot.
 */
function onPlot(x, y) {
    const rect = plotRect();
    return x >= rect.x && x <= rect.x + rect.width && y >= rect.y && y <= rect.y + rect.height;
}

// ### Callbacks ####################################################################

export function load() {
    font = newFont(regularFile, 13);
    titleFont = newFont(boldFile, 20);
    codeFont = newFont(boldFile, 12);
    sectionFont = newFont(boldFile, 14);
    ui = new Ui({ font: newFont(regularFile, 12), titleFont: newFont(boldFile, 16) });
    ui.theme = lightTheme;

    // the example of the command line, or the first: chosen before the panel
    // is made, so that its list shows it
    const asked = Number(process.argv[2]);
    const isExample = Number.isInteger(asked) && asked >= 0 && asked < EXAMPLES.length;
    example = isExample ? asked : 0;
    ui.show(panelPage());
    chooseExample(example);

    // "help" after it: the help open (for captures)
    if (process.argv[3] === "help") {
        showHelp();
    }
}

export function update(dt) {
    if (animate && usesTime) {
        time += dt;
    }
}

export function draw(g) {
    windowSize = { width: g.width, height: g.height };
    const rect = plotRect();
    const animated = animate && usesTime;
    g.clear(0.96, 0.96, 0.97);

    // the formula above the plot, then the view
    g.font(titleFont);
    g.color(0.15, 0.15, 0.2);
    g.print(formulaText, rect.x + (rect.width - titleFont.width(formulaText)) / 2, 14);
    if (mode === "surface") {
        surface.draw(g, rect, font, time, animated);
    } else {
        plot.draw(g, rect, font, time, animated);
    }

    ui.draw(g);
}

export function mousemoved(x, y) {
    // a drag on the plot turns or moves the view
    const dx = x - pointer.x;
    const dy = y - pointer.y;
    pointer.x = x;
    pointer.y = y;
    if (pointer.dragging) {
        if (mode === "surface") {
            surface.rotate(dx, dy);
        } else {
            plot.pan(dx, dy, plotRect());
        }

        return;
    }

    ui.mousemoved(x, y);
}

export function mousepressed(x, y, button) {
    // the interface first; else a drag starts on the plot
    const used = ui.mousepressed(x, y, button);
    if (!used && onPlot(x, y)) {
        pointer.dragging = true;
    }
}

export function mousereleased(x, y, button) {
    pointer.dragging = false;
    ui.mousereleased(x, y, button);
}

export function wheelmoved(dx, dy) {
    // the interface's first (the help scrolls over the plot); else, over the
    // plot, a zoom
    const used = ui.wheelmoved(dx, dy);
    if (used || !onPlot(pointer.x, pointer.y)) {
        return;
    }

    const factor = WHEEL_ZOOM ** dy;
    if (mode === "surface") {
        surface.zoomBy(factor);
    } else {
        plot.zoomAt(pointer.x, pointer.y, factor, plotRect());
    }
}

export function keypressed(key, scancode, repeat) {
    ui.keypressed(key, scancode, repeat);
}

export function textinput(text) {
    ui.textinput(text);
}
