/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Declarations the program uses or not: unused and alsoUnused are left out
// by the build (expected-left-out.txt), the others kept.
export function used() {
    return "used";
}

export function unused() {
    return "unused";
}

export function alsoUnused() {
    return "also unused";
}

export class Renamed {
    name() {
        return "renamed";
    }
}

export default function fallback() {
    return "default";
}
