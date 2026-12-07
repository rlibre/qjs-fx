/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The output of the player, a windowed application (user, 2026-12-07): on
// Windows it has no console of its own, so a double-click opens only the
// game's window and its output is lost. Launched from a terminal, its output
// goes to that terminal:
//   - redirected by the terminal (> file, a pipe): Windows hands the
//     redirection to the program, kept as it is;
//   - not redirected: the player attaches to the console of the terminal and
//     writes there. The terminal does not wait for a windowed application:
//     its prompt comes back at once and the exit code is not seen
//     ("start /wait" in cmd, "| Out-Host" in PowerShell wait for it).
// Elsewhere nothing to do: the standard streams are the terminal's.
#pragma once

/**
 * Main thread, first thing at start: stdout and stderr to the console of the
 * terminal that started the player, when there is one and they are not
 * redirected (see the top of the file).
 */
void attachTerminalOutput();
