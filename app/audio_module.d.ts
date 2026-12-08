/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * Sound: sounds made from WAV, OGG (Vorbis), MP3 or FLAC files, played as
 * voices (64 at once at most).
 *
 * A voice plays to its end even when the program drops it; every voice stops
 * when the program ends.
 *
 * Sounds in time (a sequencer, a drum machine): {@link time} is the clock of
 * the mix, and `play({ at })` starts a sound at a time of that clock. The mix
 * goes by blocks of about 10 ms, and a sound starts at the block nearest its
 * time: within half a block. Plan the plays a little ahead (100 ms, say),
 * each at its exact time, rather than playing them when the frame comes:
 * a frame comes up to 17 ms late or early, a block much less.
 *
 * @example
 * import { newSound } from "qjsfx/audio";
 * import boomFile from "./boom.wav" with { type: "bytes" };
 * import musicFile from "./music.ogg" with { type: "bytes" };
 *
 * let boom;
 *
 * export function load() {
 *     boom = newSound(boomFile);
 *     newSound(musicFile, { stream: true }).play({ loop: true, volume: 0.5 });
 * }
 *
 * export function keypressed(key) {
 *     if (key === "space") {
 *         boom.play({ pitch: 0.9 + Math.random() * 0.2 });
 *     }
 * }
 *
 * @module qjsfx/audio
 */
declare module "qjsfx/audio" {
    /**
     * How a sound is made.
     */
    interface SoundOptions {
        /**
         * False (default): decoded into memory at once (sound effects).
         * True: decoded while it plays (music, long sounds).
         */
        stream?: boolean;
    }

    /**
     * How a sound is played. Unknown options are refused (TypeError).
     */
    interface PlayOptions {
        /**
         * 0 silent, 1 as recorded (default); more amplifies.
         */
        volume?: number;

        /**
         * -1 left, 0 centered (default), 1 right.
         */
        pan?: number;

        /**
         * A speed ratio, 0.01 to 100 (default 1): 2 plays an octave higher
         * and twice as fast.
         */
        pitch?: number;

        /**
         * Plays again from the start for ever (default false).
         */
        loop?: boolean;

        /**
         * When it starts, seconds of {@link time}'s clock (default: at
         * once). A time past, or too close to come in the next block,
         * starts it at once. Until it starts, the voice plays already for
         * `isPlaying()`, and `stop()` cancels it.
         */
        at?: number;
    }

    /**
     * A sound, made by {@link newSound}: played by `play()`, as many times as
     * wanted, at once.
     */
    class Sound {
        /**
         * Made by {@link newSound} only.
         */
        private constructor();

        /**
         * Its length in seconds; -1 when the file does not say.
         */
        readonly duration: number;

        /**
         * Plays it.
         *
         * @returns the voice playing it.
         * @throws RangeError for a volume below 0, a pan out of -1..1 or a
         *   pitch out of 0.01..100; Error when 64 voices play already.
         */
        play(options?: PlayOptions): Voice;
    }

    /**
     * A sound playing, returned by `Sound.play()`.
     */
    class Voice {
        /**
         * Made by `Sound.play()` only.
         */
        private constructor();

        /**
         * Stops it (nothing when it has ended).
         */
        stop(): void;

        /**
         * True until it ends or is stopped.
         */
        isPlaying(): boolean;

        /**
         * Its volume from now (0 or more).
         *
         * @throws RangeError below 0.
         */
        setVolume(volume: number): void;

        /**
         * Its place from now, -1 left to 1 right.
         *
         * @throws RangeError out of -1..1.
         */
        setPan(pan: number): void;

        /**
         * Its speed ratio from now, 0.01 to 100.
         *
         * @throws RangeError out of 0.01..100.
         */
        setPitch(pitch: number): void;
    }

    /**
     * A sound from the bytes of a WAV, OGG (Vorbis), MP3 or FLAC file, as an
     * import gives them: `import file from "./boom.wav" with { type: "bytes" };`
     *
     * @throws Error with the reason when the file cannot be decoded, or when
     *   there is no sound device; TypeError for an unknown option.
     */
    function newSound(file: Uint8Array, options?: SoundOptions): Sound;

    /**
     * The volume of everything, 0 or more (1 at start).
     *
     * @throws RangeError below 0.
     */
    function setVolume(volume: number): void;

    /**
     * The clock of the mix: seconds of sound mixed since the sound device
     * opened (0 without one). It goes by blocks (about 10 ms) and does not
     * stop between runs; what is heard comes later, by the device's
     * latency. The times of `play({ at })` are on it.
     *
     * @example
     * // a beat every half second, planned 100 ms ahead
     * let next = time() + 0.1;
     * export function update() {
     *     while (next < time() + 0.1) {
     *         tick.play({ at: next });
     *         next += 0.5;
     *     }
     * }
     */
    function time(): number;
}
