/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The functions and constants of plugin/opencv, generated from OpenCV's
// headers (generated/opencv_functions.cpp, tools/opencv/generate.js).
#pragma once

#include "jsbind.h"

/**
 * Adds the functions and the constants to the module being built.
 */
void registerOpenCvFunctions(js::ModuleBuilder &module);
