/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of the engine changes taken from qjsx on 2026-12-11
// (doc/engine-changes.md): AJ (short integers read without js_atod), AL and
// AM (division and remainder of integers), AO (no dead zone marks a variable
// does not need), AP (fused opcodes). The checks are qjsx's own, in
// numbers.js, tdz.js and fused.js: they run when those modules are
// evaluated, before load(), which gives the count.
import { t } from "./compat.js";
import "./numbers.js";
import "./tdz.js";
import "./fused.js";

export function load() {
    t.done();
}
