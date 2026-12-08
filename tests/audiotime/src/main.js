/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of the clock of the mix and of the plays in time (time(), play({ at
// }), app/audio_module.cpp, 2026-12-08): the clock moves on, a play to come
// is pending (playing for isPlaying(), cancelled by stop()), starts near its
// time and ends; a time past plays at once. The sound is a short WAV made
// here, played at volume 0 (nothing heard). Needs a sound device.
import { newSound, time } from "qjsfx/audio";
import { Tests } from "test/assert";

const t = new Tests("audiotime");

// The sound: its length, its rate (seconds, frames a second).
const SOUND_LENGTH = 0.05;
const RATE = 44100;

// When the planned plays start, after the clock at the start of the test
// (seconds), and the margin of the checks around them (blocks of ~10 ms,
// frames of ~17 ms).
const PLANNED = 0.4;
const MARGIN = 0.1;

let sound;
let start;
let planned;
let cancelled;
let checkedBefore = false;

/**
 * The bytes of a WAV file of 'seconds' of silence, 16-bit mono.
 */
function silentWav(seconds) {
    const frames = Math.round(seconds * RATE);
    const dataSize = frames * 2;
    const bytes = new Uint8Array(44 + dataSize);
    const view = new DataView(bytes.buffer);
    const text = (at, value) => {
        for (let i = 0; i < value.length; i++) {
            bytes[at + i] = value.charCodeAt(i);
        }
    };

    // RIFF header, "fmt " (PCM, 1 channel, RATE, 16 bits), "data"
    text(0, "RIFF");
    view.setUint32(4, 36 + dataSize, true);
    text(8, "WAVE");
    text(12, "fmt ");
    view.setUint32(16, 16, true);
    view.setUint16(20, 1, true);
    view.setUint16(22, 1, true);
    view.setUint32(24, RATE, true);
    view.setUint32(28, RATE * 2, true);
    view.setUint16(32, 2, true);
    view.setUint16(34, 16, true);
    text(36, "data");
    view.setUint32(40, dataSize, true);
    return bytes;
}

export function load() {
    sound = newSound(silentWav(SOUND_LENGTH));
    start = time();
    t.check("time() is a number, 0 or more", typeof start === "number" && start >= 0);

    // a play to come: pending, so playing for isPlaying()
    planned = sound.play({ volume: 0, at: start + PLANNED });
    t.check("a play to come is playing", planned.isPlaying());

    // another, cancelled before its time
    cancelled = sound.play({ volume: 0, at: start + PLANNED });
    cancelled.stop();
    t.check("stop() cancels a play to come", !cancelled.isPlaying());

    // a time past: at once
    const past = sound.play({ volume: 0, at: start - 1 });
    t.check("a time past plays at once", past.isPlaying());

    // the option checked as the others
    t.throws("at must be a number", () => sound.play({ at: "soon" }), "TypeError");
}

export function update() {
    const elapsed = time() - start;

    // before its time, still pending
    if (!checkedBefore && elapsed > PLANNED - MARGIN) {
        checkedBefore = true;
        t.check("the clock moves on", elapsed > 0);
        t.check("still pending before its time", planned.isPlaying());
        t.check("the cancelled one stays silent", !cancelled.isPlaying());
    }

    // after its time and its length: it started and ended
    if (elapsed > PLANNED + SOUND_LENGTH + MARGIN) {
        t.check("started near its time and ended", !planned.isPlaying());
        t.done();
    }
}
