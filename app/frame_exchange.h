/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// What the two threads share. The RENDER thread (the main one: window, input,
// GPU) and the JS thread (the event loop of the program) work on two frames in
// turn: while the render thread draws frame N, the JS thread builds frame N+1
// into the other one. The flow:
//   1. the render thread posts a FRAME message to the JS loop;
//   2. the JS thread builds the frame (update(dt), draw(g)) into
//      frames[building], then hands it over: 'ready' = that index, and builds
//      into the other one next time;
//   3. the render thread takes the ready frame, posts the next FRAME message
//      at once (so that the JS thread builds while it draws), draws and
//      shows the frame taken;
//   4. it never asks for a frame before taking the previous one: the JS
//      thread never writes the frame being drawn.
// Input goes to the JS loop the same way (KEY_DOWN...). Programs run one
// after the other (qjsfx-run keeps its window): each run connects its loop
// (connectExchange), then disconnects it at its end; between runs nothing
// can be posted, and the render thread shows an empty frame. An image the program
// drops is "retired" with the number of the frame being built, and freed by
// the render thread once it has drawn that frame (a frame built earlier may
// still draw it).
#pragma once

#include <stdint.h>

#include "frame.h"
#include "loop.h"
#include "system.h"

// Messages to the JS loop (rt::Message::kind).
enum GameMessage {
    MESSAGE_FRAME,                     // data: FrameRequest
    MESSAGE_KEY_DOWN,                  // data: KeyEvent
    MESSAGE_KEY_UP,                    // data: KeyEvent
    MESSAGE_MOUSE_DOWN,                // data: MouseEvent
    MESSAGE_MOUSE_UP,                  // data: MouseEvent
    MESSAGE_MOUSE_MOVE,                // data: MouseEvent (button 0)
    MESSAGE_WHEEL,                     // data: WheelEvent
    MESSAGE_TEXT,                      // data: the text typed, UTF-8, zero-terminated
};

// Bytes of a key's name, its zero included (SDL's longest are about 25).
constexpr int KEY_NAME_SIZE = 48;

// What a key message carries.
struct KeyEvent {
    char               key[KEY_NAME_SIZE];       // by the keyboard's layout, lower case ("a", "space")
    char               scancode[KEY_NAME_SIZE];  // by its position, named as on QWERTY, lower case
    bool               repeat;                   // the automatic repeat of a key held (down only)
};

// The mouse cursors a program may ask for (setCursor of qjsfx/input), the
// names of CSS's `cursor`.
enum MouseCursor {
    CURSOR_DEFAULT,                    // "default": the arrow
    CURSOR_POINTER,                    // "pointer": the hand of a link
    CURSOR_TEXT,                       // "text": the I-beam of a text
    CURSOR_NONE,                       // "none": hidden (user, 2026-12-07: a game's mouse)
    CURSOR_COUNT                       // how many
};

// Bytes of the title of the window, its zero included.
constexpr int WINDOW_TITLE_SIZE = 256;

// The window a program asks for ("window" of qjsfx.json, copied into its
// manifest): applied by the render thread when the program starts.
struct WindowSettings {
    char               title[WINDOW_TITLE_SIZE];  // UTF-8
    int                width;                     // its inside, in the window units of the system (pixels at 100 %)
    int                height;
    bool               resizable;
    bool               fullscreen;                // the whole screen, borderless, at its resolution
    bool               vsync;                     // wait for the vertical blank
    int                msaa;                      // samples per pixel: 1 or 4
    bool               lowLatency;                // each frame asked for once the previous one is shown
};

/**
 * The settings of a program that says nothing of its window.
 */
WindowSettings   defaultWindowSettings();

// What a wheel message carries.
struct WheelEvent {
    float              dx;             // to the right, in notches (fractions on a touchpad)
    float              dy;             // away from the user
};

// What a FRAME message carries.
struct FrameRequest {
    double             dt;             // seconds since the previous frame was asked for
    int                width;          // the surface, pixels
    int                height;
    float              pixelRatio;     // the window's display scale (1.5 at 150 %)
};

// What a mouse message carries.
struct MouseEvent {
    float              x;              // pixels from the top left of the window
    float              y;
    int                button;         // 1 left, 2 right, 3 middle; 0 for a move
};

// An image, a model or a shader the program dropped, freed once the frames
// that may draw with it are drawn. One of the three is set.
struct RetiredItem {
    Image             *image;          // owned; or nullptr
    Model             *model;          // owned; or nullptr
    Shader            *shader;         // owned; or nullptr
    uint64_t           frameNumber;    // the frame being built when it was dropped
};

// The frames drawn whose times are kept for the program (frameTimes() of
// qjsfx/graphics): it reads them every frame; past this many unread, the
// oldest are lost.
constexpr int FRAME_TIMING_COUNT = 512;

// The times of a frame drawn, measured by the render thread.
struct FrameTiming {
    uint64_t           number;         // the frame's number (Frame::number)
    double             intervalMs;     // since the previous frame of the run began to be drawn; 0 for its first
    double             jsMs;           // update() + draw() on the JS thread (Frame::jsMilliseconds)
    // drawFrame on the render thread, wall time: encoding, submission,
    // present, and any wait for the GPU or the vertical blank (not the GPU's
    // own time); its parts below (DrawTimes of renderer.h)
    double             renderMs;
    double             acquireMs;      // the surface's texture waited for (vsync, or the GPU behind)
    double             uploadMs;       // textures, vertices, indices written for the GPU
    double             encodeMs;       // the commands recorded and submitted
    double             presentMs;      // the present (and a capture)
    int                batches;        // the frame's batches: one draw call each (Frame::batchCount)
};

// The shared state. Fields marked (lock) are guarded by 'signal'.
struct FrameExchange {
    Frame              frames[2];      // built in turn by the JS thread, drawn by the render thread
    sys::Signal        signal;         // its lock guards the (lock) fields; notified when a frame is ready or the JS thread ends
    int                building;       // index of the frame the JS thread builds (JS thread only)
    uint64_t           nextNumber;     // number of the frame being built, from 1 (JS thread only)
    int                ready;          // index of a frame built and not taken yet; -1: none (lock)
    bool               jsFinished;     // the JS thread has ended (lock)
    int                exitCode;       // the program's, once it ended (lock)
    rt::Mailbox       *mailbox;        // the JS loop's, retained; nullptr while no program runs (lock)
    rt::SourceId       source;         // where the messages go in the loop (lock)
    uint64_t           runNumber;      // counts the runs connected, from 1 (lock)
    bool               textInput;      // the program wants textinput() (startTextInput) (lock)
    MouseCursor        cursor;         // the cursor the program wants (setCursor) (lock)
    bool               mouseConfined;  // the program keeps the mouse in the window (setMouseConfined) (lock)
    WindowSettings     window;         // the window the next program asks for (lock)
    uint8_t           *windowIcon;     // the PNG of its icon, memory::allocate'd copy; nullptr: qjsfx's (lock)
    size_t             windowIconSize; // bytes (lock)
    bool               windowAsked;    // 'window' not applied yet (lock)
    RetiredItem       *retired;        // memory::allocate'd; retiredRoom of them (lock)
    char              *clipboard;      // the clipboard's text as last seen; memory::allocate'd, nullptr: empty (lock)
    char              *clipboardToSet; // the text the program put there, for the render thread; nullptr: none (lock)
    int                retiredCount;   // (lock)
    int                retiredRoom;    // (lock)
    // ring of the frames drawn, FRAME_TIMING_COUNT of them, memory::allocate'd;
    // the next one written at timingsWritten % FRAME_TIMING_COUNT (lock)
    FrameTiming       *timings;
    uint64_t           timingsWritten; // frames recorded since the start (lock)
    uint64_t           timingsRead;    // of them, read by the program or skipped at its start (lock)
    int                presentMode;    // the WGPUPresentMode of the frames shown; 0 (Undefined): not known yet (lock)
    float              refreshRate;    // the window's screen, Hz; 0: unknown (lock)
};

/**
 * Prepares the exchange: two empty frames, nothing ready, no mailbox.
 */
void             initExchange(FrameExchange *exchange);

/**
 * Frees the frames and the mailbox reference (after both threads are done;
 * the retired images and models must be freed already: freeRetired).
 */
void             freeExchange(FrameExchange *exchange);

// ### JS thread ################################################################

/**
 * A program has started: messages may be posted to 'source' of its loop
 * (the mailbox is retained here).
 */
void             connectExchange(FrameExchange *exchange, rt::Mailbox *mailbox, rt::SourceId source);

/**
 * The program has ended: nothing is posted to its loop any more (the
 * mailbox is released here), and a frame of it not taken yet is dropped
 * (the next program builds into the frames again).
 */
void             disconnectExchange(FrameExchange *exchange);

/**
 * A program starts and asks for this window and the icon 'iconPng' (a PNG
 * of 'iconSize' bytes, copied; nullptr: qjsfx's), before connectExchange:
 * the render thread applies them before asking for its first frame.
 */
void             askWindow(FrameExchange *exchange, const WindowSettings *settings, const uint8_t *iconPng,
                           size_t iconSize);

/**
 * The program wants the text typed (textinput()) or no longer: the render
 * thread starts or stops SDL's text input.
 */
void             setTextInput(FrameExchange *exchange, bool wanted);

/**
 * The mouse cursor the program wants: the render thread shows it.
 */
void             setMouseCursor(FrameExchange *exchange, MouseCursor cursor);

/**
 * The mouse kept in the window or not: the render thread grabs it.
 */
void             setMouseConfined(FrameExchange *exchange, bool confined);

/**
 * The frame to build now.
 */
Frame           *buildingFrame(FrameExchange *exchange);

/**
 * The frame is built: numbered, handed to the render thread; the next one is
 * built into the other.
 */
void             handOverFrame(FrameExchange *exchange);

/**
 * The number of the frame being built (the one update() and draw() fill).
 */
uint64_t         buildingFrameNumber(FrameExchange *exchange);

/**
 * The times of the frames drawn since the last call (or since the program
 * started), the oldest first, copied into 'out' (room for
 * FRAME_TIMING_COUNT); returns how many. *lost receives how many were
 * overwritten before being read.
 */
int              takeFrameTimings(FrameExchange *exchange, FrameTiming *out, uint64_t *lost);

/**
 * How the frames are shown now (sys/info): the WGPUPresentMode into
 * *presentMode (0: not known yet), the screen's refresh rate into
 * *refreshRate (Hz; 0: unknown).
 */
void             displayShown(FrameExchange *exchange, int *presentMode, float *refreshRate);

/**
 * The program no longer uses 'image': freed later by the render thread.
 */
void             retireImage(FrameExchange *exchange, Image *image);

/**
 * The program no longer uses 'model': freed later by the render thread.
 */
void             retireModel(FrameExchange *exchange, Model *model);

/**
 * The program no longer uses 'shader': freed later by the render thread.
 */
void             retireShader(FrameExchange *exchange, Shader *shader);

/**
 * The clipboard's text (qjsfx/input getClipboard): a copy of the last one the
 * render thread saw, from memory::allocate (the caller releases it); "" when
 * empty. SDL's clipboard is the main thread's: the JS thread never waits.
 */
char            *clipboardText(FrameExchange *exchange);

/**
 * Puts 'text' in the clipboard (qjsfx/input setClipboard): the copy updated
 * now, SDL's at the next turn of the render thread.
 */
void             setClipboardText(FrameExchange *exchange, const char *text);

/**
 * The JS thread ends with 'exitCode' (the render thread is woken).
 */
void             finishExchange(FrameExchange *exchange, int exitCode);

// ### Render thread ############################################################

/**
 * Posts a message to the JS loop ('data' from memory::allocate, owned by the
 * mailbox from now; freed here when not posted). False while no program
 * runs. 'postedRun' (may be null) receives the number of the run it went to.
 */
bool             postToGame(FrameExchange *exchange, int kind, void *data, size_t size,
                            uint64_t *postedRun = nullptr);

/**
 * The text the program put in the clipboard since the last call (owned by
 * the caller, memory::release), or nullptr.
 */
char            *takeClipboardToSet(FrameExchange *exchange);

/**
 * The clipboard's text as SDL gives it now (copied): what clipboardText()
 * returns from now.
 */
void             storeClipboardText(FrameExchange *exchange, const char *text);

/**
 * The window asked for and not applied yet, into *settings, and its icon
 * into *iconPng / *iconSize (memory::allocate'd, freed by the caller;
 * nullptr: qjsfx's): true once.
 */
bool             takeWindowRequest(FrameExchange *exchange, WindowSettings *settings, uint8_t **iconPng,
                                   size_t *iconSize);

/**
 * True while a program wants the text typed (render thread).
 */
bool             textInputWanted(FrameExchange *exchange);

/**
 * The mouse cursor the program wants (render thread); the default while
 * none runs.
 */
MouseCursor      mouseCursorWanted(FrameExchange *exchange);

/**
 * True while the program wants the mouse kept in the window (render
 * thread); false while none runs.
 */
bool             mouseConfinedWanted(FrameExchange *exchange);

/**
 * The number of the program connected now in *run, and true; false while
 * none runs (*run: the last one, 0 before the first).
 */
bool             programConnected(FrameExchange *exchange, uint64_t *run);

/**
 * Waits at most 'timeoutMs' for a frame: its index (taken), or -1. Sets
 * *finished when the JS thread has ended.
 */
int              takeReadyFrame(FrameExchange *exchange, int64_t timeoutMs, bool *finished);

/**
 * How the frames are shown from now: the renderer's WGPUPresentMode and the
 * screen's refresh rate (Hz; 0: unknown), for sys/info.
 */
void             setDisplayShown(FrameExchange *exchange, int presentMode, float refreshRate);

/**
 * Records the times of a frame drawn, for frameTimes().
 */
void             recordFrameTiming(FrameExchange *exchange, const FrameTiming *timing);

/**
 * Frees the retired images and models that no frame still to draw can use:
 * those retired while a frame up to 'drawnNumber' was built ('all': every
 * one, at the end), their GPU objects first.
 */
void             freeRetired(FrameExchange *exchange, uint64_t drawnNumber, bool all);
