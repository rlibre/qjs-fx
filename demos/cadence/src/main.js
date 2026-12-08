/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Cadence, a drum machine: 16 steps by 8 instruments (samples of a Roland
// TR-808, CREDITS.md). A click lights or puts out a step, a drag paints
// several; the tempo, the swing, each instrument's volume, tuning, mute and
// solo, all turned on knobs;
// rhythms ready made, a pattern drawn at random. The sounds come at their
// exact times (sequencer.js: the clock of the mix). The whole screen is
// stdlib/ui, its dark theme; the steps are a Canvas. The first argument of
// the program, a number, chooses a rhythm and plays it at start (for
// captures).
import { newFont } from "qjsfx/graphics";
import { newSound } from "qjsfx/audio";
import { Ui, Page, VBox, HBox, Label, Button, Checkbox, Knob, Dropdown, Canvas } from "stdlib/ui";
import { INSTRUMENTS, STEPS, RHYTHMS, emptyPattern, patternOf, randomPattern } from "./patterns.js";
import { Sequencer } from "./sequencer.js";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };
import kickFile from "./sounds/kick.wav" with { type: "bytes" };
import snareFile from "./sounds/snare.wav" with { type: "bytes" };
import clapFile from "./sounds/clap.wav" with { type: "bytes" };
import hatClosedFile from "./sounds/hat-closed.wav" with { type: "bytes" };
import hatOpenFile from "./sounds/hat-open.wav" with { type: "bytes" };
import tomLowFile from "./sounds/tom-low.wav" with { type: "bytes" };
import tomHighFile from "./sounds/tom-high.wav" with { type: "bytes" };
import cowbellFile from "./sounds/cowbell.wav" with { type: "bytes" };

// The files of the sounds, by the key of each instrument.
const SOUND_FILES = {
    kick: kickFile,
    snare: snareFile,
    clap: clapFile,
    hatClosed: hatClosedFile,
    hatOpen: hatOpenFile,
    tomLow: tomLowFile,
    tomHigh: tomHighFile,
    cowbell: cowbellFile,
};

// The grid of steps: a row's height, a step's width, the strip of the step
// numbers above, the room around a lit step (pixels).
const ROW_HEIGHT = 54;
const STEP_WIDTH = 40;
const HEADER_HEIGHT = 24;
const STEP_INSET = 3;

// The controls: the width of a row's name, the size of its knobs, of the
// knobs of the tempo and the swing (pixels).
const NAME_WIDTH = 130;
const ROW_KNOB_SIZE = 32;
const TOP_KNOB_SIZE = 44;

// An instrument's tuning, in semitones each way.
const TUNING_RANGE = 12;

// The tempo and the swing (beats a minute; the share of a pair of steps the
// first takes).
const TEMPO_MIN = 60;
const TEMPO_MAX = 200;
const SWING_MIN = 0.5;
const SWING_MAX = 0.75;

// How fast the flash of a step that sounds fades (a second).
const FLASH_FADE = 5;

// The colors of the grid, from the blues of the dark theme (stdlib/ui): the
// steps off, the groups of a beat one in two lighter; the step numbers, the
// first of each beat brighter; the help.
const STEP_OFF = [0.016, 0.102, 0.247];          // #041A3F
const STEP_OFF_BEAT = [0.02, 0.149, 0.349];      // #052659
const NUMBER_BEAT = [0.757, 0.91, 1];            // #C1E8FF
const NUMBER = [0.49, 0.627, 0.792];             // #7DA0CA
const HELP_COLOR = [0.49, 0.627, 0.792];         // #7DA0CA

let ui;
let font;
let titleFont;
let sequencer;
let playButton;
let tempoKnob;
let swingKnob;
let rhythmList;
const flashes = INSTRUMENTS.map(() => 0);   // 1 when the instrument just sounded, to 0
let lastStep = -1;                           // the step heard at the last frame
const brush = { painting: false, value: false };   // a drag over the steps

// ### Transport ####################################################################

/**
 * Plays, or stops, and says so on the button.
 */
function togglePlay() {
    if (sequencer.playing) {
        sequencer.stop();
    } else {
        sequencer.start();
    }

    playButton.text = sequencer.playing ? "Arrêt" : "Lecture";
}

/**
 * The text of the tempo.
 */
function tempoText(tempo) {
    return `${tempo} BPM`;
}

/**
 * The text of the swing, as a percentage of the pair.
 */
function swingText(swing) {
    return `Swing ${Math.round(swing * 100)} %`;
}

/**
 * The text of a volume, as a percentage.
 */
function volumeText(volume) {
    return `${Math.round(volume * 100)} %`;
}

/**
 * The text of a tuning: its semitones, signed.
 */
function tuningText(semitones) {
    return semitones > 0 ? `+${semitones}` : String(semitones);
}

/**
 * The tempo from now, on its knob.
 */
function setTempo(tempo) {
    sequencer.tempo = tempo;
    tempoKnob.value = tempo;
}

/**
 * The swing from now, on its knob.
 */
function setSwing(swing) {
    sequencer.swing = swing;
    swingKnob.value = swing;
}

/**
 * The rhythm ready made 'index': its pattern, its tempo and its swing.
 */
function chooseRhythm(index) {
    const rhythm = RHYTHMS[index];
    sequencer.pattern = patternOf(rhythm);
    setTempo(rhythm.tempo);
    setSwing(rhythm.swing);
}

// ### The steps ####################################################################

/**
 * The row and the step under (x, y) of the grid; null outside the steps.
 */
function cellAt(x, y) {
    const row = Math.floor((y - HEADER_HEIGHT) / ROW_HEIGHT);
    const step = Math.floor(x / STEP_WIDTH);
    const isInside = y >= HEADER_HEIGHT && row >= 0 && row < INSTRUMENTS.length && step >= 0 && step < STEPS;
    return isInside ? { row, step } : null;
}

/**
 * A press on the grid: the step under it lit or put out, and the drag that
 * follows paints the same.
 */
function pressGrid(x, y) {
    const cell = cellAt(x, y);
    if (cell === null) {
        return;
    }

    brush.painting = true;
    brush.value = !sequencer.pattern[cell.row][cell.step];
    sequencer.pattern[cell.row][cell.step] = brush.value;
}

/**
 * A drag on the grid: the steps it crosses painted as the first.
 */
function dragGrid(x, y) {
    const cell = cellAt(x, y);
    if (brush.painting && cell !== null) {
        sequencer.pattern[cell.row][cell.step] = brush.value;
    }
}

/**
 * The grid: the step numbers, the step heard, each instrument's steps (lit
 * in its color, flashing when it sounds, dim when it is not heard).
 */
function drawGrid(g) {
    // the numbers of the steps, the first of each beat brighter
    g.font(font);
    for (let step = 0; step < STEPS; step++) {
        const text = String(step + 1);
        const isBeat = step % 4 === 0;
        const [red, green, blue] = isBeat ? NUMBER_BEAT : NUMBER;
        g.color(red, green, blue);
        g.print(text, step * STEP_WIDTH + (STEP_WIDTH - font.width(text)) / 2, 2);
    }

    // the column of the step heard
    const current = sequencer.current;
    if (current >= 0) {
        g.color(1, 1, 1, 0.08);
        g.rectangle(current * STEP_WIDTH, HEADER_HEIGHT, STEP_WIDTH, INSTRUMENTS.length * ROW_HEIGHT, 6);
    }

    INSTRUMENTS.forEach((instrument, row) => {
        const heard = sequencer.isAudible(row);
        for (let step = 0; step < STEPS; step++) {
            drawStep(g, instrument, row, step, heard, step === current);
        }
    });
}

/**
 * One step of the grid: off (the shade of its beat), or lit in the
 * instrument's color, brighter and haloed while it sounds.
 */
function drawStep(g, instrument, row, step, heard, isCurrent) {
    const x = step * STEP_WIDTH + STEP_INSET;
    const y = HEADER_HEIGHT + row * ROW_HEIGHT + STEP_INSET;
    const width = STEP_WIDTH - 2 * STEP_INSET;
    const height = ROW_HEIGHT - 2 * STEP_INSET;
    const isLit = sequencer.pattern[row][step];
    const alpha = heard ? 1 : 0.35;

    // off: the shade of its beat, one in two lighter
    if (!isLit) {
        const isOddBeat = Math.floor(step / 4) % 2 === 1;
        const [red, green, blue] = isOddBeat ? STEP_OFF_BEAT : STEP_OFF;
        g.color(red, green, blue, alpha);
        g.rectangle(x, y, width, height, 6);
        return;
    }

    // lit: its color, brighter by its flash on the step heard, with a halo
    const flash = isCurrent ? flashes[row] : 0;
    const [red, green, blue] = instrument.color;
    const level = 0.7 + 0.3 * flash;
    if (flash > 0) {
        g.color(red, green, blue, 0.35 * flash * alpha);
        g.rectangle(x - 3, y - 3, width + 6, height + 6, 9);
    }

    g.color(red * level, green * level, blue * level, alpha);
    g.rectangle(x, y, width, height, 6);
}

// ### The page #####################################################################

/**
 * The controls of an instrument's row: its name, mute, solo, volume,
 * tuning.
 */
function instrumentRow(instrument, index) {
    return new HBox({
        height: ROW_HEIGHT,
        align: "center",
        gap: 8,
        children: [
            new Label({ text: instrument.name, width: NAME_WIDTH }),
            new Checkbox({
                text: "M",
                tooltip: "Muet",
                onChange: checked => { sequencer.muted[index] = checked; },
            }),
            new Checkbox({
                text: "S",
                tooltip: "Solo : seuls les instruments en solo jouent",
                onChange: checked => { sequencer.solo[index] = checked; },
            }),
            new Knob({
                size: ROW_KNOB_SIZE,
                min: 0,
                max: 1,
                step: 0.05,
                value: sequencer.volumes[index],
                format: volumeText,
                tooltip: "Volume",
                onChange: value => { sequencer.volumes[index] = value; },
            }),
            new Knob({
                size: ROW_KNOB_SIZE,
                min: -TUNING_RANGE,
                max: TUNING_RANGE,
                step: 1,
                value: sequencer.tunings[index],
                format: tuningText,
                tooltip: "Accord, en demi-tons",
                onChange: value => { sequencer.tunings[index] = value; },
            }),
        ],
    });
}

/**
 * The bar at the top: the name, play, the tempo, the swing, the rhythms,
 * clear and random.
 */
function topBar() {
    playButton = new Button({ text: "Lecture", width: 90, onClick: togglePlay });
    tempoKnob = new Knob({
        size: TOP_KNOB_SIZE,
        min: TEMPO_MIN,
        max: TEMPO_MAX,
        step: 1,
        value: sequencer.tempo,
        format: tempoText,
        tooltip: "Tempo",
        onChange: value => { sequencer.tempo = value; },
    });
    swingKnob = new Knob({
        size: TOP_KNOB_SIZE,
        min: SWING_MIN,
        max: SWING_MAX,
        step: 0.01,
        value: sequencer.swing,
        format: swingText,
        tooltip: "Swing : les pas impairs plus tard",
        onChange: value => { sequencer.swing = value; },
    });
    rhythmList = new Dropdown({
        width: 150,
        items: RHYTHMS.map(rhythm => rhythm.name),
        placeholder: "Rythmes",
        onSelect: chooseRhythm,
    });

    return new HBox({
        align: "center",
        gap: 18,
        children: [
            new Label({ text: "Cadence", style: { font: titleFont } }),
            playButton,
            tempoKnob,
            swingKnob,
            rhythmList,
            new Button({ text: "Effacer", onClick: () => { sequencer.pattern = emptyPattern(); } }),
            new Button({ text: "Hasard", onClick: () => { sequencer.pattern = randomPattern(); } }),
        ],
    });
}

/**
 * The page: the bar, the rows of controls beside the grid, the help.
 */
function mainPage() {
    const rows = new VBox({
        gap: 0,
        children: [
            new Label({ text: "", height: HEADER_HEIGHT }),
            ...INSTRUMENTS.map(instrumentRow),
        ],
    });
    const grid = new Canvas({
        width: STEPS * STEP_WIDTH,
        height: HEADER_HEIGHT + INSTRUMENTS.length * ROW_HEIGHT,
        onDraw: g => drawGrid(g),
        onPress: pressGrid,
        onDrag: dragGrid,
        onRelease: () => { brush.painting = false; },
    });
    const help = "Clic : allumer ou éteindre un pas (glisser pour en peindre plusieurs) · "
        + "Espace : lecture ou arrêt · M : muet · S : solo";
    const knobHelp = "Boutons : glisser vers le haut ou le bas (Maj : fin), molette ; double-clic : valeur de départ";

    return new Page({
        align: "start",
        justify: "start",
        gap: 22,
        style: { paddingX: 24, paddingY: 20 },
        children: [
            topBar(),
            new HBox({ gap: 16, children: [rows, grid] }),
            new VBox({
                gap: 4,
                children: [
                    new Label({ text: help, style: { textColor: HELP_COLOR } }),
                    new Label({ text: knobHelp, style: { textColor: HELP_COLOR } }),
                ],
            }),
        ],
    });
}

// ### Callbacks ####################################################################

export function load() {
    // the sounds, the sequencer
    const sounds = {};
    for (const instrument of INSTRUMENTS) {
        sounds[instrument.key] = newSound(SOUND_FILES[instrument.key]);
    }

    sequencer = new Sequencer(sounds);

    // the page
    font = newFont(regularFile, 13);
    titleFont = newFont(boldFile, 24);
    ui = new Ui({ font, titleFont: newFont(boldFile, 18) });
    ui.show(mainPage());

    // a rhythm of the command line, played at once (for captures)
    const asked = Number(process.argv[2]);
    const isRhythm = Number.isInteger(asked) && asked >= 0 && asked < RHYTHMS.length;
    if (isRhythm) {
        rhythmList.selected = asked;
        chooseRhythm(asked);
        togglePlay();
    }
}

export function update(dt) {
    sequencer.update();

    // a new step heard: its instruments flash, then fade
    const isNewStep = sequencer.current !== lastStep;
    lastStep = sequencer.current;
    for (let i = 0; i < flashes.length; i++) {
        flashes[i] = Math.max(0, flashes[i] - dt * FLASH_FADE);
    }

    if (isNewStep) {
        sequencer.lastHits.forEach(index => { flashes[index] = 1; });
    }
}

export function draw(g) {
    const [red, green, blue] = ui.background ?? [0.1, 0.1, 0.12];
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
    // the interface first (Space on a button presses it); else Space plays
    const used = ui.keypressed(key, scancode, repeat);
    if (!used && key === "space" && !repeat) {
        togglePlay();
    }
}

export function textinput(text) {
    ui.textinput(text);
}
