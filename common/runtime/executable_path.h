/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx.

// The full path of the running executable.
#pragma once

namespace sys {

/**
 * Full path of the running executable ('/' separators), in a string
 * allocated with memory::allocate that the caller owns; nullptr if the
 * system cannot tell.
 */
char            *executablePath();

} // namespace sys
