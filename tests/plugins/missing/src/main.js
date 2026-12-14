/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A case of tests/run-tests.sh (pluginRefused): a plugin declared and granted, but not in plugins/. Its
// import must fail before load() runs, with the message of
// expected-error.txt.
import { add } from "plugin/test-absent";

export function load() {
    add(1, 2);
}
