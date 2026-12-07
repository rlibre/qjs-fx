/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Rebond, a demo of qjsfx (user, 2026-12-07: "petite démo d'interface un peu
// sexy", a brick breaker of our own): the game (game.js) drawn scaled to the
// window over a starry background, and stdlib/ui around it: a menu over the
// game playing alone, options (volume, music, light theme, speed), the HUD
// (score, level, lives, a combo gauge in a gradient), a pause dialog
// (Escape), the end of a game with a name to enter, the best scores of the
// session. The mouse or the arrows move the paddle; a click or Space
// launches the ball.
import { newFont, newRadialGradient } from "qjsfx/graphics";
import { isKeyDown, setMouseConfined } from "qjsfx/input";
import { newSound, setVolume } from "qjsfx/audio";
import {
    Ui, Page, VBox, HBox, Label, Button, Switch, Slider, Dropdown, TextField, List, Gauge, darkTheme, lightTheme,
} from "stdlib/ui";
import { Game, FIELD_WIDTH, FIELD_HEIGHT } from "./game.js";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };
import paddleFile from "./sounds/paddle.wav" with { type: "bytes" };
import wallFile from "./sounds/wall.wav" with { type: "bytes" };
import brickFile from "./sounds/brick.wav" with { type: "bytes" };
import hardFile from "./sounds/hard.wav" with { type: "bytes" };
import bonusFile from "./sounds/bonus.wav" with { type: "bytes" };
import loseFile from "./sounds/lose.wav" with { type: "bytes" };
import levelFile from "./sounds/level.wav" with { type: "bytes" };
import musicFile from "./sounds/music.mp3" with { type: "bytes" };

// The ball's speeds of the options (pixels a second), the one at start.
const SPEEDS = [{ name: "Lente", speed: 420 }, { name: "Normale", speed: 520 }, { name: "Rapide", speed: 640 }];

// The notes of the bricks by row: a pentatonic scale over the brick's sound.
const ROW_PITCHES = [2, 5 / 3, 3 / 2, 5 / 4, 9 / 8, 1, 5 / 6, 3 / 4];

// The best scores kept, and the stars of the background.
const SCORES_KEPT = 8;
const STAR_COUNT = 90;

// What the program shows: "menu" (the game plays alone under the menu's
// pages), "playing", "paused" (the dialog), "over" (the name to enter).
let mode = "menu";

let ui;
let game;
let titleFont;
let sounds;
let musicVoice = null;
const settings = { volume: 0.8, music: true, light: false, speed: 1 };
const scores = [];

// The background: its stars ({ x, y, size, phase }, 0..1 of the window) and
// its glow; the field's place in the window (fieldScale, fieldX, fieldY).
let stars = [];
let glow = null;
let glowSize = { width: 0, height: 0 };
const view = { scale: 1, x: 0, y: 0 };

// The HUD's components, updated from the game.
const hud = { score: null, level: null, lives: null, combo: null };

// ### Sounds ######################################################################

/**
 * The sounds of the game, and the music.
 */
function loadSounds() {
    sounds = {
        paddle: newSound(paddleFile),
        wall: newSound(wallFile),
        brick: newSound(brickFile),
        hard: newSound(hardFile),
        bonus: newSound(bonusFile),
        lose: newSound(loseFile),
        level: newSound(levelFile),
        music: newSound(musicFile, { stream: true }),
    };
}

/**
 * The music playing while the option says so.
 */
function updateMusic() {
    const playing = musicVoice !== null && musicVoice.isPlaying();
    if (settings.music && !playing) {
        musicVoice = sounds.music.play({ loop: true, volume: 0.35 });
    } else if (!settings.music && playing) {
        musicVoice.stop();
        musicVoice = null;
    }
}

/**
 * What the game tells: a sound (none in the demo but the level's), the HUD,
 * the end of a game.
 */
function onGameEvent(name, data) {
    // the sounds of a real game
    const sound = sounds[name];
    const audible = sound !== undefined && (!data.demo || name === "level");
    if (audible && name === "brick") {
        sound.play({ pitch: ROW_PITCHES[data.row % ROW_PITCHES.length], volume: 0.8 });
    } else if (audible) {
        sound.play({ volume: data.demo ? 0.3 : 0.8 });
    }

    // the HUD, the end
    if (!data.demo) {
        updateHud();
    }

    if (name === "over" && !data.demo) {
        mode = "over";
        setMouseConfined(false);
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
    const background = [red, green, blue, 0.86];
    return { background, radius: 18, paddingX: 36, paddingY: 28 };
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
 * The menu, over the game playing alone.
 */
function menuPage() {
    return panelPage(340, [
        title("REBOND"),
        new Label({ text: "Un casse-briques pour qjsfx", alignSelf: "center", style: { paddingY: 4 } }),
        new Button({ text: "Jouer", onClick: startGame, tooltip: "Souris ou flèches, clic ou Espace pour lancer" }),
        new Button({ text: "Options", onClick: () => ui.show(optionsPage()) }),
        new Button({ text: "Meilleurs scores", onClick: () => ui.show(scoresPage()) }),
        new Button({ text: "Quitter", onClick: () => ui.confirm("Quitter Rebond ?", { onYes: () => process.exit(0) }) }),
    ]);
}

/**
 * The options: volume, music, light theme, speed of the ball.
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
        new Label({ text: "Vitesse de la balle" }),
        new Dropdown({
            items: SPEEDS.map(speed => speed.name),
            selected: settings.speed,
            onSelect: index => { settings.speed = index; },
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
 * The HUD of a game: score, level, lives, the combo gauge, along the top;
 * the mouse hidden over it (the paddle follows it).
 */
function hudPage() {
    hud.score = new Label({ text: "", width: 150 });
    hud.level = new Label({ text: "", grow: 1 });
    hud.lives = new Label({ text: "", width: 110 });
    hud.combo = new Gauge({ value: 0, max: 12, width: 200, text: "", style: { fill: "gradient", thickness: 22 },
                            low: 3, high: 7, optimum: 12 });
    updateHud();
    return new Page({
        align: "stretch",
        style: { paddingX: 20, paddingY: 14, cursor: "none" },
        children: [new HBox({ align: "center", gap: 18, children: [hud.score, hud.level, hud.combo, hud.lives] })],
    });
}

/**
 * The HUD from the game, the texts set only when they changed (a text set
 * lays the page out again).
 */
function updateHud() {
    if (hud.score === null || game.demo) {
        return;
    }

    const texts = [
        [hud.score, `Score  ${game.score}`],
        [hud.level, `Niveau ${game.levelIndex + 1} · ${game.levelName}`],
        [hud.lives, `Vies  ${Math.max(0, game.lives)}`],
    ];
    for (const [label, text] of texts) {
        if (label.text !== text) {
            label.text = text;
        }
    }

    hud.combo.value = Math.min(game.combo, 12);
    const comboText = game.combo > 1 ? `Combo ×${game.combo}` : "Combo";
    if (hud.combo.text !== comboText) {
        hud.combo.text = comboText;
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
        game.newGame(true, SPEEDS[settings.speed].speed);
        ui.show(scoresPage());
    };

    const field = new TextField({ id: "name", placeholder: "Ton nom", maxLength: 14, onSubmit: save });
    const page = panelPage(380, [
        title("Partie terminée"),
        new Label({ text: `Score : ${score}`, alignSelf: "center" }),
        field,
        new HBox({ justify: "end", children: [
            new Button({ text: "Menu", onClick: backToMenu }),
            new Button({ text: "Enregistrer", onClick: save }),
        ] }),
    ]);
    return page;
}

// ### Modes #######################################################################

/**
 * A new game, the HUD over it.
 */
function startGame() {
    resume();
    game.newGame(false, SPEEDS[settings.speed].speed);
    ui.show(hudPage());
}

/**
 * The game playing, the mouse kept in the window (hidden over the HUD: it
 * would get lost out of it).
 */
function resume() {
    mode = "playing";
    setMouseConfined(true);
}

/**
 * Back to the menu, the game playing alone again.
 */
function backToMenu() {
    mode = "menu";
    setMouseConfined(false);
    game.newGame(true, SPEEDS[settings.speed].speed);
    ui.show(menuPage());
}

/**
 * The pause: a dialog over the frozen game, the mouse free.
 */
function pause() {
    mode = "paused";
    setMouseConfined(false);
    ui.dialog({
        title: "Pause",
        content: "La partie attend.",
        buttons: [
            { text: "Menu", onClick: backToMenu },
            { text: "Reprendre", onClick: resume },
        ],
        onCancel: resume,
    });
}

// ### Background ##################################################################

/**
 * The stars, at random places.
 */
function makeStars() {
    stars = Array.from({ length: STAR_COUNT }, () => ({
        x: Math.random(),
        y: Math.random(),
        size: 0.6 + Math.random() * 1.6,
        phase: Math.random() * Math.PI * 2,
    }));
}

/**
 * The background: a deep blue glow in the middle, the stars twinkling.
 */
function drawBackground(g) {
    // the glow, made again when the window's size changes
    const resized = glowSize.width !== g.width || glowSize.height !== g.height;
    if (glow === null || resized) {
        glow = newRadialGradient(g.width / 2, g.height * 0.4, Math.max(g.width, g.height) * 0.75);
        glow.addColorStop(0, [0.11, 0.14, 0.3]);
        glow.addColorStop(0.6, [0.05, 0.06, 0.13]);
        glow.addColorStop(1, [0.02, 0.02, 0.05]);
        glowSize = { width: g.width, height: g.height };
    }

    g.gradient(glow);
    g.rectangle(0, 0, g.width, g.height);

    // the stars
    const time = Date.now() / 1000;
    for (const star of stars) {
        const twinkle = 0.35 + 0.35 * Math.sin(time * 1.7 + star.phase);
        g.color(0.85, 0.9, 1, twinkle);
        g.circle(star.x * g.width, star.y * g.height, star.size);
    }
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
    game.font = newFont(boldFile, 13);
    loadSounds();
    setVolume(settings.volume);
    updateMusic();
    makeStars();
    ui.show(menuPage());
}

export function update(dt) {
    // the game runs but while paused or over (the demo always)
    const running = mode === "menu" || mode === "playing";
    if (!running) {
        return;
    }

    const keys = { left: isKeyDown("left", "a", "q"), right: isKeyDown("right", "d") };
    game.update(Math.min(dt, 0.05), keys);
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
    // the interface first; else the paddle follows the mouse
    const used = ui.mousemoved(x, y);
    if (!used && mode === "playing") {
        game.movePaddleTo((x - view.x) / view.scale);
    }
}

export function mousepressed(x, y, button) {
    const used = ui.mousepressed(x, y, button);
    if (!used && mode === "playing") {
        game.launch();
    }
}

export function mousereleased(x, y, button) {
    ui.mousereleased(x, y, button);
}

export function wheelmoved(dx, dy) {
    ui.wheelmoved(dx, dy);
}

export function keypressed(key, scancode, repeat) {
    // in a game: Space launches, Escape pauses
    if (mode === "playing" && key === "space") {
        game.launch();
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
