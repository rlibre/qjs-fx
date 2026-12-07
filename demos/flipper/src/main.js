/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Flipper, a demo of qjsfx (user, 2026-12-07: "suivant: flipper"; a pinball
// of our own): the table (game.js) in the middle of the window, scaled to
// its height, and stdlib/ui around it: a menu over the table playing alone,
// options (volume, music, light theme), two side panels while playing (the
// score and the balls; the multiplier and the launcher's power in gauges),
// a pause dialog (Escape), the end of a game with a name, the best scores of
// the session. Left / Left Shift / A, Q: left flipper; Right / Right Shift /
// D: right flipper; Down or S held then let go: the launcher; Space: a nudge
// of the table (too many: TILT, shown flashing on the table).
import { newFont, newRadialGradient } from "qjsfx/graphics";
import { isKeyDown } from "qjsfx/input";
import { newSound, setVolume } from "qjsfx/audio";
import {
    Ui, Page, VBox, HBox, Label, Button, Switch, Slider, TextField, List, Gauge, darkTheme, lightTheme,
} from "stdlib/ui";
import { Game } from "./game.js";
import { TABLE_WIDTH, TABLE_HEIGHT } from "./table.js";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };
import flipperFile from "./sounds/flipper.wav" with { type: "bytes" };
import bumperFile from "./sounds/bumper.wav" with { type: "bytes" };
import slingFile from "./sounds/sling.wav" with { type: "bytes" };
import wallFile from "./sounds/wall.wav" with { type: "bytes" };
import laneFile from "./sounds/lane.wav" with { type: "bytes" };
import multiplierFile from "./sounds/multiplier.wav" with { type: "bytes" };
import launchFile from "./sounds/launch.wav" with { type: "bytes" };
import drainFile from "./sounds/drain.wav" with { type: "bytes" };
import nudgeFile from "./sounds/nudge.wav" with { type: "bytes" };
import warningFile from "./sounds/warning.wav" with { type: "bytes" };
import tiltFile from "./sounds/tilt.wav" with { type: "bytes" };
import musicFile from "./sounds/music.mp3" with { type: "bytes" };

// The bumpers' notes (a chord), the best scores kept, the panels' width.
const BUMPER_PITCHES = [1, 1.25, 1.5];
const SCORES_KEPT = 8;
const PANEL_WIDTH = 230;

// What the program shows: "menu" (the table plays alone under the menu's
// pages), "playing", "paused" (the dialog), "over" (the name to enter).
let mode = "menu";

let ui;
let game;
let titleFont;
let scoreFont;
let tiltFont;
let sounds;
let musicVoice = null;
let backdrop = null;
let backdropSize = { width: 0, height: 0 };
const settings = { volume: 0.8, music: true, light: false };
const scores = [];
const view = { scale: 1, x: 0, y: 0 };

// The panels' components, updated from the game.
const hud = { score: null, balls: null, multiplier: null, power: null, tilt: null, best: null };

// ### Sounds ######################################################################

/**
 * The sounds of the game, and the music.
 */
function loadSounds() {
    sounds = {
        flipper: newSound(flipperFile),
        bumper: newSound(bumperFile),
        sling: newSound(slingFile),
        wall: newSound(wallFile),
        lane: newSound(laneFile),
        multiplier: newSound(multiplierFile),
        launch: newSound(launchFile),
        drain: newSound(drainFile),
        nudge: newSound(nudgeFile),
        warning: newSound(warningFile),
        tilt: newSound(tiltFile),
        music: newSound(musicFile, { stream: true }),
    };
}

/**
 * The music playing while the option says so.
 */
function updateMusic() {
    const playing = musicVoice !== null && musicVoice.isPlaying();
    if (settings.music && !playing) {
        musicVoice = sounds.music.play({ loop: true, volume: 0.3 });
    } else if (!settings.music && playing) {
        musicVoice.stop();
        musicVoice = null;
    }
}

/**
 * What the game tells: a sound (the demo plays softly), the panels, the end.
 */
function onGameEvent(name, data) {
    const sound = sounds[name];
    if (sound !== undefined) {
        const pitch = name === "bumper" ? BUMPER_PITCHES[data.index % BUMPER_PITCHES.length] : 1;
        sound.play({ volume: data.demo ? 0.12 : 0.7, pitch });
    }

    if (!data.demo) {
        updateHud();
    }

    if (name === "end" && !data.demo) {
        mode = "over";
        ui.show(gameOverPage(data.score));
        ui.setFocus(ui.page.find("name"));
    }
}

// ### Pages #######################################################################

/**
 * The style of a panel: the theme's background, translucent, round.
 */
function panelStyle() {
    const [red, green, blue] = ui.background ?? [0.1, 0.1, 0.12];
    /** @type {import("stdlib/ui").Color} */
    const color = [red, green, blue, 0.88];
    return { background: color, radius: 18, paddingX: 30, paddingY: 24 };
}

/**
 * A page with one panel in its middle, 'width' wide, holding 'children'.
 */
function panelPage(width, children) {
    return new Page({
        justify: "center",
        children: [new VBox({ width, gap: 14, align: "stretch", style: panelStyle(), children })],
    });
}

/**
 * A title in the big bold font.
 */
function title(text) {
    return new Label({ text, alignSelf: "center", style: { font: titleFont } });
}

/**
 * The menu, over the table playing alone.
 */
function menuPage() {
    return panelPage(360, [
        title("FLIPPER"),
        new Label({ text: "Néons, bumpers et multiplicateurs", alignSelf: "center", style: { paddingY: 4 } }),
        new Button({ text: "Jouer", onClick: startGame,
                     tooltip: "Flèches gauche, droite (ou Maj) : batteurs · Bas maintenu : lanceur · Espace : secouer" }),
        new Button({ text: "Options", onClick: () => ui.show(optionsPage()) }),
        new Button({ text: "Meilleurs scores", onClick: () => ui.show(scoresPage()) }),
        new Button({ text: "Quitter", onClick: () => ui.confirm("Quitter Flipper ?", { onYes: () => process.exit(0) }) }),
    ]);
}

/**
 * The options: volume, music, light theme.
 */
function optionsPage() {
    const volumeLabel = new Label({ text: `Volume ${Math.round(settings.volume * 100)} %` });
    return panelPage(400, [
        title("Options"),
        volumeLabel,
        new Slider({
            value: settings.volume,
            onChange: value => {
                settings.volume = value;
                setVolume(value);
                volumeLabel.text = `Volume ${Math.round(value * 100)} %`;
            },
        }),
        new Switch({
            text: "Musique",
            checked: settings.music,
            onChange: checked => {
                settings.music = checked;
                updateMusic();
            },
        }),
        new Switch({
            text: "Thème clair",
            checked: settings.light,
            onChange: checked => {
                settings.light = checked;
                ui.theme = checked ? lightTheme : darkTheme;
                ui.show(optionsPage());
            },
        }),
        new Button({ text: "Retour", onClick: () => ui.show(menuPage()) }),
    ]);
}

/**
 * The best scores of the session.
 */
function scoresPage() {
    const lines = scores.length > 0
        ? scores.map((entry, i) => `${i + 1}.  ${entry.name}  —  ${entry.score}`)
        : ["Aucun score pour l'instant"];
    return panelPage(380, [
        title("Scores"),
        new List({ items: lines, height: 230 }),
        new Button({ text: "Retour", onClick: () => ui.show(menuPage()) }),
    ]);
}

/**
 * A side panel of the game: its title, then 'children'.
 */
function sidePanel(heading, children) {
    return new VBox({
        width: PANEL_WIDTH,
        gap: 10,
        align: "stretch",
        style: panelStyle(),
        children: [new Label({ text: heading, style: { textColor: [0.45, 0.85, 1] } }), ...children],
    });
}

/**
 * The panels of a game, on both sides of the table; the mouse hidden.
 */
function hudPage() {
    hud.score = new Label({ text: "0", style: { font: scoreFont } });
    hud.balls = new Label({ text: "" });
    hud.best = new Label({ text: "" });
    hud.multiplier = new Gauge({ value: 1, min: 1, max: 5, text: "×1", style: { fill: "gradient", thickness: 24 },
                                 low: 2, high: 4, optimum: 5 });
    hud.power = new Gauge({ value: 0, text: "Lanceur", style: { fill: "gradient", thickness: 24 },
                            low: 0.4, high: 0.8, optimum: 1 });
    hud.tilt = new Gauge({ value: 0, text: "", style: { fill: "gradient", thickness: 24 },
                           low: 0.4, high: 0.7, optimum: 0 });
    updateHud();
    return new Page({
        align: "start",
        justify: "center",
        style: { paddingX: 20, cursor: "none" },
        children: [
            new HBox({
                align: "center",
                children: [
                    sidePanel("SCORE", [hud.score, hud.balls, hud.best]),
                    new VBox({ grow: 1 }),
                    sidePanel("BONUS", [new Label({ text: "Multiplicateur" }), hud.multiplier,
                                        new Label({ text: "Puissance (Bas)" }), hud.power,
                                        new Label({ text: "Secousses (Espace)" }), hud.tilt]),
                ],
                style: { gap: 0 },
                alignSelf: "stretch",
            }),
        ],
    });
}

/**
 * The panels from the game, the texts set only when they changed.
 */
function updateHud() {
    if (hud.score === null || game.demo) {
        return;
    }

    const best = scores.length > 0 ? scores[0].score : 0;
    const texts = [
        [hud.score, String(game.score)],
        [hud.balls, `Billes  ${Math.max(0, game.ballsLeft)}`],
        [hud.best, `Record  ${Math.max(best, game.score)}`],
        [hud.multiplier, `×${game.multiplier}`],
    ];
    for (const [component, text] of texts) {
        if (component.text !== text) {
            component.text = text;
        }
    }

    hud.multiplier.value = game.multiplier;
    hud.power.value = game.chargeLevel();
    hud.tilt.value = game.tiltMeter();
    const tiltText = game.tilted ? "TILT" : "";
    if (hud.tilt.text !== tiltText) {
        hud.tilt.text = tiltText;
    }
}

/**
 * The end of a game: the score, a name to keep it under (its field "name":
 * focused once the page is shown).
 */
function gameOverPage(score) {
    const save = () => {
        const name = field.text.trim() || "Anonyme";
        scores.push({ name, score });
        scores.sort((a, b) => b.score - a.score);
        scores.length = Math.min(scores.length, SCORES_KEPT);
        mode = "menu";
        game.newGame(true);
        ui.show(scoresPage());
    };

    const field = new TextField({ id: "name", placeholder: "Ton nom", maxLength: 14, onSubmit: save });
    return panelPage(380, [
        title("Partie terminée"),
        new Label({ text: `Score : ${score}`, alignSelf: "center" }),
        field,
        new HBox({ justify: "end", children: [
            new Button({ text: "Menu", onClick: backToMenu }),
            new Button({ text: "Enregistrer", onClick: save }),
        ] }),
    ]);
}

// ### Modes #######################################################################

/**
 * A new game, the panels around it.
 */
function startGame() {
    mode = "playing";
    game.newGame(false);
    ui.show(hudPage());
}

/**
 * Back to the menu, the table playing alone again.
 */
function backToMenu() {
    mode = "menu";
    game.newGame(true);
    ui.show(menuPage());
}

/**
 * The pause: a dialog over the frozen table.
 */
function pause() {
    mode = "paused";
    ui.dialog({
        title: "Pause",
        content: "La bille attend.",
        buttons: [
            { text: "Menu", onClick: backToMenu },
            { text: "Reprendre", onClick: () => { mode = "playing"; } },
        ],
        onCancel: () => { mode = "playing"; },
    });
}

// ### Background ##################################################################

/**
 * The room around the table: dark, a purple glow behind it.
 */
function drawBackdrop(g) {
    const resized = backdropSize.width !== g.width || backdropSize.height !== g.height;
    if (backdrop === null || resized) {
        backdrop = newRadialGradient(g.width / 2, g.height / 2, Math.max(g.width, g.height) * 0.7);
        backdrop.addColorStop(0, [0.12, 0.06, 0.2]);
        backdrop.addColorStop(1, [0.02, 0.02, 0.04]);
        backdropSize = { width: g.width, height: g.height };
    }

    g.gradient(backdrop);
    g.rectangle(0, 0, g.width, g.height);
}

/**
 * "TILT" flashing in red across the table while it is tilted.
 */
function drawTilt(g) {
    const shown = game.tilted && Math.floor(game.time * 4) % 2 === 0;
    if (!shown) {
        return;
    }

    const text = "TILT";
    const x = view.x + (TABLE_WIDTH * view.scale - tiltFont.width(text)) / 2;
    const y = view.y + TABLE_HEIGHT * view.scale * 0.55;
    g.font(tiltFont);
    g.color(1, 0.15, 0.2, 0.25);
    g.rectangle(x - 24, y - 8, tiltFont.width(text) + 48, tiltFont.lineHeight + 16, 14);
    g.color(1, 0.25, 0.3);
    g.print(text, x, y);
}

/**
 * The table's place: as high as the window, centered.
 */
function placeTable(g) {
    view.scale = Math.min(g.height / TABLE_HEIGHT, g.width / TABLE_WIDTH);
    view.x = (g.width - TABLE_WIDTH * view.scale) / 2;
    view.y = (g.height - TABLE_HEIGHT * view.scale) / 2;
}

// ### Callbacks ###################################################################

export function load() {
    titleFont = newFont(boldFile, 44);
    scoreFont = newFont(boldFile, 40);
    tiltFont = newFont(boldFile, 72);
    ui = new Ui({ font: newFont(regularFile, 18), titleFont: newFont(boldFile, 22) });
    game = new Game(onGameEvent);
    loadSounds();
    setVolume(settings.volume);
    updateMusic();
    ui.show(menuPage());
}

export function update(dt) {
    // the table runs but while paused or over (the menu's always)
    const running = mode === "menu" || mode === "playing";
    if (!running) {
        return;
    }

    // the player's keys, in a game
    if (mode === "playing") {
        game.setFlipper("left", isKeyDown("left", "left shift", "a", "q"));
        game.setFlipper("right", isKeyDown("right", "right shift", "d"));
        game.setLauncher(isKeyDown("down", "s"));
    }

    game.update(Math.min(dt, 0.033));
    if (mode === "playing") {
        updateHud();
    }
}

export function draw(g) {
    drawBackdrop(g);
    placeTable(g);

    // the table, shaken by a nudge; TILT over it
    const shake = game.shakeOffset();
    g.push();
    g.translate(view.x + shake.x * view.scale, view.y + shake.y * view.scale);
    g.scale(view.scale);
    game.draw(g);
    g.pop();
    drawTilt(g);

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
    // in a game: Escape pauses, Space nudges (the other keys are read in
    // update)
    if (mode === "playing" && key === "escape") {
        pause();
        return;
    }

    if (mode === "playing" && key === "space" && !repeat) {
        game.nudge();
        return;
    }

    if (mode === "playing") {
        return;
    }

    // else the interface; Escape on a page of the menu goes back to it
    const used = ui.keypressed(key, scancode, repeat);
    if (!used && key === "escape" && mode === "menu") {
        ui.show(menuPage());
    }
}

export function textinput(text) {
    ui.textinput(text);
}
