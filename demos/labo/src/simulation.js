/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The signals of the Labo for one image, made again from nothing each time
// (no state carried from an image to the next): from the time of the image,
// both generators over a pre-roll (the filter settles there), then two
// screens of samples; the filter runs on the first channel; the trigger is
// searched in the first screen, and the screen shown starts a division
// before it. The spectrum gets its own samples, at a fixed rate.
import { generate } from "./signals.js";
import { design, run, settlingTime } from "./filter.js";
import { newSpectrum, computeSpectrum, findTrigger } from "./analysis.js";

// The samples across the screen the scope aims at, the fastest and the
// slowest rates it uses (Hz), and the most samples an image computes.
const SCREEN_SAMPLES = 4096;
const MAX_RATE = 10e6;
const MIN_RATE = 192000;
const MAX_SAMPLES = 65536;

// The divisions across the screen, and those shown before the trigger.
export const DIVISIONS_X = 10;
const PRE_TRIGGER_DIVISIONS = 1;

// The spectrum: its size and its rate (Hz).
export const SPECTRUM_SIZE = 4096;
export const SPECTRUM_RATE = 192000;

/**
 * The buffers of the simulation, made once (reused at each image).
 */
export function newSimulation() {
    return {
        first: new Float64Array(MAX_SAMPLES),
        second: new Float64Array(MAX_SAMPLES),
        filtered: new Float64Array(MAX_SAMPLES),
        spectrum: newSpectrum(SPECTRUM_SIZE),
        spectrumFirst: new Float64Array(SPECTRUM_SIZE * 2),
        spectrumSecond: new Float64Array(SPECTRUM_SIZE * 2),
        spectrumFiltered: new Float64Array(SPECTRUM_SIZE * 2),
        levels: [
            new Float64Array(SPECTRUM_SIZE / 2),
            new Float64Array(SPECTRUM_SIZE / 2),
            new Float64Array(SPECTRUM_SIZE / 2),
        ],
        rms: [0, 0, 0],
        spectrumPreRoll: 0,          // the samples before the settled ones
    };
}

/**
 * The samples of the scope at the time 'time' (seconds) for 'settings' (the
 * Labo's: generators, modulation, filter, scope). Returns { start (the
 * first sample shown), count (the samples across the screen), sampleRate,
 * triggered } over the buffers of 'simulation'.
 */
export function simulateScope(simulation, settings, time) {
    // the rate: about SCREEN_SAMPLES across the screen, within the limits
    const screen = settings.scope.timePerDivision * DIVISIONS_X;
    let sampleRate = Math.min(MAX_RATE, Math.max(MIN_RATE, SCREEN_SAMPLES / screen));

    // the pre-roll for the filter, then two screens (the trigger searched in
    // the first), within the buffers: a slower rate when they would not fit
    const settling = Math.min(settlingTime(settings.filter), screen * 4);
    const span = settling + 2 * screen;
    sampleRate = Math.min(sampleRate, MAX_SAMPLES / span);
    const preRoll = Math.ceil(settling * sampleRate);
    const count = Math.max(2, Math.round(screen * sampleRate));
    const total = Math.min(MAX_SAMPLES, preRoll + 2 * count);

    // the signals, from the pre-roll on, and the filtered first channel
    generate(settings.generators, settings.modulation, time - settling, sampleRate, total, simulation.first,
             simulation.second);
    run(design(settings.filter, sampleRate), simulation.first, simulation.filtered, total);

    // the trigger in the first screen after the pre-roll; the screen shown
    // starts PRE_TRIGGER_DIVISIONS before it (free running without one)
    const source = settings.scope.triggerSource === "second" ? simulation.second : simulation.first;
    const before = Math.round(count * PRE_TRIGGER_DIVISIONS / DIVISIONS_X);
    const trigger = findTrigger(source, preRoll + before, preRoll + before + count, settings.scope.triggerLevel,
                                settings.scope.triggerRising);
    const triggered = trigger >= 0;
    const start = triggered ? trigger - before : preRoll;
    return { start, count, sampleRate, triggered };
}

/**
 * One step of the spectra, the work spread over four images (one FFT of
 * 4096 points costs a few milliseconds in JS): step 0 makes the samples of
 * the three signals at the time 'time', steps 1 to 3 the spectrum and the
 * RMS of one of them, into 'simulation.levels' and 'simulation.rms'.
 */
export function stepSpectrum(simulation, settings, time, step) {
    if (step === 0) {
        makeSpectrumSamples(simulation, settings, time);
        return;
    }

    // one signal: its spectrum and its RMS, after the pre-roll
    const signals = [simulation.spectrumFirst, simulation.spectrumSecond, simulation.spectrumFiltered];
    const index = step - 1;
    const settled = signals[index].subarray(simulation.spectrumPreRoll, simulation.spectrumPreRoll + SPECTRUM_SIZE);
    computeSpectrum(simulation.spectrum, settled, simulation.levels[index]);
    simulation.rms[index] = rmsOf(settled);
}

/**
 * The samples of the three signals for the spectra, at SPECTRUM_RATE from
 * the time 'time' on, after a pre-roll that settles the filter.
 */
function makeSpectrumSamples(simulation, settings, time) {
    // the samples at SPECTRUM_RATE: a settled filter needs a pre-roll, at
    // most one more spectrum long
    const preRoll = Math.min(SPECTRUM_SIZE, Math.ceil(settlingTime(settings.filter) * SPECTRUM_RATE));
    const total = preRoll + SPECTRUM_SIZE;
    const start = time - preRoll / SPECTRUM_RATE;
    generate(settings.generators, settings.modulation, start, SPECTRUM_RATE, total, simulation.spectrumFirst,
             simulation.spectrumSecond);
    run(design(settings.filter, SPECTRUM_RATE), simulation.spectrumFirst, simulation.spectrumFiltered, total);
    simulation.spectrumPreRoll = preRoll;
}

/**
 * The RMS of 'samples' (volts).
 */
function rmsOf(samples) {
    let squares = 0;
    for (let i = 0; i < samples.length; i++) {
        squares += samples[i] * samples[i];
    }

    return Math.sqrt(squares / samples.length);
}
