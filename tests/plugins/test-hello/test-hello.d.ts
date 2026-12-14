/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * The plugin of the tests "test-hello" (tests/plugins/test-hello).
 */
declare module "plugin/test-hello" {
    /**
     * The sum of two numbers.
     */
    function add(a: number, b: number): number;

    /**
     * "hello, <name>".
     */
    function greet(name: string): string;

    /**
     * Throws a RangeError.
     */
    function fail(): never;

    /**
     * How many programs ended since the plugin was loaded.
     */
    function endedPrograms(): number;

    /**
     * A counter.
     */
    class Counter {
        constructor(start: number);

        /**
         * The count.
         */
        readonly value: number;

        /**
         * One more; returns the new count.
         */
        increment(): number;
    }
}
