/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx.

/**
 * Globals of every qjsfx program: `console`, the timers, `TextEncoder` /
 * `TextDecoder` (UTF-8 only), `crypto` (random values) and `process`.
 *
 * Besides the standard ECMAScript objects (no browser or Node API), this is
 * all a program finds in `globalThis`. Everything else comes from modules:
 * `qjsfx/...` and `sys/...` (native) and `stdlib/...` (standard library).
 *
 * Output: `console` and `process.stdout` / `process.stderr` go to the qjsfx
 * tool while it runs or debugs the program (`qjsfx run`, `qjsfx debug`),
 * else to the standard streams (the terminal that started it, for a game
 * made into one executable).
 *
 * @module globals
 */

/**
 * Formatted output, one line per call (a subset of the Web / Node console).
 *
 * The arguments are separated by a space: a string is written as it is, any
 * other value is formatted like the QuickJS `qjs` console does. There is no
 * format string: `%s`, `%d`... are written as they are. The line is written
 * in one piece, so lines from different sources never mix.
 */
declare namespace console {
    /**
     * Writes the values on one line of the standard output.
     */
    function log(...values: unknown[]): void;

    /**
     * Same as {@link console.log}: one line of the standard output.
     */
    function info(...values: unknown[]): void;

    /**
     * Same as {@link console.log}: one line of the standard output.
     */
    function debug(...values: unknown[]): void;

    /**
     * Writes the values on one line of the standard ERROR output.
     */
    function warn(...values: unknown[]): void;

    /**
     * Same as {@link console.warn}: one line of the standard error output.
     */
    function error(...values: unknown[]): void;
}

/**
 * Calls `callback(...args)` once, after `delay` milliseconds.
 *
 * The delay is taken in whole milliseconds (the fraction is dropped); like
 * Node, a delay that is NaN, negative or above 2^31-1 ms (about 24.8 days)
 * becomes 1 ms. A pending timer keeps the program alive. An exception thrown
 * by the callback is reported as uncaught: the program then ends with exit
 * code 1.
 *
 * Unlike the Web, `callback` must be a function (a string of code is a
 * TypeError), and unlike Node the id is a plain number.
 *
 * @param callback the function to call.
 * @param delay milliseconds, default 0. Must be a number (TypeError otherwise).
 * @param args the arguments given to the callback.
 * @returns the id of the timer (an integer from 1 up), for {@link clearTimeout}.
 * @throws TypeError if `callback` is not a function or `delay` not a number.
 */
declare function setTimeout<A extends unknown[]>(callback: (...args: A) => void, delay?: number, ...args: A): number;

/**
 * Calls `callback(...args)` every `delay` milliseconds, until
 * {@link clearInterval}.
 *
 * Same rules as {@link setTimeout} for the delay (whole milliseconds; NaN,
 * negative or above 2^31-1 ms becomes 1 ms) and the callback. A running
 * interval keeps the program alive.
 *
 * @param callback the function to call.
 * @param delay milliseconds between two calls, default 0.
 * @param args the arguments given to the callback.
 * @returns the id of the timer (an integer from 1 up).
 * @throws TypeError if `callback` is not a function or `delay` not a number.
 * @example
 * const id = setInterval(() => console.log("tick"), 1000);
 * setTimeout(() => clearInterval(id), 5000);
 */
declare function setInterval<A extends unknown[]>(callback: (...args: A) => void, delay?: number, ...args: A): number;

/**
 * Cancels a timer made by {@link setTimeout} or {@link setInterval} (they
 * share one id space). Accepts anything, like the Web: `undefined`, a value
 * that is not a number or an unknown id does nothing.
 */
declare function clearTimeout(id?: unknown): void;

/**
 * Same as {@link clearTimeout}: cancels a timer made by {@link setInterval}
 * or {@link setTimeout}.
 */
declare function clearInterval(id?: unknown): void;

/**
 * A clock for measures (the web's `performance`, its `now()` only).
 */
declare namespace performance {
    /**
     * Milliseconds since the program started, with a fraction below the
     * millisecond (the clock counts nanoseconds). Monotonic: never goes
     * backwards, unlike `Date.now()`, which follows the wall clock and
     * counts whole milliseconds. The same clock as the `dt` of `update`.
     *
     * @example
     * const begin = performance.now();
     * work();
     * console.log(`${(performance.now() - begin).toFixed(3)} ms`);
     */
    function now(): number;
}

/**
 * Encodes strings into UTF-8 bytes (UTF-8 is the only encoding).
 */
declare class TextEncoder {
    /**
     * A new encoder. Arguments are ignored.
     */
    constructor();

    /**
     * Always `"utf-8"` (read-only).
     */
    readonly encoding: "utf-8";

    /**
     * The UTF-8 bytes of `text` in a new Uint8Array; an empty array without
     * argument. `encodeInto()` does not exist.
     *
     * @throws TypeError if `text` is given and is not a string (no implicit
     * conversion).
     */
    encode(text?: string): Uint8Array;
}

/**
 * Decodes UTF-8 bytes into a string (UTF-8 is the only encoding).
 *
 * Differences with the Web: a byte order mark at the start is KEPT (it
 * becomes U+FEFF), the `fatal` and `ignoreBOM` options are ignored, and
 * there is no streaming. Invalid sequences become U+FFFD.
 */
declare class TextDecoder {
    /**
     * A new decoder.
     *
     * @param label `"utf-8"` (default), `"utf8"` or `"unicode-1-1-utf-8"`,
     * compared without case; surrounding spaces are not accepted.
     * @param options accepted and ignored.
     * @throws RangeError for any other label; TypeError if `label` is given
     * and is not a string (`null` included).
     */
    constructor(label?: string, options?: { fatal?: boolean; ignoreBOM?: boolean });

    /**
     * Always `"utf-8"` (read-only).
     */
    readonly encoding: "utf-8";

    /**
     * The string whose UTF-8 encoding is `bytes`; `""` without argument. A
     * typed array other than a Uint8Array is decoded from its bytes.
     *
     * @throws TypeError if `bytes` is not a typed array or an ArrayBuffer (a
     * DataView or an array of numbers is refused).
     */
    decode(bytes?: ArrayBuffer | Int8Array | Uint8Array | Uint8ClampedArray | Int16Array | Uint16Array | Int32Array
        | Uint32Array | Float16Array | Float32Array | Float64Array | BigInt64Array | BigUint64Array): string;
}

/**
 * Random values, as the Web Crypto API of browsers and Node (only these two
 * functions of it), from the system's source.
 *
 * Note: `import * as crypto from "sys/crypto"` hides this global in that
 * module (the hash functions and `randomBytes()` are there).
 */
declare namespace crypto {
    /**
     * Fills `array` with random bytes, in place, and returns it.
     *
     * @param array an integer typed array (or a view on part of one): its
     *   bytes are filled, whatever its element type.
     * @throws TypeError for anything else: a float array, a DataView, an
     *   ArrayBuffer, a plain array.
     * @throws an Error named `"QuotaExceededError"` above 65536 bytes (as the
     *   web standard).
     */
    function getRandomValues<T extends Int8Array | Uint8Array | Uint8ClampedArray | Int16Array | Uint16Array | Int32Array | Uint32Array | BigInt64Array | BigUint64Array>(array: T): T;

    /**
     * A random UUID of version 4, 36 lowercase characters
     * (`"1b9d6bcd-bbfd-4b2d-9b5d-ab8dfbbd4bed"`).
     */
    function randomUUID(): `${string}-${string}-${string}-${string}-${string}`;
}

/**
 * The running program: its platform, versions, arguments, environment,
 * current folder, output streams, and `exit()` (a subset of Node's
 * `process`, a global as in Node, not a module).
 */
declare namespace process {
    /**
     * The system the program runs on.
     */
    const platform: "win32" | "darwin" | "linux";

    /**
     * Versions, as plain strings: `qjsfx` (the runtime, e.g. `"0.1.0"`),
     * `quickjs` (the engine, e.g. `"2026-06-04"`) and `build`: the build id of
     * the program's package (a hash of its bytecode).
     */
    const versions: { qjsfx: string; quickjs: string; build?: string };

    /**
     * The command line, read once at start:
     *
     * - `qjsfx-run game.qjspkg a b`: `["<path of qjsfx-run>", "game.qjspkg",
     *   "a", "b"]` (the options of qjsfx-run, before the package, are left
     *   out);
     * - a game made into one executable (`qjsfx build --executable`):
     *   `["<path of the executable>", arguments...]`;
     * - a program sent by `qjsfx run` or `qjsfx debug`: `["<path of
     *   qjsfx-run>"]`.
     *
     * On Windows the paths use `/`.
     */
    const argv: string[];

    /**
     * Environment variables, read once at start: changing this object does not
     * change the real environment. A program sees only the variables it was
     * granted (`permissions.env` of the `desktop` section of `qjsfx.json`, or
     * the option `-E` / `--allow-env[=names]` of qjsfx-run); without a grant
     * it is `{}`.
     */
    const env: { [name: string]: string | undefined };

    /**
     * Ends the program with `code` (default 0): the code running now is
     * unwound at once, and no `catch` or `finally` runs; no timer, callback or
     * promise job runs any more. What was written so far is flushed first.
     *
     * qjsfx-run (a game made into one executable too) ends with this exit
     * code, its window closed, even when the qjsfx tool sent the program.
     * Only process.exit closes it: a program stopped by the tool or ended
     * by an error leaves the window open.
     *
     * @param code an integer (TypeError otherwise, a string included).
     */
    function exit(code?: number): never;

    /**
     * The program's current folder, with `/` separators (also on Windows,
     * unlike Node). Relative paths of `sys/fs` resolve against it: the root
     * folder of the program (`rootFolder` of the `desktop` section of
     * `qjsfx.json`, `--qjsfx-root-folder=...` or `QJSFX_ROOT_FOLDER`), else
     * the system's current folder.
     *
     * There is no `chdir()`.
     *
     * @throws Error with a `code` if the system's current folder cannot be read.
     */
    function cwd(): string;

    /**
     * The standard output.
     */
    const stdout: {
        /**
         * Writes `text` as it is (no newline added). Always returns `true`.
         *
         * @throws TypeError if `text` is not a string (bytes are refused).
         */
        write(text: string): true;
    };

    /**
     * The standard error output.
     */
    const stderr: {
        /**
         * Writes `text` as it is (no newline added). Always returns `true`.
         *
         * @throws TypeError if `text` is not a string (bytes are refused).
         */
        write(text: string): true;
    };
}

/**
 * `import.meta` of a qjsfx module.
 */
interface ImportMeta {
    /**
     * The module's name inside its package (its path in the project, e.g.
     * `"src/main.js"`).
     */
    url: string;

    /**
     * True for the main module of the program, false for the modules it
     * imports.
     */
    main: boolean;
}
