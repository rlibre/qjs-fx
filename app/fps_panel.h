/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The frame rate panel of qjsfx-run (user, 2026-12-07: "a la devtools"):
// shown by `qjsfx-run --fps` or Ctrl+Shift+F, never in a game's executable.
// In the top right corner of the window, over the program's frame:
//   - the frames per second, averaged over half a second (large digits);
//   - the average time of a frame and of the program's JS (update + draw),
//     in ms, over the same half second;
//   - the last FPS_HISTORY frames as bars: the height is the frame's time
//     (green up to 16.7 ms, orange up to 33.3 ms, 5 % allowed, red
//     beyond; lines at 60 and 30 fps), the part of the JS in another
//     color at the bottom.
// Drawn by the render thread into the frame just before it is shown: the
// program's transform, clip and font do not touch it. Its digits and
// letters are seven-segment shapes made of rectangles: no font needed.
#pragma once

#include <stdint.h>

#include "frame.h"

// Frames kept for the bars.
constexpr int FPS_HISTORY = 120;

// The panel's state (render thread).
struct FpsPanel {
    bool               shown;                   // drawn over the frames
    float              frameMs[FPS_HISTORY];    // the times of the last frames, ms (a ring)
    float              jsMs[FPS_HISTORY];       // the program's JS in each of them, ms
    int                count;                   // frames in the ring
    int                next;                    // where the next one goes
    uint64_t           lastShown;               // when the previous frame was shown (ns); 0: none
    uint64_t           windowStart;             // the half second being averaged: its start (ns)
    int                windowFrames;            // its frames
    double             windowFrameMs;           // the sum of their times
    double             windowJsMs;              // the sum of their JS times
    float              fps;                     // the last half second's averages
    float              averageFrameMs;
    float              averageJsMs;
};

/**
 * A program's frame shown at 'nowNs' (ns), its JS having taken 'jsMs':
 * counted (a pause of more than a second starts again, without a bar).
 */
void             recordFpsFrame(FpsPanel *panel, uint64_t nowNs, float jsMs);

/**
 * Adds the panel to 'frame', a window 'width' pixels wide, over what it
 * holds (its clip removed).
 */
void             drawFpsPanel(const FpsPanel *panel, Frame *frame, int width);
