/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A generator of pseudo-random numbers from a seed: the scenes of the
// benchmarks are the same at each run with the same seed (Math.random has
// no seed). Not for cryptography.

/**
 * A function that returns the numbers of the sequence of 'seed' (an integer,
 * taken modulo 2^32), each in [0, 1). mulberry32 (Tommy Ettinger, public
 * domain): small and fast, the same sequence on every machine (integer
 * arithmetic only).
 */
export function newRandom(seed) {
    let state = seed >>> 0;

    return function next() {
        // a step of a Weyl sequence (an odd constant added modulo 2^32)
        state = (state + 0x6d2b79f5) >>> 0;

        // its bits mixed (multiplications modulo 2^32, Math.imul)
        let mixed = state;
        mixed = Math.imul(mixed ^ (mixed >>> 15), mixed | 1);
        mixed ^= mixed + Math.imul(mixed ^ (mixed >>> 7), mixed | 61);
        const bits = (mixed ^ (mixed >>> 14)) >>> 0;

        // 32 bits over 2^32: [0, 1)
        return bits / 4294967296;
    };
}
