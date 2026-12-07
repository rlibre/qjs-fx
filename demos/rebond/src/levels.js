/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The levels of Rebond, drawn as text: a row of 12 characters a row of
// bricks. "." no brick, "1" to "3" the hits a brick takes, "#" a brick that
// never breaks (a level is cleared without them).
export const LEVELS = [
    {
        name: "Vague",
        rows: [
            "............",
            "111111111111",
            "111111111111",
            "112211112211",
            "111111111111",
            "111111111111",
        ],
    },
    {
        name: "Pyramide",
        rows: [
            ".....11.....",
            "....1221....",
            "...122221...",
            "..12233221..",
            ".1223333221.",
            "122333333221",
        ],
    },
    {
        name: "Colonnes",
        rows: [
            "1.1.1..1.1.1",
            "2.2.2..2.2.2",
            "3#3#3..3#3#3",
            "2.2.2..2.2.2",
            "1.1.1..1.1.1",
            "111111111111",
        ],
    },
    {
        name: "Losange",
        rows: [
            ".....33.....",
            "....3223....",
            "...321123...",
            "..32111123..",
            "...321123...",
            "....3223....",
            ".....33.....",
        ],
    },
    {
        name: "Forteresse",
        rows: [
            "#..........#",
            "#.33333333.#",
            "#.32222223.#",
            "#.32111123.#",
            "#.32222223.#",
            "#.33333333.#",
            "####....####",
        ],
    },
];
