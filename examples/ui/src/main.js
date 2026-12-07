/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The example of stdlib/ui: a menu, an options screen, a small application
// (a list of tasks to add to and remove from), and a page of components:
// tabs (a form in a grid with a dropdown and tooltips, a view that scrolls,
// a chart of the frame times drawn in a Canvas, gauges and the overflow of a
// text) and a switch to the light theme. The right button opens a context menu; "Quitter" asks first. The interface takes the mouse and the keyboard
// (Tab between the components, Enter / Space to press, the arrows on
// sliders and lists); Escape closes a menu or a dialog, else goes back to
// the menu.
import { newFont } from "qjsfx/graphics";
import {
    Ui, Page, VBox, HBox, Label, Button, Checkbox, Switch, Slider, List, TextField, Dropdown, Tabs, ScrollView,
    Grid, Canvas, Gauge, darkTheme, lightTheme, drawText, textSize, setColor,
} from "stdlib/ui";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };

/** @typedef {import("stdlib/ui").Color} Color */

// What the options set.
const settings = { volume: 0.7, fullscreen: false, music: true, level: 1 };
const LEVELS = ["Facile", "Normal", "Difficile", "Expert"];

// The chart: the time of each frame, the oldest first, over the longest span
// it shows ({ at: Date.now() of the frame, duration: ms }); the frame time of
// 60 images per second; the colors of the line and of that mark.
const LONGEST_SPAN_S = 10;
const TARGET_MS = 1000 / 60;
/** @type {Color} */
const LINE_COLOR = [0.26, 0.52, 0.96, 1];
/** @type {Color} */
const TARGET_COLOR = [0.95, 0.6, 0.2, 0.8];
const frames = [];

let ui;
let menu;
let titleFont;

/**
 * The menu: a title and four buttons.
 */
function menuPage() {
    return new Page({
        justify: "center",
        children: [
            new Label({ text: "stdlib/ui", style: { font: titleFont } }),
            new Label({ text: "Un menu, des options, une petite application", style: { paddingY: 6 } }),
            new VBox({
                width: 260,
                children: [
                    new Button({ text: "Jouer", onClick: () => console.log("Jouer") }),
                    new Button({ text: "Options", onClick: () => ui.push(optionsPage()) }),
                    new Button({ text: "Application", onClick: () => ui.push(tasksPage()) }),
                    new Button({ text: "Composants", onClick: () => ui.push(componentsPage()) }),
                    new Button({ text: "Quitter", onClick: askToQuit }),
                ],
            }),
        ],
    });
}

/**
 * The options: a slider, a box, a switch, a list, back.
 */
function optionsPage() {
    const volumeLabel = new Label({ text: volumeText(settings.volume), width: 120 });

    return new Page({
        justify: "center",
        children: [
            new Label({ text: "Options", style: { font: titleFont } }),
            new VBox({
                width: 420,
                align: "start",
                gap: 14,
                children: [
                    new HBox({
                        align: "center",
                        alignSelf: "stretch",
                        children: [
                            volumeLabel,
                            new Slider({
                                value: settings.volume,
                                grow: 1,
                                onChange: value => {
                                    settings.volume = value;
                                    volumeLabel.text = volumeText(value);
                                },
                            }),
                        ],
                    }),
                    new Checkbox({
                        text: "Plein écran",
                        checked: settings.fullscreen,
                        onChange: checked => { settings.fullscreen = checked; },
                    }),
                    new Switch({
                        text: "Musique",
                        checked: settings.music,
                        onChange: checked => { settings.music = checked; },
                    }),
                    new Label({ text: "Difficulté" }),
                    new List({
                        items: LEVELS,
                        selected: settings.level,
                        height: 120,
                        alignSelf: "stretch",
                        onSelect: index => { settings.level = index; },
                    }),
                    new Button({ text: "Retour", alignSelf: "end", onClick: () => ui.pop() }),
                ],
            }),
        ],
    });
}

/**
 * "Volume 70 %".
 */
function volumeText(volume) {
    return `Volume ${Math.round(volume * 100)} %`;
}

/**
 * The application: a field and a button to add a task, the list of tasks,
 * a button to remove the one selected, back.
 */
function tasksPage() {
    const tasks = ["Écrire le menu", "Tester au clavier", "Ajouter des dégradés"];

    // the button follows the selection, the label the count
    const refresh = () => {
        removeButton.enabled = list.selected >= 0 && tasks.length > 0;
        status.text = `${tasks.length} tâche(s)`;
    };

    // adds the text of the field, empties it
    const add = () => {
        const text = field.text.trim();
        if (text === "") {
            return;
        }

        tasks.push(text);
        list.items = tasks;
        list.selected = tasks.length - 1;
        field.text = "";
        refresh();
    };

    // removes the task selected
    const remove = () => {
        tasks.splice(list.selected, 1);
        list.items = tasks;
        refresh();
    };

    const field = new TextField({ placeholder: "Nouvelle tâche, puis Entrée", grow: 1, onSubmit: add });
    const list = new List({ items: tasks, grow: 1, alignSelf: "stretch", onSelect: refresh });
    const status = new Label({ text: `${tasks.length} tâche(s)` });
    const removeButton = new Button({ text: "Supprimer", enabled: false, onClick: remove });

    return new Page({
        align: "stretch",
        children: [
            new Label({ text: "Tâches", style: { font: titleFont } }),
            new HBox({ align: "center", children: [field, new Button({ text: "Ajouter", onClick: add })] }),
            list,
            new HBox({
                align: "center",
                children: [status, new VBox({ grow: 1 }), removeButton, new Button({ text: "Retour", onClick: () => ui.pop() })],
            }),
        ],
    });
}

/**
 * "Quitter": asks first.
 */
function askToQuit() {
    ui.confirm("Quitter l'exemple ?", { title: "Quitter", onYes: () => process.exit(0) });
}

/**
 * The form of the components page: a grid of labels and fields.
 */
function formTab() {
    // the summary follows the fields
    const update = () => {
        const where = country.selected >= 0 ? country.items[country.selected] : "?";
        summary.text = `${name.text || "?"}, ${where}${news.checked ? ", abonné" : ""}`;
    };

    const summary = new Label({ text: "Remplissez le formulaire" });
    const name = new TextField({ placeholder: "Nom", tooltip: "Sélection, Ctrl+C / Ctrl+V...", onChange: update });
    const country = new Dropdown({
        items: ["France", "Belgique", "Suisse", "Canada", "Luxembourg", "Monaco", "Sénégal", "Maroc", "Tunisie",
                "Algérie", "Côte d'Ivoire"],
        placeholder: "Choisir un pays",
        tooltip: "Une liste qui s'ouvre",
        onSelect: update,
    });
    const news = new Checkbox({ text: "Recevoir les nouvelles", onChange: update });

    return new VBox({
        style: { paddingX: 16, paddingY: 16 },
        children: [
            new Grid({
                columns: 2,
                columnGrow: [0, 1],
                children: [
                    new Label({ text: "Nom" }), name,
                    new Label({ text: "Pays" }), country,
                    new Label({ text: "" }), news,
                ],
            }),
            summary,
            new Button({ text: "Ouvrir un dialogue", alignSelf: "start", tooltip: "Un dialogue modal", onClick: () => {
                ui.dialog({
                    title: "Dialogue",
                    content: "Un dialogue modal : la page dessous ne répond plus.",
                    buttons: [{ text: "Fermer" }],
                });
            } }),
        ],
    });
}

/**
 * A view that scrolls: thirty lines, each with its button.
 */
function scrollTab() {
    const lines = Array.from({ length: 30 }, (_, i) => new HBox({
        align: "center",
        children: [
            new Label({ text: `Ligne ${i + 1}`, grow: 1 }),
            new Button({ text: "Action", onClick: () => console.log(`Action ${i + 1}`) }),
        ],
    }));
    return new ScrollView({ content: new VBox({ style: { paddingX: 16, paddingY: 12 }, children: lines }) });
}

/**
 * French text of a number with one decimal: "16,7".
 */
function decimal(value) {
    return value.toFixed(1).replace(".", ",");
}

/**
 * The line under the chart: a frame time (ms), its images per second, the
 * seconds shown.
 */
function frameText(label, duration, span) {
    const perSecond = Math.round(1000 / duration);
    return `${label} : ${decimal(duration)} ms (${perSecond} i/s) — molette : ${span} s affichées`;
}

/**
 * A chart: the time of each frame over the last seconds, a line that moves
 * from the right; the wheel changes the seconds shown, the mouse shows the
 * frame under it. Drawn with the text color of the theme (inherited by the
 * canvas): it follows the dark and the light one.
 */
function chartTab() {
    let span = 5;               // the seconds shown
    const readout = new Label({ text: "" });

    const chart = new Canvas({
        grow: 1,
        alignSelf: "stretch",
        onDraw: (g, width, height, canvas) => {
            const style = canvas.resolvedStyle();
            const now = Date.now();

            // the text color of the theme (resolved: never "inherit"), fainter
            const textColor = /** @type {Color} */ (style.textColor);
            /** @type {(alpha: number) => Color} */
            const faint = alpha => [textColor[0], textColor[1], textColor[2], alpha];
            const spanMs = span * 1000;

            // the scale: 0 at the bottom, the slowest frame shown at the top
            // (at least 20 ms), rounded up to 20 ms so that its quarters are
            // round
            const shown = frames.filter(frame => frame.at >= now - spanMs);
            const slowest = Math.max(20, ...shown.map(frame => frame.duration));
            const top = Math.ceil(slowest / 20) * 20;
            const xOf = at => width - (now - at) / spanMs * width;
            const yOf = duration => height - duration / top * height;

            // the axes, and the grid at each quarter, labeled
            setColor(g, faint(0.4));
            g.line(0, 0, 0, height, 1);
            g.line(0, height, width, height, 1);
            const lineHeight = textSize(style, "0").height;
            for (let quarter = 1; quarter <= 3; quarter++) {
                const ms = top * quarter / 4;
                setColor(g, faint(0.15));
                g.line(0, yOf(ms), width, yOf(ms), 1);
                drawText(g, style, `${ms} ms`, 6, yOf(ms) - lineHeight, lineHeight);
            }

            // the time of a frame at 60 images per second
            setColor(g, TARGET_COLOR);
            g.line(0, yOf(TARGET_MS), width, yOf(TARGET_MS), 1);

            // the line of the frames
            setColor(g, LINE_COLOR);
            for (let i = 1; i < shown.length; i++) {
                const previous = shown[i - 1];
                const frame = shown[i];
                g.line(xOf(previous.at), yOf(previous.duration), xOf(frame.at), yOf(frame.duration), 2);
            }

            // the mouse over it: the frame under it, else the average
            const bounds = canvas.bounds;
            const cursorX = ui.mouseX - bounds.x;
            const cursorY = ui.mouseY - bounds.y;
            const isOver = cursorX >= 0 && cursorX < width && cursorY >= 0 && cursorY < height;
            const hasFrames = shown.length > 0;
            if (isOver && hasFrames) {
                setColor(g, faint(0.5));
                g.line(cursorX, 0, cursorX, height, 1);
                const at = now - (width - cursorX) / width * spanMs;
                const nearest = shown.reduce((best, frame) =>
                    Math.abs(frame.at - at) < Math.abs(best.at - at) ? frame : best);
                readout.text = frameText("Image", nearest.duration, span);
            } else if (hasFrames) {
                const total = shown.reduce((sum, frame) => sum + frame.duration, 0);
                readout.text = frameText("Moyenne", total / shown.length, span);
            }
        },
        onWheel: (dx, dy) => {
            span = Math.min(LONGEST_SPAN_S, Math.max(1, span + Math.sign(dy)));
            return true;
        },
    });

    return new VBox({ style: { paddingX: 16, paddingY: 16 }, children: [chart, readout] });
}

/**
 * Gauges: a slider moves the value of a bar, a vertical bar and a dial (the
 * best value the middle); a "life" dial whose best is high, filled with a
 * gradient of its zones (red, yellow, green up to the value), and an
 * "energy" bar the same way. Then a text too long for its box, let out
 * ("visible") and cut ("hidden").
 */
function gaugesTab() {
    const bar = new Gauge({ value: 0.4, text: "40 %", alignSelf: "stretch" });
    const vertical = new Gauge({ orientation: "vertical", value: 0.4, height: 160 });
    const dial = new Gauge({ kind: "dial", value: 0.4, text: "40" });
    const life = new Gauge({ kind: "dial", value: 0.4, low: 0.25, high: 0.6, optimum: 1, text: "Vie",
                             style: { fill: "gradient" } });
    const energy = new Gauge({ value: 0.4, low: 0.25, high: 0.6, optimum: 1, text: "Énergie", alignSelf: "stretch",
                               style: { fill: "gradient" } });

    // the slider moves them all
    const slider = new Slider({
        value: 0.4,
        alignSelf: "stretch",
        onChange: value => {
            const percent = Math.round(value * 100);
            bar.value = value;
            bar.text = `${percent} %`;
            vertical.value = value;
            dial.value = value;
            dial.text = String(percent);
            life.value = value;
            energy.value = value;
        },
    });

    // the same long text in two boxes too narrow for it
    const longText = "Un texte bien trop long pour sa boîte";
    const overflowRow = (overflow) => new HBox({
        width: 180,
        style: { overflow, background: [0.5, 0.5, 0.5, 0.25], radius: 4, paddingX: 6, paddingY: 4 },
        children: [new Label({ text: longText })],
    });

    return new VBox({
        style: { paddingX: 16, paddingY: 16 },
        gap: 14,
        align: "start",
        children: [
            slider,
            bar,
            energy,
            new HBox({ gap: 24, align: "center", children: [vertical, dial, life] }),
            new Label({ text: "overflow: \"visible\" puis \"hidden\"" }),
            overflowRow("visible"),
            overflowRow("hidden"),
        ],
    });
}

/**
 * The components: the switch to the light theme, four tabs, back.
 */
function componentsPage() {
    return new Page({
        align: "stretch",
        children: [
            new Label({ text: "Composants", style: { font: titleFont } }),
            new Switch({
                text: "Thème clair",
                checked: ui.theme === lightTheme,
                onChange: checked => { ui.theme = checked ? lightTheme : darkTheme; },
            }),
            new Tabs({
                grow: 1,
                tabs: [
                    { title: "Formulaire", content: formTab() },
                    { title: "Défilement", content: scrollTab() },
                    { title: "Graphique", content: chartTab() },
                    { title: "Jauges", content: gaugesTab() },
                ],
            }),
            new Button({ text: "Retour", alignSelf: "end", onClick: () => ui.pop() }),
        ],
    });
}

export function load() {
    titleFont = newFont(boldFile, 34);
    ui = new Ui({ font: newFont(regularFile, 16), titleFont: newFont(boldFile, 22) });
    menu = menuPage();
    ui.show(menu);
}

/**
 * The time of each frame, kept for the chart.
 */
export function update(dt) {
    const now = Date.now();
    frames.push({ at: now, duration: dt * 1000 });

    // the frames older than the chart shows: gone
    const oldest = now - LONGEST_SPAN_S * 1000;
    while (frames.length > 0 && frames[0].at < oldest) {
        frames.shift();
    }
}

export function draw(g) {
    // the background of the window: the theme's (dark or light)
    const [red, green, blue] = ui.background ?? [0, 0, 0];
    g.clear(red, green, blue);
    ui.draw(g);
}

export function mousepressed(x, y, button) {
    // the right button, where the interface did not use it: a context menu
    const used = ui.mousepressed(x, y, button);
    if (!used && button === 2) {
        ui.popupMenu(x, y, [
            { text: "Menu", onClick: () => ui.show(menu) },
            { text: "Composants", onClick: () => ui.push(componentsPage()) },
            { text: "Désactivé", enabled: false },
            { text: "Quitter", onClick: askToQuit },
        ]);
    }
}

export function mousereleased(x, y, button) {
    ui.mousereleased(x, y, button);
}

export function mousemoved(x, y) {
    ui.mousemoved(x, y);
}

export function wheelmoved(dx, dy) {
    ui.wheelmoved(dx, dy);
}

export function keypressed(key, scancode, repeat) {
    const used = ui.keypressed(key, scancode, repeat);
    if (!used && key === "escape") {
        ui.show(menu);
    }
}

export function textinput(text) {
    ui.textinput(text);
}
