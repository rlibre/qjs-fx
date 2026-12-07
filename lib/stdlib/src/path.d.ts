/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * Paths, as Node's `path` (POSIX flavour): the same names and behaviour,
 * with `/` as the separator everywhere. On Windows a `\` is taken as a `/`,
 * and a drive (`C:/`) starts an absolute path; long paths (`\\?\...`) and
 * device paths (`\\.\COM10`) are left as they are.
 *
 * Every function throws a TypeError when a path is not a string.
 *
 * @example
 * import { join, basename } from "stdlib/path";
 * join("saves", "slot1", "..", "slot2.json");   // "saves/slot2.json"
 * basename("saves/slot2.json", ".json");        // "slot2"
 *
 * @module stdlib/path
 */
declare module "stdlib/path" {
    /**
     * The separator of path segments: always `"/"`.
     */
    const sep: "/";

    /**
     * The separator of paths in a list (as in PATH): `";"` on Windows, `":"`
     * elsewhere.
     */
    const delimiter: ";" | ":";

    /**
     * Resolves `.` and `..`, collapses repeated separators, keeps a trailing
     * `/`; `"."` for an empty path.
     */
    function normalize(path: string): string;

    /**
     * True for a path from a root: `/...`, or on Windows `C:/...` (`C:dir`
     * is not absolute).
     */
    function isAbsolute(path: string): boolean;

    /**
     * The non-empty parts joined by `/`, normalized; `"."` when there is
     * nothing to join.
     */
    function join(...paths: string[]): string;

    /**
     * An absolute path, without a trailing `/`: the parts from right to left
     * until one is absolute, else from the current folder.
     */
    function resolve(...paths: string[]): string;

    /**
     * The path without its last segment (`"."` when there is none).
     */
    function dirname(path: string): string;

    /**
     * The last segment, without `extension` if it ends it (and is not the
     * whole name).
     */
    function basename(path: string, extension?: string): string;

    /**
     * The last segment from its last `.` (`".json"`); `""` when it has none
     * or only a leading one (`".bashrc"`).
     */
    function extname(path: string): string;

    /**
     * The path that leads from `from` to `to` (both resolved first).
     */
    function relative(from: string, to: string): string;

    /**
     * Every function and constant above, as one object (`import path from
     * "stdlib/path"`).
     */
    const path: {
        sep: typeof sep;
        delimiter: typeof delimiter;
        normalize: typeof normalize;
        isAbsolute: typeof isAbsolute;
        join: typeof join;
        resolve: typeof resolve;
        dirname: typeof dirname;
        basename: typeof basename;
        extname: typeof extname;
        relative: typeof relative;
    };
    export default path;
}
