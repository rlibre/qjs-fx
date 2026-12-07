/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Usine, a demo of qjsfx (user, 2026-12-07: a platformer of our own, a
// robot in a factory): the game (game.js) drawn scaled to the window over a
// dark factory, and stdlib/ui around it: a menu over the drums rolling
// alone, options (volume, music, light theme), the HUD (score, level, lives,
// the time in a gradient gauge; the mouse hidden over it), a pause dialog
// (Escape), the end of a game with a name to enter, the best scores of the
// session. Arrows (or Q/A, D, Z/W, S) to run and climb, Space to jump.
import { newFont, newLinearGradient } from "qjsfx/graphics";
import { isKeyDown } from "qjsfx/input";
import { newSound, setVolume } from "qjsfx/audio";
import { Ui, Page, VBox, HBox, Label, Button, Switch, Slider, TextField, List, Gauge, darkTheme, lightTheme } from "stdlib/ui";
import { Game, LEVEL_SECONDS } from "./game.js";
import { FIELD_WIDTH, FIELD_HEIGHT } from "./world.js";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };
import jumpFile from "./sounds/jump.wav" with { type: "bytes" };
import landFile from "./sounds/land.wav" with { type: "bytes" };
import boltFile from "./sounds/bolt.wav" with { type: "bytes" };
import overFile from "./sounds/over.wav" with { type: "bytes" };
import hitFile from "./sounds/hit.wav" with { type: "bytes" };
import shieldFile from "./sounds/shield.wav" with { type: "bytes" };
import smashFile from "./sounds/smash.wav" with { type: "bytes" };
import dropFile from "./sounds/drop.wav" with { type: "bytes" };
import winFile from "./sounds/win.wav" with { type: "bytes" };
import musicFile from "./sounds/music.mp3" with { type: "bytes" };

// The best scores kept.
const SCORES_KEPT = 8;

// What the program shows: "menu" (the drums roll under the menu's pages),
// "playing", "paused" (the dialog), "over" (the name to enter).
let mode = "menu";

let ui;
let game;
let titleFont;
let sounds;
let musicVoice = null;
let background = null;
let backgroundHeight = 0;
const settings = { volume: 0.8, music: true, light: false };
const scores = [];
const view = { scale: 1, x: 0, y: 0 };

// The HUD's components, updated from the game.
const hud = { score: null, level: null, lives: null, time: null };

// ### Sounds ######################################################################

/**
 * The sounds of the game, and the music.
 */
function loadSounds() {
    sounds = {
        jump: newSound(jumpFile),
        land: newSound(landFile),
        bolt: newSound(boltFile),
        over: newSound(overFile),
        hit: newSound(hitFile),
        shield: newSound(shieldFile),
        smash: newSound(smashFile),
        drop: newSound(dropFile),
        win: newSound(winFile),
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
 * What the game tells: a sound (in the demo only the drums, softly), the
 * HUD, the end of a game.
 */
function onGameEvent(name, data) {
    const sound = sounds[name];
    const audible = sound !== undefined && (!data.demo || name === "drop");
    if (audible) {
        sound.play({ volume: data.demo ? 0.15 : 0.7, pitch: name === "land" ? 0.9 + Math.random() * 0.2 : 1 });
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
    return { background: color, radius: 18, paddingX: 36, paddingY: 28 };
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
 * The menu, over the drums rolling alone.
 */
function menuPage() {
    return panelPage(360, [
        title("USINE"),
        new Label({ text: "Monte jusqu'à la batterie", alignSelf: "center", style: { paddingY: 4 } }),
        new Button({ text: "Jouer", onClick: startGame,
                     tooltip: "Flèches pour courir et grimper, Espace pour sauter" }),
        new Button({ text: "Options", onClick: () => ui.show(optionsPage()) }),
        new Button({ text: "Meilleurs scores", onClick: () => ui.show(scoresPage()) }),
        new Button({ text: "Quitter", onClick: () => ui.confirm("Quitter Usine ?", { onYes: () => process.exit(0) }) }),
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
 * The HUD of a game: score, level, the time gauge, lives; the mouse hidden.
 */
function hudPage() {
    hud.score = new Label({ text: "", width: 150 });
    hud.level = new Label({ text: "", grow: 1 });
    hud.lives = new Label({ text: "", width: 90 });
    hud.time = new Gauge({ value: LEVEL_SECONDS, max: LEVEL_SECONDS, width: 220, text: "",
                           low: LEVEL_SECONDS * 0.25, high: LEVEL_SECONDS * 0.5, optimum: LEVEL_SECONDS,
                           style: { fill: "gradient", thickness: 22 } });
    updateHud();
    return new Page({
        align: "stretch",
        style: { paddingX: 20, paddingY: 14, cursor: "none" },
        children: [new HBox({ align: "center", gap: 18, children: [hud.score, hud.level, hud.time, hud.lives] })],
    });
}

/**
 * The HUD from the game, the texts set only when they changed.
 */
function updateHud() {
    if (hud.score === null || game.demo) {
        return;
    }

    const seconds = Math.ceil(game.timeLeft);
    const texts = [
        [hud.score, `Score  ${game.score}`],
        [hud.level, `Niveau ${game.level + 1}`],
        [hud.lives, `Vies  ${Math.max(0, game.lives)}`],
        [hud.time, `Temps ${seconds}`],
    ];
    for (const [component, text] of texts) {
        if (component.text !== text) {
            component.text = text;
        }
    }

    hud.time.value = game.timeLeft;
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
 * A new game, the HUD over it.
 */
function startGame() {
    mode = "playing";
    game.newGame(false);
    ui.show(hudPage());
}

/**
 * Back to the menu, the drums rolling alone again.
 */
function backToMenu() {
    mode = "menu";
    game.newGame(true);
    ui.show(menuPage());
}

/**
 * The pause: a dialog over the frozen game.
 */
function pause() {
    mode = "paused";
    ui.dialog({
        title: "Pause",
        content: "L'usine attend.",
        buttons: [
            { text: "Menu", onClick: backToMenu },
            { text: "Reprendre", onClick: () => { mode = "playing"; } },
        ],
        onCancel: () => { mode = "playing"; },
    });
}

// ### Background ##################################################################

/**
 * The background: a dark gradient from the roof to the floor, made again
 * when the window's height changes.
 */
function drawBackground(g) {
    if (background === null || backgroundHeight !== g.height) {
        background = newLinearGradient(0, 0, 0, g.height);
        background.addColorStop(0, [0.05, 0.06, 0.09]);
        background.addColorStop(0.7, [0.1, 0.09, 0.13]);
        background.addColorStop(1, [0.17, 0.11, 0.1]);
        backgroundHeight = g.height;
    }

    g.gradient(background);
    g.rectangle(0, 0, g.width, g.height);
}

/**
 * The field's place: as large as the window holds, centered.
 */
function placeField(g) {
    view.scale = Math.min(g.width / FIELD_WIDTH, g.height / FIELD_HEIGHT);
    view.x = (g.width - FIELD_WIDTH * view.scale) / 2;
    view.y = (g.height - FIELD_HEIGHT * view.scale) / 2;
}

// ### Callbacks ###################################################################

export function load() {
    titleFont = newFont(boldFile, 44);
    ui = new Ui({ font: newFont(regularFile, 18), titleFont: newFont(boldFile, 22) });
    game = new Game(onGameEvent);
    loadSounds();
    setVolume(settings.volume);
    updateMusic();
    ui.show(menuPage());
}

export function update(dt) {
    // the game runs but while paused or over (the drums of the menu always)
    const running = mode === "menu" || mode === "playing";
    if (!running) {
        return;
    }

    const keys = {
        left: isKeyDown("left", "a", "q"),
        right: isKeyDown("right", "d"),
        up: isKeyDown("up", "w", "z"),
        down: isKeyDown("down", "s"),
    };
    game.update(Math.min(dt, 0.05), keys);

    // the time of the HUD, every frame
    if (mode === "playing") {
        updateHud();
    }
}

export function draw(g) {
    drawBackground(g);
    placeField(g);

    g.push();
    g.translate(view.x, view.y);
    g.scale(view.scale);
    game.draw(g);
    g.pop();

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
    // in a game: Space jumps, Escape pauses
    if (mode === "playing" && key === "space") {
        game.jump();
        return;
    }

    if (mode === "playing" && key === "escape") {
        pause();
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
