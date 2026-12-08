/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "fps_panel.h"

#include <stdio.h>

#include "painter.h"

// The averages are made again every this (ns).
static const uint64_t AVERAGE_WINDOW_NS = 500000000;

// A frame after a longer pause is not a bar (ns).
static const uint64_t PAUSE_NS = 1000000000;

// The panel's place and size, pixels.
static const float PANEL_WIDTH = 200.0f;
static const float PANEL_HEIGHT = 98.0f;
static const float PANEL_MARGIN = 8.0f;
static const float PADDING = 10.0f;

// The bars: their width, the time the top of the graph stands for (ms),
// the graph's height.
static const float BAR_WIDTH = 1.5f;
static const float GRAPH_MS = 50.0f;
static const float GRAPH_HEIGHT = 40.0f;

// The guide lines (ms): 60 and 30 frames per second; the limits of the
// colors are 5 % above them (with vsync the times jitter around 16.67 ms).
static const float GOOD_MS = 1000.0f / 60.0f;
static const float FAIR_MS = 1000.0f / 30.0f;
static const float COLOR_TOLERANCE = 1.05f;

// The segments of a seven-segment character, as bits: a top, b top right,
// c bottom right, d bottom, e bottom left, f top left, g middle.
enum Segment {
    SEGMENT_A = 1 << 0,
    SEGMENT_B = 1 << 1,
    SEGMENT_C = 1 << 2,
    SEGMENT_D = 1 << 3,
    SEGMENT_E = 1 << 4,
    SEGMENT_F = 1 << 5,
    SEGMENT_G = 1 << 6,
};

// The digits 0..9.
static const int DIGIT_SEGMENTS[10] = {
    SEGMENT_A | SEGMENT_B | SEGMENT_C | SEGMENT_D | SEGMENT_E | SEGMENT_F,
    SEGMENT_B | SEGMENT_C,
    SEGMENT_A | SEGMENT_B | SEGMENT_G | SEGMENT_E | SEGMENT_D,
    SEGMENT_A | SEGMENT_B | SEGMENT_G | SEGMENT_C | SEGMENT_D,
    SEGMENT_F | SEGMENT_G | SEGMENT_B | SEGMENT_C,
    SEGMENT_A | SEGMENT_F | SEGMENT_G | SEGMENT_C | SEGMENT_D,
    SEGMENT_A | SEGMENT_F | SEGMENT_G | SEGMENT_E | SEGMENT_C | SEGMENT_D,
    SEGMENT_A | SEGMENT_B | SEGMENT_C,
    SEGMENT_A | SEGMENT_B | SEGMENT_C | SEGMENT_D | SEGMENT_E | SEGMENT_F | SEGMENT_G,
    SEGMENT_A | SEGMENT_B | SEGMENT_C | SEGMENT_D | SEGMENT_F | SEGMENT_G,
};

// A color: red, green, blue, alpha.
struct Color {
    float              red;
    float              green;
    float              blue;
    float              alpha;
};

static const Color BACKGROUND = { 0.0f, 0.0f, 0.0f, 0.68f };
static const Color GRAPH_BACKGROUND = { 1.0f, 1.0f, 1.0f, 0.06f };
static const Color GUIDE = { 1.0f, 1.0f, 1.0f, 0.22f };
static const Color TEXT = { 0.95f, 0.95f, 0.95f, 1.0f };
static const Color JS = { 0.35f, 0.8f, 1.0f, 1.0f };
static const Color GOOD = { 0.35f, 0.85f, 0.4f, 1.0f };
static const Color FAIR = { 1.0f, 0.65f, 0.2f, 1.0f };
static const Color BAD = { 1.0f, 0.3f, 0.25f, 1.0f };

/**
 * Counts a frame shown.
 */
void recordFpsFrame(FpsPanel *panel, uint64_t nowNs, float jsMs) {
    // the first frame, or one after a pause: only a start
    bool first = panel->lastShown == 0 || nowNs - panel->lastShown > PAUSE_NS;
    uint64_t previous = panel->lastShown;
    panel->lastShown = nowNs;
    if (first) {
        panel->windowStart = nowNs;
        panel->windowFrames = 0;
        panel->windowFrameMs = 0;
        panel->windowJsMs = 0;
        return;
    }

    // a bar
    float frameMs = (float)(nowNs - previous) / 1e6f;
    panel->frameMs[panel->next] = frameMs;
    panel->jsMs[panel->next] = jsMs;
    panel->next = (panel->next + 1) % FPS_HISTORY;
    if (panel->count < FPS_HISTORY) {
        panel->count++;
    }

    // the half second: its sums, then its averages when it is over
    panel->windowFrames++;
    panel->windowFrameMs += frameMs;
    panel->windowJsMs += jsMs;
    uint64_t elapsed = nowNs - panel->windowStart;
    if (elapsed >= AVERAGE_WINDOW_NS) {
        panel->fps = (float)panel->windowFrames * 1e9f / (float)elapsed;
        panel->averageFrameMs = (float)(panel->windowFrameMs / panel->windowFrames);
        panel->averageJsMs = (float)(panel->windowJsMs / panel->windowFrames);
        panel->windowStart = nowNs;
        panel->windowFrames = 0;
        panel->windowFrameMs = 0;
        panel->windowJsMs = 0;
    }
}

/**
 * The painter's color.
 */
static void useColor(Painter *painter, Color color) {
    setColor(painter, color.red, color.green, color.blue, color.alpha);
}

/**
 * The segments of a character: a digit, 'F', 'P', 'S', '-'; 0 for any other
 * (a space).
 */
static int segmentsOf(char character) {
    if (character >= '0' && character <= '9') {
        return DIGIT_SEGMENTS[character - '0'];
    }

    switch (character) {
        case 'F': {
            return SEGMENT_A | SEGMENT_F | SEGMENT_G | SEGMENT_E;
        }
        case 'P': {
            return SEGMENT_A | SEGMENT_B | SEGMENT_F | SEGMENT_G | SEGMENT_E;
        }
        case 'S': {
            return DIGIT_SEGMENTS[5];
        }
        case '-': {
            return SEGMENT_G;
        }
        default: {
            return 0;
        }
    }
}

/**
 * Draws 'text' in seven segments from (x, y), characters 'height' pixels
 * high; a '.' is a small square. Returns the x after it.
 */
static float drawSegmentText(Painter *painter, const char *text, float x, float y, float height) {
    float width = height * 0.55f;
    float thick = height * 0.13f;
    float half = height / 2.0f;
    float gap = height * 0.25f;

    for (const char *p = text; *p != '\0'; p++) {
        // a point: a square at the bottom
        if (*p == '.') {
            fillRectangle(painter, x, y + height - thick, thick, thick, 0.0f);
            x += thick + gap * 0.6f;
            continue;
        }

        // the segments lit: three across, four up and down
        int segments = segmentsOf(*p);
        if (segments & SEGMENT_A) {
            fillRectangle(painter, x, y, width, thick, thick / 2.0f);
        }
        if (segments & SEGMENT_G) {
            fillRectangle(painter, x, y + half - thick / 2.0f, width, thick, thick / 2.0f);
        }
        if (segments & SEGMENT_D) {
            fillRectangle(painter, x, y + height - thick, width, thick, thick / 2.0f);
        }
        if (segments & SEGMENT_F) {
            fillRectangle(painter, x, y, thick, half + thick / 2.0f, thick / 2.0f);
        }
        if (segments & SEGMENT_B) {
            fillRectangle(painter, x + width - thick, y, thick, half + thick / 2.0f, thick / 2.0f);
        }
        if (segments & SEGMENT_E) {
            fillRectangle(painter, x, y + half - thick / 2.0f, thick, half + thick / 2.0f, thick / 2.0f);
        }
        if (segments & SEGMENT_C) {
            fillRectangle(painter, x + width - thick, y + half - thick / 2.0f, thick, half + thick / 2.0f,
                          thick / 2.0f);
        }

        x += width + gap;
    }

    return x;
}

/**
 * The color of a frame of 'ms' milliseconds.
 */
static Color frameColor(float ms) {
    if (ms <= GOOD_MS * COLOR_TOLERANCE) {
        return GOOD;
    }

    return ms <= FAIR_MS * COLOR_TOLERANCE ? FAIR : BAD;
}

/**
 * Draws the panel into the frame.
 */
void drawFpsPanel(const FpsPanel *panel, Frame *frame, int width) {
    // a painter of its own: no transform, no clip, blended "over" with the
    // renderer's shader (the program may have left another mode, a shader
    // of its own); the frame's 3D untouched
    ClipRect wholeWindow = {};
    setFrameClip(frame, wholeWindow);
    setFrameBlend(frame, BlendMode::Alpha);
    setFrameShader(frame, ShaderUse{ nullptr, -1, {} });
    Painter painter = {};
    painter.frame = frame;
    painter.transform = Transform{ 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };

    // the panel
    float left = (float)width - PANEL_WIDTH - PANEL_MARGIN;
    float top = PANEL_MARGIN;
    useColor(&painter, BACKGROUND);
    fillRectangle(&painter, left, top, PANEL_WIDTH, PANEL_HEIGHT, 6.0f);

    // the frames per second, large, then "FPS"
    char text[32];
    snprintf(text, sizeof(text), "%d", (int)(panel->fps + 0.5f));
    useColor(&painter, TEXT);
    float after = drawSegmentText(&painter, text, left + PADDING, top + PADDING, 24.0f);
    drawSegmentText(&painter, "FPS", after + 4.0f, top + PADDING + 12.0f, 12.0f);

    // the averages in ms: the frame's (white), the JS's (its color)
    snprintf(text, sizeof(text), "%.1f", panel->averageFrameMs);
    drawSegmentText(&painter, text, left + PANEL_WIDTH - 60.0f, top + PADDING, 11.0f);
    snprintf(text, sizeof(text), "%.1f", panel->averageJsMs);
    useColor(&painter, JS);
    drawSegmentText(&painter, text, left + PANEL_WIDTH - 60.0f, top + PADDING + 16.0f, 11.0f);

    // the graph, its lines at 60 and 30 frames per second
    float graphLeft = left + PADDING;
    float graphBottom = top + PANEL_HEIGHT - PADDING;
    float graphWidth = BAR_WIDTH * FPS_HISTORY;
    useColor(&painter, GRAPH_BACKGROUND);
    fillRectangle(&painter, graphLeft, graphBottom - GRAPH_HEIGHT, graphWidth, GRAPH_HEIGHT, 0.0f);
    useColor(&painter, GUIDE);
    fillRectangle(&painter, graphLeft, graphBottom - GRAPH_HEIGHT * GOOD_MS / GRAPH_MS, graphWidth, 1.0f, 0.0f);
    fillRectangle(&painter, graphLeft, graphBottom - GRAPH_HEIGHT * FAIR_MS / GRAPH_MS, graphWidth, 1.0f, 0.0f);

    // the bars, the oldest on the left: the frame, the JS at its bottom
    for (int i = 0; i < panel->count; i++) {
        int index = (panel->next - panel->count + i + FPS_HISTORY) % FPS_HISTORY;
        float frameMs = panel->frameMs[index];
        float jsMs = panel->jsMs[index] < frameMs ? panel->jsMs[index] : frameMs;
        float frameHeight = GRAPH_HEIGHT * (frameMs < GRAPH_MS ? frameMs : GRAPH_MS) / GRAPH_MS;
        float jsHeight = GRAPH_HEIGHT * (jsMs < GRAPH_MS ? jsMs : GRAPH_MS) / GRAPH_MS;
        float x = graphLeft + (float)(FPS_HISTORY - panel->count + i) * BAR_WIDTH;

        useColor(&painter, frameColor(frameMs));
        fillRectangle(&painter, x, graphBottom - frameHeight, BAR_WIDTH, frameHeight, 0.0f);
        useColor(&painter, JS);
        fillRectangle(&painter, x, graphBottom - jsHeight, BAR_WIDTH, jsHeight, 0.0f);
    }
}
