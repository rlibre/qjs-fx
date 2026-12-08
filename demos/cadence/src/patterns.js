/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The instruments of Cadence and its rhythms ready made. A pattern is a row
// of STEPS steps (sixteenth notes: 4 a beat, one bar) per instrument, true
// where it sounds. The rhythms are written as text, one line per
// instrument: "x" a hit, "." a rest.

// The steps of a pattern.
export const STEPS = 16;

// The instruments, in the order of the rows: their name, their color (a
// lit step).
export const INSTRUMENTS = [
    { key: "kick", name: "Grosse caisse", color: [0.95, 0.35, 0.25] },
    { key: "snare", name: "Caisse claire", color: [0.98, 0.6, 0.2] },
    { key: "clap", name: "Clap", color: [0.98, 0.82, 0.25] },
    { key: "hatClosed", name: "Charleston fermé", color: [0.55, 0.85, 0.35] },
    { key: "hatOpen", name: "Charleston ouvert", color: [0.3, 0.8, 0.7] },
    { key: "tomLow", name: "Tom grave", color: [0.35, 0.6, 0.95] },
    { key: "tomHigh", name: "Tom aigu", color: [0.6, 0.5, 0.95] },
    { key: "cowbell", name: "Cloche", color: [0.9, 0.45, 0.8] },
];

// The rhythms ready made: their name, their tempo (beats a minute), their
// swing (the share of a pair of steps the first one takes, 0.5 to 0.75),
// one line per instrument, missing ones silent.
export const RHYTHMS = [
    {
        name: "House",
        tempo: 124,
        swing: 0.5,
        lines: {
            kick: "x...x...x...x...",
            clap: "....x.......x...",
            hatClosed: "xx.xxx.xxx.xxx.x",
            hatOpen: "..x...x...x...x.",
        },
    },
    {
        name: "Hip-hop",
        tempo: 90,
        swing: 0.6,
        lines: {
            kick: "x......xx.x.....",
            snare: "....x.......x...",
            hatClosed: "x.x.x.x.x.x.x...",
            hatOpen: "..............x.",
        },
    },
    {
        name: "Breakbeat",
        tempo: 112,
        swing: 0.54,
        lines: {
            kick: "x.x.......xx....",
            snare: "....x..x.x..x..x",
            hatClosed: "x.x.x.x.x.x.x.x.",
            tomLow: "...............x",
        },
    },
    {
        // the surdo's dotted beat on the kick, the clave of the bossa nova
        // (over the bar) on the cowbell, a shaker on the closed hi-hat
        name: "Bossa-nova",
        tempo: 128,
        swing: 0.5,
        lines: {
            kick: "x..xx..xx..xx..x",
            hatClosed: "xxxxxxxxxxxxxxxx",
            cowbell: "x..x..x...x..x..",
        },
    },
    {
        name: "Électro",
        tempo: 118,
        swing: 0.5,
        lines: {
            kick: "x......x..x.....",
            snare: "....x.......x...",
            clap: "............x...",
            hatClosed: "x.x.x.x.x.x.x.x.",
            cowbell: "..x..x....x..x..",
        },
    },
    {
        name: "Disco",
        tempo: 120,
        swing: 0.5,
        lines: {
            kick: "x...x...x...x...",
            snare: "....x.......x...",
            hatClosed: "x...x...x...x...",
            hatOpen: "..x...x...x...x.",
            tomHigh: "..........x.x...",
            tomLow: ".............x.x",
        },
    },
];

// How likely each instrument sounds on a step of a pattern drawn at random,
// as a share; the kick always on the first step, the snare on the 2nd and
// 4th beats.
const CHANCES = {
    kick: 0.25,
    snare: 0.08,
    clap: 0.06,
    hatClosed: 0.55,
    hatOpen: 0.1,
    tomLow: 0.06,
    tomHigh: 0.06,
    cowbell: 0.05,
};

/**
 * An empty pattern: a row of STEPS falses per instrument.
 */
export function emptyPattern() {
    return INSTRUMENTS.map(() => new Array(STEPS).fill(false));
}

/**
 * The pattern of a rhythm ready made (its lines read).
 */
export function patternOf(rhythm) {
    return INSTRUMENTS.map(instrument => {
        const line = rhythm.lines[instrument.key] ?? "";
        return Array.from({ length: STEPS }, (_, step) => line[step] === "x");
    });
}

/**
 * A pattern drawn at random, by CHANCES, that keeps a beat: the kick on
 * the first step, the snare on the 2nd and 4th beats.
 */
export function randomPattern() {
    const pattern = INSTRUMENTS.map(instrument => {
        const chance = CHANCES[instrument.key];
        return Array.from({ length: STEPS }, () => Math.random() < chance);
    });

    const kick = INSTRUMENTS.findIndex(instrument => instrument.key === "kick");
    const snare = INSTRUMENTS.findIndex(instrument => instrument.key === "snare");
    pattern[kick][0] = true;
    pattern[snare][4] = true;
    pattern[snare][12] = true;
    return pattern;
}
