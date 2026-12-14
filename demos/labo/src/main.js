/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Labo, a signal lab: two generators (the first modulated by the second if
// asked), a filter on the first, an oscilloscope (time base, volts per
// division, trigger, XY), the spectrum of the three signals, the Bode plot
// of the filter, their levels and the measures of the triggering channel.
// Everything is computed in JS at each image (simulation.js). The page is
// stdlib/ui in the Labo's own colors (palette.js); the screens are Canvas.
import { newFont } from "qjsfx/graphics";
import { Ui, Page, VBox, HBox, Grid, Label, Button, Knob, Dropdown, Canvas } from "stdlib/ui";
import { COLORS, LABO_THEME, PANEL_STYLE } from "./palette.js";
import { WAVEFORMS, MODULATIONS, newGenerator } from "./signals.js";
import { FILTER_TYPES } from "./filter.js";
import { measure } from "./analysis.js";
import { newSimulation, simulateScope, stepSpectrum, SPECTRUM_RATE, SPECTRUM_SIZE } from "./simulation.js";
import { drawScope, drawSpectrum, drawBode, formatFrequency, formatTime, formatVolts, decimal } from "./plots.js";
import { Segmented, VuMeter, waveformDrawing, edgeDrawing } from "./widgets.js";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };

// The ranges of the knobs: frequencies (Hz, logarithmic), volts, Q.
const LOW_FREQUENCY = 1;
const HIGH_FREQUENCY = 20000;
const LOW_CUTOFF = 10;
const HIGH_CUTOFF = 50000;
const MAX_AMPLITUDE = 10;
const MAX_OFFSET = 5;

// The steps of the time base (seconds a division) and of the volts a
// division: 1, 2, 5 each decade.
const TIMES_PER_DIVISION = steps125(1e-6, 1);
const VOLTS_PER_DIVISION = steps125(0.01, 10);

// The sizes of the knobs of the generators, of the scope (pixels).
const SMALL_KNOB = 34;
const SCOPE_KNOB = 44;

// The width of the left and the right columns, the height of the plots.
const LEFT_WIDTH = 300;
const RIGHT_WIDTH = 210;
const PLOTS_HEIGHT = 230;

// The steps of the spectra (stepSpectrum: one an image), the images between
// two updates of the measures.
const SPECTRUM_STEPS = 4;
const MEASURES_EVERY = 10;

// What the Labo does, changed by the page.
const settings = {
    generators: [newGenerator(1000, 2), newGenerator(3000, 1)],
    modulation: { mode: "none", depth: 0.5 },
    filter: { type: "lowpass", order: 2, cutoff: 1590, q: 0.71 },
    scope: {
        timePerDivision: 200e-6,
        voltsPerDivision: [1, 1],
        triggerSource: "first",
        triggerLevel: 0,
        triggerRising: true,
        xy: false,
    },
};

settings.generators[1].waveform = "square";
settings.generators[1].duty = 0.25;
settings.generators[1].offset = 0.5;

let ui;
let font;                      // the labels of the screens
let titleFont;                 // the name of the Labo
let headingFont;               // the titles of the panels
let simulation;
let shown = null;              // the last screen of the scope (simulateScope())
let running = true;
let time = 0;                  // seconds of the simulation
let frame = 0;
let runButton;
let xyButton;
let measureLabels;             // the values of the measures, by name
let vuMeters;

/**
 * The values from 'low' to 'high' in steps 1, 2, 5 a decade.
 */
function steps125(low, high) {
    const values = [];
    for (let decade = low; decade <= high * 1.0001; decade *= 10) {
        for (const factor of [1, 2, 5]) {
            const value = decade * factor;
            if (value <= high * 1.0001) {
                values.push(value);
            }
        }
    }

    return values;
}

/**
 * The index of the value of 'values' nearest 'value' (the steps are
 * computed: 200e-6 is not exactly one of them).
 */
function nearestIndex(values, value) {
    let best = 0;
    for (let i = 1; i < values.length; i++) {
        const closer = Math.abs(values[i] - value) < Math.abs(values[best] - value);
        if (closer) {
            best = i;
        }
    }

    return best;
}

/**
 * The value on a logarithmic scale from 'low' to 'high' at 'share' (0 to 1).
 */
function logValue(low, high, share) {
    return low * (high / low) ** share;
}

/**
 * The share (0 to 1) of 'value' on a logarithmic scale from 'low' to 'high'.
 */
function logShare(low, high, value) {
    return Math.log(value / low) / Math.log(high / low);
}

// ### The panels ################################################################

/**
 * A panel: its title (a colored dot when 'color' is given), then 'children'.
 */
function panel(title, color, children, extra = null) {
    const heading = [];
    if (color !== null) {
        heading.push(new Canvas({
            width: 12,
            height: 12,
            onDraw: g => {
                g.color(color[0], color[1], color[2], 1);
                g.circle(6, 6, 6);
            },
        }));
    }

    heading.push(new Label({ text: title, grow: 1, style: { font: headingFont } }));
    if (extra !== null) {
        heading.push(extra);
    }

    return new VBox({
        gap: 8,
        style: PANEL_STYLE,
        children: [new HBox({ align: "center", gap: 8, children: heading }), ...children],
    });
}

/**
 * A knob of a generator or of the filter: 'size', its range, its format.
 */
function knob(options) {
    return new Knob({ size: SMALL_KNOB, ...options });
}

/**
 * The panel of the generator 'index' (0 or 1), in 'color'.
 */
function generatorPanel(index, color) {
    const generator = settings.generators[index];
    const textColor = COLORS.dark;

    // the waveforms
    const waveforms = new Segmented({
        items: WAVEFORMS.map(waveformDrawing),
        selected: WAVEFORMS.indexOf(generator.waveform),
        color,
        textColor,
        onSelect: choice => { generator.waveform = WAVEFORMS[choice]; },
    });

    // frequency, amplitude, offset, duty cycle
    const knobs = new HBox({
        gap: 14,
        children: [
            knob({
                min: 0, max: 1, value: logShare(LOW_FREQUENCY, HIGH_FREQUENCY, generator.frequency),
                tooltip: "Fréquence", style: { accent: color },
                format: share => formatFrequency(logValue(LOW_FREQUENCY, HIGH_FREQUENCY, share)),
                onChange: share => { generator.frequency = logValue(LOW_FREQUENCY, HIGH_FREQUENCY, share); },
            }),
            knob({
                min: 0, max: MAX_AMPLITUDE, step: 0.1, value: generator.amplitude,
                tooltip: "Amplitude (crête)", style: { accent: color },
                format: volts => formatVolts(volts),
                onChange: volts => { generator.amplitude = volts; },
            }),
            knob({
                min: -MAX_OFFSET, max: MAX_OFFSET, step: 0.1, value: generator.offset,
                tooltip: "Décalage", style: { accent: color },
                format: volts => formatVolts(volts),
                onChange: volts => { generator.offset = volts; },
            }),
            knob({
                min: 0.05, max: 0.95, step: 0.01, value: generator.duty,
                tooltip: "Rapport cyclique", style: { accent: color },
                format: duty => `${Math.round(duty * 100)} %`,
                onChange: duty => { generator.duty = duty; },
            }),
        ],
    });

    // the first generator: its modulation by the second
    let modulation = null;
    if (index === 0) {
        modulation = new Dropdown({
            width: 170,
            items: ["Sans modulation", "AM par V2", "FM par V2"],
            selected: MODULATIONS.indexOf(settings.modulation.mode),
            onSelect: choice => { settings.modulation.mode = MODULATIONS[choice]; },
        });
    }

    const children = [waveforms, knobs];
    if (index === 0) {
        children.push(new HBox({
            align: "center",
            gap: 10,
            children: [
                modulation,
                knob({
                    min: 0, max: 1, step: 0.01, value: settings.modulation.depth, size: 30,
                    tooltip: "Profondeur de la modulation", style: { accent: color },
                    format: depth => `${Math.round(depth * 100)} %`,
                    onChange: depth => { settings.modulation.depth = depth; },
                }),
            ],
        }));
    }

    return panel(`Voie ${index + 1}`, color, children);
}

/**
 * The panel of the filter.
 */
function filterPanel() {
    const filter = settings.filter;
    const color = COLORS.filtered;
    const kinds = new Segmented({
        items: [{ text: "Passe-bas" }, { text: "Passe-haut" }, { text: "Passe-bande" }],
        itemWidth: 84,
        selected: FILTER_TYPES.indexOf(filter.type),
        color,
        textColor: COLORS.white,
        onSelect: choice => { filter.type = FILTER_TYPES[choice]; },
    });
    const orders = new Segmented({
        items: [{ text: "1er ordre" }, { text: "2e ordre" }],
        itemWidth: 84,
        selected: filter.order - 1,
        color,
        textColor: COLORS.white,
        tooltip: "Un passe-bande est toujours du 2e ordre",
        onSelect: choice => { filter.order = choice + 1; },
    });
    const knobs = new HBox({
        gap: 14,
        align: "center",
        children: [
            knob({
                min: 0, max: 1, value: logShare(LOW_CUTOFF, HIGH_CUTOFF, filter.cutoff),
                tooltip: "Fréquence de coupure", style: { accent: color },
                format: share => formatFrequency(logValue(LOW_CUTOFF, HIGH_CUTOFF, share)),
                onChange: share => { filter.cutoff = logValue(LOW_CUTOFF, HIGH_CUTOFF, share); },
            }),
            knob({
                min: 0.5, max: 10, step: 0.01, value: filter.q,
                tooltip: "Facteur de qualité (2e ordre)", style: { accent: color },
                format: q => decimal(q, 2),
                onChange: q => { filter.q = q; },
            }),
            orders,
        ],
    });
    return panel("Filtre sur la voie 1", color, [kinds, knobs]);
}

/**
 * The panel of the levels: a VU-meter a signal.
 */
function levelsPanel() {
    vuMeters = [new VuMeter({ name: "V1" }), new VuMeter({ name: "V2" }), new VuMeter({ name: "F" })];
    return panel("Niveaux (RMS)", null, vuMeters);
}

/**
 * The knobs and choices of the scope.
 */
function scopePanel() {
    const scope = settings.scope;

    // the time base, the volts a division of each channel, the trigger level
    const timeBase = new Knob({
        size: SCOPE_KNOB, min: 0, max: TIMES_PER_DIVISION.length - 1, step: 1,
        value: nearestIndex(TIMES_PER_DIVISION, scope.timePerDivision), tooltip: "Base de temps",
        format: index => `${formatTime(TIMES_PER_DIVISION[index])}/div`,
        onChange: index => { scope.timePerDivision = TIMES_PER_DIVISION[index]; },
    });
    const voltsKnobs = [0, 1].map(channel => new Knob({
        size: SCOPE_KNOB, min: 0, max: VOLTS_PER_DIVISION.length - 1, step: 1,
        value: nearestIndex(VOLTS_PER_DIVISION, scope.voltsPerDivision[channel]),
        tooltip: `Voie ${channel + 1} : volts par division`,
        style: { accent: channel === 0 ? COLORS.channel1 : COLORS.channel2 },
        format: index => `${formatVolts(VOLTS_PER_DIVISION[index])}/div`,
        onChange: index => { scope.voltsPerDivision[channel] = VOLTS_PER_DIVISION[index]; },
    }));
    const level = new Knob({
        size: SCOPE_KNOB, min: -10, max: 10, step: 0.1, value: scope.triggerLevel,
        tooltip: "Niveau de déclenchement",
        format: volts => `T ${formatVolts(volts)}`,
        onChange: volts => { scope.triggerLevel = volts; },
    });

    // the source and the edge of the trigger
    const source = new Segmented({
        items: [{ text: "V1" }, { text: "V2" }],
        itemWidth: 40,
        selected: scope.triggerSource === "second" ? 1 : 0,
        tooltip: "Source du déclenchement",
        onSelect: choice => { scope.triggerSource = choice === 1 ? "second" : "first"; },
    });
    const edge = new Segmented({
        items: [edgeDrawing(true), edgeDrawing(false)],
        itemWidth: 34,
        selected: scope.triggerRising ? 0 : 1,
        tooltip: "Front montant ou descendant",
        onSelect: choice => { scope.triggerRising = choice === 0; },
    });

    return panel("Oscilloscope", null, [
        new Grid({ columns: 2, gap: 12, children: [timeBase, level, ...voltsKnobs] }),
        new Label({ text: "Déclenchement", style: { textColor: COLORS.dimText } }),
        new HBox({ gap: 10, children: [source, edge] }),
    ]);
}

/**
 * The panel of the measures of the triggering channel.
 */
function measuresPanel() {
    const names = ["Fréquence", "Période", "Crête à crête", "RMS", "Moyenne"];
    measureLabels = {};
    const cells = names.flatMap(name => {
        const value = new Label({ text: "—", width: 80, style: { textColor: COLORS.text } });
        measureLabels[name] = value;
        return [new Label({ text: name, style: { textColor: COLORS.dimText } }), value];
    });

    return panel("Mesures", null, [new Grid({ columns: 2, gap: 6, columnGrow: [1, 0], children: cells })]);
}

/**
 * The bar at the top: the name, run / stop, XY.
 */
function topBar() {
    runButton = new Button({ text: "Arrêt", width: 90, onClick: toggleRun });
    xyButton = new Button({ text: "Mode XY", width: 100, onClick: toggleXy });
    return new HBox({
        align: "center",
        gap: 12,
        children: [
            new Label({ text: "Labo", style: { font: titleFont } }),
            new Label({ text: "générateur · oscilloscope · spectre · filtre", grow: 1,
                        style: { textColor: COLORS.dimText } }),
            runButton,
            xyButton,
        ],
    });
}

/**
 * The page: the sources on the left, the screens in the middle, the scope's
 * settings and the measures on the right.
 */
function mainPage() {
    const left = new VBox({
        width: LEFT_WIDTH,
        gap: 10,
        children: [generatorPanel(0, COLORS.channel1), generatorPanel(1, COLORS.channel2), filterPanel(),
                   levelsPanel()],
    });
    const scopeScreen = new Canvas({
        grow: 1,
        onDraw: (g, width, height) => {
            if (shown !== null) {
                drawScope(g, width, height, font, simulation, shown, settings);
            }
        },
    });
    const spectrum = new Canvas({
        grow: 1,
        onDraw: (g, width, height) => drawSpectrum(g, width, height, font, simulation, SPECTRUM_RATE / SPECTRUM_SIZE),
    });
    const bode = new Canvas({
        grow: 1,
        onDraw: (g, width, height) => drawBode(g, width, height, font, settings.filter),
    });
    const middle = new VBox({
        grow: 1,
        gap: 10,
        children: [scopeScreen, new HBox({ height: PLOTS_HEIGHT, gap: 10, children: [spectrum, bode] })],
    });
    const right = new VBox({ width: RIGHT_WIDTH, gap: 10, children: [scopePanel(), measuresPanel()] });

    const bar = topBar();
    return new Page({
        align: "stretch",
        justify: "start",
        gap: 10,
        style: { paddingX: 14, paddingY: 12 },
        children: [bar, new HBox({ grow: 1, gap: 10, align: "stretch", children: [left, middle, right] })],
    });
}

// ### Actions ###################################################################

/**
 * Run or stop: stopped, the screens keep their last image.
 */
function toggleRun() {
    running = !running;
    runButton.text = running ? "Arrêt" : "Lecture";
}

/**
 * The scope's two traces, or the XY figure.
 */
function toggleXy() {
    settings.scope.xy = !settings.scope.xy;
    xyButton.text = settings.scope.xy ? "Mode YT" : "Mode XY";
}

/**
 * The measures of the triggering channel over the screen shown.
 */
function updateMeasures() {
    if (shown === null) {
        return;
    }

    const samples = settings.scope.triggerSource === "second" ? simulation.second : simulation.first;
    const result = measure(samples, shown.start, shown.count, shown.sampleRate);
    const hasFrequency = Number.isFinite(result.frequency);
    measureLabels["Fréquence"].text = hasFrequency ? formatFrequency(result.frequency) : "—";
    measureLabels["Période"].text = hasFrequency ? formatTime(1 / result.frequency) : "—";
    measureLabels["Crête à crête"].text = formatVolts(round3(result.peakToPeak));
    measureLabels["RMS"].text = formatVolts(round3(result.rms));
    measureLabels["Moyenne"].text = formatVolts(round3(result.mean));
}

/**
 * 'value' rounded to the thousandth (formatVolts writes integers without
 * decimals).
 */
function round3(value) {
    return Math.round(value * 1000) / 1000;
}

// ### Callbacks #################################################################

export function load() {
    font = newFont(regularFile, 12);
    titleFont = newFont(boldFile, 22);
    headingFont = newFont(boldFile, 14);
    simulation = newSimulation();
    ui = new Ui({ font: newFont(regularFile, 13), titleFont: headingFont, theme: LABO_THEME });
    ui.show(mainPage());
}

export function update(dt) {
    // the screens of now, unless stopped
    if (running) {
        time += dt;
        shown = simulateScope(simulation, settings, time);
        stepSpectrum(simulation, settings, time, frame % SPECTRUM_STEPS);

        if (frame % MEASURES_EVERY === 0) {
            updateMeasures();
        }
    }

    // the levels, in dBV
    vuMeters.forEach((meter, index) => {
        const rms = simulation.rms[index];
        meter.update(20 * Math.log10(Math.max(rms, 1e-6)), dt);
    });

    frame++;
}

export function draw(g) {
    const [red, green, blue] = COLORS.screen;
    g.clear(red, green, blue);
    ui.draw(g);
}

export function mousemoved(x, y) {
    ui.mousemoved(x, y);
}

export function mousepressed(x, y, button) {
    ui.mousepressed(x, y, button);
}

export function mousereleased(x, y, button) {
    ui.mousereleased(x, y, button);
}

export function wheelmoved(dx, dy) {
    ui.wheelmoved(dx, dy);
}

export function keypressed(key, scancode, repeat) {
    const used = ui.keypressed(key, scancode, repeat);
    if (!used && key === "space" && !repeat) {
        toggleRun();
    }
}

export function textinput(text) {
    ui.textinput(text);
}
