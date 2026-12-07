/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Names imported then exported again (the case that broke at run time: an
// import kept while its declaration was left out), renamed with 'as', and a
// default import exported again by its name.
import fallback, { unused, used, Renamed as Other, alsoUnused } from "./lib.js";

export { used, unused, Other, alsoUnused, fallback };
