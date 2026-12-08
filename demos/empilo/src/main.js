/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Empilo, a demo of qjsfx (user, 2026-12-08: falling blocks of our own, in
// the frame of Rebond): the game (game.js) drawn scaled to the window over a
// background of glowing blocks drifting down, and stdlib/ui around it: a
// menu over the game playing alone, options (volume, music, light theme,
// starting level, the ghost), the HUD (score, level, rows, a gauge to the
// next level), a pause dialog (Escape), the end of a game with a name to
// enter, the best scores of the session. The arrows move, turn and drop the
// piece; Space drops it at once, C keeps it in reserve.
import { newFont, newRadialGradient } from "qjsfx/graphics";
import { isKeyDown } from "qjsfx/input";
import { newSound, setVolume } from "qjsfx/audio";
import {
    Ui, Page, VBox, HBox, Label, Button, Switch, Slider, Dropdown, TextField, List, Gauge, darkTheme, lightTheme,
} from "stdlib/ui";
import { Game, FIELD_WIDTH, FIELD_HEIGHT } from "./game.js";
import { PIECES } from "./pieces.js";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };
import moveFile from "./sounds/move.wav" with { type: "bytes" };
import rotateFile from "./sounds/rotate.wav" with { type: "bytes" };
import dropFile from "./sounds/drop.wav" with { type: "bytes" };
import lockFile from "./sounds/lock.wav" with { type: "bytes" };
import holdFile from "./sounds/hold.wav" with { type: "bytes" };
import clearFile from "./sounds/clear.wav" with { type: "bytes" };
import levelFile from "./sounds/level.wav" with { type: "bytes" };
import overFile from "./sounds/over.wav" with { type: "bytes" };
import musicFile from "./sounds/music.mp3" with { type: "bytes" };

// The starting levels of the options.
const START_LEVELS = [{ name: "1 · Calme", level: 1 }, { name: "5 · Vif", level: 5 }, { name: "10 · Furieux", level: 10 }];

// The note of a clear by its rows: higher the more rows at once.
const CLEAR_PITCHES = [1, 1, 1.125, 1.25, 1.5, 2];

// The volume of each sound.
const VOLUMES = { move: 0.35, rotate: 0.45, drop: 0.7, lock: 0.5, hold: 0.5, clear: 0.8, level: 0.8, over: 0.8 };

// The rows to clear for the next level (as game.js counts them).
const LINES_PER_LEVEL = 10;

// The best scores kept, the blocks of the background.
const SCORES_KEPT = 8;
const MOTE_COUNT = 46;

// What the program shows: "menu" (the game plays alone under the menu's
// pages), "playing", "paused" (the dialog), "over" (the name to enter).
let mode = "menu";

let ui;
let game;
let titleFont;
let sounds;
let musicVoice = null;
const settings = { volume: 0.8, music: true, light: false, start: 0, ghost: true };
const scores = [];

// The background: its blocks drifting down ({ x, y, size, speed, color,
// alpha }; x, y 0..1 of the window, speed in windows a second) and its glow;
// the field's place in the window.
let motes = [];
let glow = null;
let glowSize = { width: 0, height: 0 };
const view = { scale: 1, x: 0, y: 0 };

// The HUD's components, updated from the game.
const hud = { score: null, level: null, lines: null, progress: null };

// ### Sounds ######################################################################

/**
 * The sounds of the game, and the music.
 */
function loadSounds() {
    sounds = {
        move: newSound(moveFile),
        rotate: newSound(rotateFile),
        drop: newSound(dropFile),
        lock: newSound(lockFile),
        hold: newSound(holdFile),
        clear: newSound(clearFile),
        level: newSound(levelFile),
        over: newSound(overFile),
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
 * What the game tells: a sound (in the demo only the clears, softly), the
 * end of a game.
 */
function onGameEvent(name, data) {
    // the sounds: a clear higher the more rows
    const sound = sounds[name];
    const audible = sound !== undefined && (!data.demo || name === "clear");
    const volume = data.demo ? 0.25 : VOLUMES[name];
    if (audible && name === "clear") {
        sound.play({ pitch: CLEAR_PITCHES[data.count], volume });
    } else if (audible) {
        sound.play({ volume });
    }

    // the end
    if (name === "over" && !data.demo) {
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
    const background = [red, green, blue, 0.88];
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
        title("EMPILO"),
        new Label({ text: "Des blocs qui tombent, pour qjsfx", alignSelf: "center", style: { paddingY: 4 } }),
        new Button({ text: "Jouer", onClick: startGame, tooltip: "Flèches, Espace pour lâcher, C pour la réserve" }),
        new Button({ text: "Options", onClick: () => ui.show(optionsPage()) }),
        new Button({ text: "Meilleurs scores", onClick: () => ui.show(scoresPage()) }),
        new Button({ text: "Quitter", onClick: () => ui.confirm("Quitter Empilo ?", { onYes: () => process.exit(0) }) }),
    ]);
}

/**
 * The options: volume, music, light theme, starting level, the ghost.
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
        new Switch({
            text: "Ombre de la pièce",
            checked: settings.ghost,
            onChange: checked => {
                settings.ghost = checked;
                game.showGhost = checked;
            },
        }),
        new Label({ text: "Niveau de départ" }),
        new Dropdown({
            items: START_LEVELS.map(start => start.name),
            selected: settings.start,
            onSelect: index => { settings.start = index; },
        }),
        new Button({ text: "Retour", onClick: () => ui.show(menuPage()) }),
    ]);
}

/**
 * The best scores of the session.
 */
function scoresPage() {
    const lines = scores.length > 0
        ? scores.map((entry, i) => `${i + 1}.  ${entry.name}  —  ${entry.score}  (${entry.lines} lignes)`)
        : ["Aucun score pour l'instant"];
    return panelPage(420, [
        title("Scores"),
        new List({ items: lines, height: 230 }),
        new Button({ text: "Retour", onClick: () => ui.show(menuPage()) }),
    ]);
}

/**
 * The HUD of a game along the top: score, level, rows, the gauge of the
 * rows to the next level.
 */
function hudPage() {
    hud.score = new Label({ text: "", width: 170 });
    hud.level = new Label({ text: "", width: 110 });
    hud.lines = new Label({ text: "", grow: 1 });
    hud.progress = new Gauge({ value: 0, max: LINES_PER_LEVEL, width: 220, text: "Niveau suivant",
                               style: { fill: "gradient", thickness: 22 } });
    updateHud();
    return new Page({
        align: "stretch",
        style: { paddingX: 20, paddingY: 14 },
        children: [new HBox({ align: "center", gap: 18, children: [hud.score, hud.level, hud.lines, hud.progress] })],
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
        [hud.level, `Niveau ${game.level}`],
        [hud.lines, `Lignes ${game.lines}`],
    ];
    for (const [label, text] of texts) {
        if (label.text !== text) {
            label.text = text;
        }
    }

    const progress = game.lines % LINES_PER_LEVEL;
    if (hud.progress.value !== progress) {
        hud.progress.value = progress;
    }
}

/**
 * The end of a game: the score, a name to keep it under (its field "name":
 * focused once the page is shown).
 */
function gameOverPage(score) {
    const lines = game.lines;
    const save = () => {
        const name = field.text.trim() || "Anonyme";
        scores.push({ name, score, lines });
        scores.sort((a, b) => b.score - a.score);
        scores.length = Math.min(scores.length, SCORES_KEPT);
        mode = "menu";
        game.newDemo();
        ui.show(scoresPage());
    };

    const field = new TextField({ id: "name", placeholder: "Ton nom", maxLength: 14, onSubmit: save });
    return panelPage(380, [
        title("Partie terminée"),
        new Label({ text: `Score : ${score}  ·  ${lines} lignes`, alignSelf: "center" }),
        field,
        new HBox({ justify: "end", children: [
            new Button({ text: "Menu", onClick: backToMenu }),
            new Button({ text: "Enregistrer", onClick: save }),
        ] }),
    ]);
}

// ### Modes #######################################################################

/**
 * A new game at the starting level of the options, the HUD over it.
 */
function startGame() {
    mode = "playing";
    game.newGame(false, START_LEVELS[settings.start].level);
    ui.show(hudPage());
}

/**
 * Back to the menu, the game playing alone again.
 */
function backToMenu() {
    mode = "menu";
    game.newDemo();
    ui.show(menuPage());
}

/**
 * The pause: a dialog over the frozen game.
 */
function pause() {
    mode = "paused";
    ui.dialog({
        title: "Pause",
        content: "La partie attend.",
        buttons: [
            { text: "Menu", onClick: backToMenu },
            { text: "Reprendre", onClick: () => { mode = "playing"; } },
        ],
        onCancel: () => { mode = "playing"; },
    });
}

// ### Background ##################################################################

/**
 * A block of the background, at a random place ('top': above the window,
 * to come down into it).
 */
function newMote(top) {
    const piece = PIECES[Math.floor(Math.random() * PIECES.length)];
    return {
        x: Math.random(),
        y: top ? -0.1 : Math.random(),
        size: 10 + Math.random() * 26,
        speed: 0.01 + Math.random() * 0.03,
        color: piece.color,
        alpha: 0.04 + Math.random() * 0.1,
    };
}

/**
 * The blocks of the background, all over the window.
 */
function makeMotes() {
    motes = Array.from({ length: MOTE_COUNT }, () => newMote(false));
}

/**
 * The blocks drift down; one gone below comes back above.
 */
function updateMotes(dt) {
    motes = motes.map(mote => {
        const y = mote.y + mote.speed * dt;
        if (y > 1.1) {
            return newMote(true);
        }

        return { ...mote, y };
    });
}

/**
 * The background: a deep violet glow in the middle, the blocks drifting.
 */
function drawBackground(g) {
    // the glow, made again when the window's size changes
    const resized = glowSize.width !== g.width || glowSize.height !== g.height;
    if (glow === null || resized) {
        glow = newRadialGradient(g.width / 2, g.height * 0.45, Math.max(g.width, g.height) * 0.75);
        glow.addColorStop(0, [0.16, 0.1, 0.3]);
        glow.addColorStop(0.55, [0.06, 0.05, 0.14]);
        glow.addColorStop(1, [0.02, 0.02, 0.05]);
        glowSize = { width: g.width, height: g.height };
    }

    g.gradient(glow);
    g.rectangle(0, 0, g.width, g.height);

    // the blocks
    for (const mote of motes) {
        const [red, green, blue] = mote.color;
        g.color(red, green, blue, mote.alpha);
        g.rectangle(mote.x * g.width, mote.y * g.height, mote.size, mote.size, mote.size * 0.22);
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
    game.font = newFont(boldFile, 14);
    game.textFont = newFont(regularFile, 14);
    game.bigFont = newFont(boldFile, 30);
    loadSounds();
    setVolume(settings.volume);
    updateMusic();
    makeMotes();
    ui.show(menuPage());
}

export function update(dt) {
    const step = Math.min(dt, 0.05);
    updateMotes(step);

    // the game runs but while paused (the grey of its end climbs)
    if (mode === "paused") {
        return;
    }

    const keys = { left: isKeyDown("left"), right: isKeyDown("right"), down: isKeyDown("down") };
    game.update(step, keys);
    updateHud();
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

/**
 * A key of a game: turn, drop, reserve, pause; the others do nothing.
 */
function playKey(key) {
    switch (key) {
        case "up":
        case "x": {
            game.rotate(1);
            break;
        }
        case "z":
        case "w": {
            game.rotate(-1);
            break;
        }
        case "space": {
            game.hardDrop();
            break;
        }
        case "c": {
            game.hold();
            break;
        }
        case "escape": {
            pause();
            break;
        }
        default: {
            break;
        }
    }
}

export function keypressed(key, scancode, repeat) {
    // in a game: its keys, a turn or a drop once a press (not repeated)
    if (mode === "playing") {
        if (!repeat) {
            playKey(key);
        }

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
