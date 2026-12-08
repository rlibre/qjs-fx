/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The sequencer of Cadence: it plays the pattern in a loop, each step at its
// exact time on the clock of the mix (time(), play({ at })), planned AHEAD
// seconds ahead from update(). The steps are sixteenth notes: a step lasts a
// quarter of a beat (60 / tempo seconds); with swing, the odd steps come
// later (the first step of each pair takes 'swing' of the pair, 0.5: even).
// What is planned is also kept for the screen: the step that sounds now,
// the instruments it hits.
import { time } from "qjsfx/audio";
import { INSTRUMENTS, STEPS, emptyPattern } from "./patterns.js";

// How far ahead the steps are planned (seconds): more than a frame and a
// block of the mix, little enough that a change is heard soon.
const AHEAD = 0.1;

// The steps a beat.
const STEPS_PER_BEAT = 4;

export class Sequencer {
    /**
     * A sequencer of 'sounds' (by the key of each instrument), stopped,
     * its pattern empty.
     */
    constructor(sounds) {
        this.sounds = sounds;
        this.pattern = emptyPattern();
        this.tempo = 120;                // beats a minute
        this.swing = 0.5;                // 0.5 (even) to 0.75
        this.volumes = INSTRUMENTS.map(() => 0.8);
        this.tunings = INSTRUMENTS.map(() => 0);   // semitones, up or down
        this.muted = INSTRUMENTS.map(() => false);
        this.solo = INSTRUMENTS.map(() => false);
        this.playing = false;
        this.nextStep = 0;               // the next step to plan
        this.nextGridTime = 0;           // its time without swing (time()'s seconds)
        this.planned = [];               // { step, at, hits, voices }, by time
        this.current = -1;               // the step heard now; -1: none
        this.lastHits = [];              // the instruments the current step hit
    }

    /**
     * Plays from the first step, a little after now.
     */
    start() {
        this.playing = true;
        this.nextStep = 0;
        this.nextGridTime = time() + AHEAD;
        this.planned = [];
    }

    /**
     * Stops: the steps planned and not yet heard are cancelled.
     */
    stop() {
        this.playing = false;
        for (const step of this.planned) {
            step.voices.forEach(voice => voice.stop());
        }

        this.planned = [];
        this.current = -1;
        this.lastHits = [];
    }

    /**
     * The seconds a step lasts at the tempo now.
     */
    stepLength() {
        return 60 / this.tempo / STEPS_PER_BEAT;
    }

    /**
     * True when the instrument 'index' is heard: not muted, and soloed when
     * any instrument is.
     */
    isAudible(index) {
        const anySolo = this.solo.some(soloed => soloed);
        const passesSolo = !anySolo || this.solo[index];
        return passesSolo && !this.muted[index];
    }

    /**
     * Plans the steps due before the clock plus AHEAD, then moves 'current'
     * to the step heard now. Called at each frame.
     */
    update() {
        const now = time();
        if (this.playing) {
            this.planAhead(now);
        }

        // the steps whose time came: the last one is heard now
        while (this.planned.length > 0 && this.planned[0].at <= now) {
            const heard = this.planned.shift();
            this.current = heard.step;
            this.lastHits = heard.hits;
        }
    }

    /**
     * Plans every step whose time comes before 'now' plus AHEAD: its sounds
     * played at that time.
     */
    planAhead(now) {
        while (this.nextGridTime < now + AHEAD) {
            // its time: the grid's, later for an odd step with swing
            const isOdd = this.nextStep % 2 === 1;
            const swingDelay = isOdd ? (this.swing - 0.5) * 2 * this.stepLength() : 0;
            const at = this.nextGridTime + swingDelay;

            // the instruments it hits, played then
            const hits = [];
            const voices = [];
            INSTRUMENTS.forEach((instrument, index) => {
                const isHit = this.pattern[index][this.nextStep] && this.isAudible(index);
                if (!isHit) {
                    return;
                }

                hits.push(index);
                const voice = this.playAt(instrument.key, this.volumes[index], this.tunings[index], at);
                if (voice !== null) {
                    voices.push(voice);
                }
            });

            this.planned.push({ step: this.nextStep, at, hits, voices });

            // the next step
            this.nextStep = (this.nextStep + 1) % STEPS;
            this.nextGridTime += this.stepLength();
        }
    }

    /**
     * The sound 'key' played at 'at' with 'volume', tuned by 'semitones'
     * (played faster or slower: a semitone is a twelfth of an octave, a
     * ratio of 2^(1/12)): its voice, kept until it is heard (to cancel it);
     * null when 64 voices play already (the hit is then left out: long
     * sounds at a fast tempo).
     */
    playAt(key, volume, semitones, at) {
        const pitch = 2 ** (semitones / 12);
        try {
            return this.sounds[key].play({ volume, pitch, at });
        } catch (error) {
            return null;
        }
    }
}
