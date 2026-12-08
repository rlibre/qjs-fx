/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "frame_exchange.h"

#include <stdio.h>
#include <string.h>

#include "memory.h"
#include "renderer.h"
#include "shader.h"

/**
 * The window of a program that says nothing of it (as qjsfx build's defaults).
 */
WindowSettings defaultWindowSettings() {
    WindowSettings settings = {};
    snprintf(settings.title, sizeof(settings.title), "qjsfx");
    settings.width = 1280;
    settings.height = 720;
    settings.resizable = true;
    settings.fullscreen = false;
    settings.vsync = true;
    settings.msaa = 1;
    settings.lowLatency = false;
    return settings;
}

/**
 * Prepares the exchange.
 */
void initExchange(FrameExchange *exchange) {
    initFrame(&exchange->frames[0]);
    initFrame(&exchange->frames[1]);
    exchange->building = 0;
    exchange->nextNumber = 1;
    exchange->ready = -1;
    exchange->jsFinished = false;
    exchange->exitCode = 0;
    exchange->mailbox = nullptr;
    exchange->source = rt::SourceId{ -1, 0 };
    exchange->runNumber = 0;
    exchange->textInput = false;
    exchange->cursor = CURSOR_DEFAULT;
    exchange->mouseConfined = false;
    exchange->window = defaultWindowSettings();
    exchange->windowAsked = false;
    exchange->retired = nullptr;
    exchange->retiredCount = 0;
    exchange->retiredRoom = 0;
    exchange->clipboard = nullptr;
    exchange->clipboardToSet = nullptr;
}

/**
 * Frees the frames and the mailbox reference.
 */
void freeExchange(FrameExchange *exchange) {
    freeFrame(&exchange->frames[0]);
    freeFrame(&exchange->frames[1]);
    memory::release(exchange->retired);
    memory::release(exchange->clipboard);
    memory::release(exchange->clipboardToSet);

    if (exchange->mailbox != nullptr) {
        exchange->mailbox->release();
        exchange->mailbox = nullptr;
    }
}

// ### JS thread ################################################################

/**
 * A program has started.
 */
void connectExchange(FrameExchange *exchange, rt::Mailbox *mailbox, rt::SourceId source) {
    mailbox->retain();

    exchange->signal.lock();
    exchange->mailbox = mailbox;
    exchange->source = source;
    exchange->runNumber++;
    exchange->signal.unlock();
}

/**
 * The program has ended.
 */
void disconnectExchange(FrameExchange *exchange) {
    exchange->signal.lock();
    rt::Mailbox *mailbox = exchange->mailbox;
    exchange->mailbox = nullptr;
    exchange->source = rt::SourceId{ -1, 0 };
    exchange->ready = -1;
    exchange->textInput = false;
    exchange->cursor = CURSOR_DEFAULT;
    exchange->mouseConfined = false;
    exchange->signal.unlock();

    if (mailbox != nullptr) {
        mailbox->release();
    }
}

/**
 * The window of the program starting.
 */
void askWindow(FrameExchange *exchange, const WindowSettings *settings) {
    exchange->signal.lock();
    exchange->window = *settings;
    exchange->windowAsked = true;
    exchange->signal.unlock();
}

/**
 * Text input wanted or not.
 */
void setTextInput(FrameExchange *exchange, bool wanted) {
    exchange->signal.lock();
    exchange->textInput = wanted;
    exchange->signal.unlock();
}

/**
 * The mouse cursor wanted.
 */
void setMouseCursor(FrameExchange *exchange, MouseCursor cursor) {
    exchange->signal.lock();
    exchange->cursor = cursor;
    exchange->signal.unlock();
}

/**
 * The mouse kept in the window or not.
 */
void setMouseConfined(FrameExchange *exchange, bool confined) {
    exchange->signal.lock();
    exchange->mouseConfined = confined;
    exchange->signal.unlock();
}

/**
 * The frame to build now.
 */
Frame *buildingFrame(FrameExchange *exchange) {
    return &exchange->frames[exchange->building];
}

/**
 * Hands the frame over.
 */
void handOverFrame(FrameExchange *exchange) {
    // its number, then the next frame goes into the other one
    exchange->frames[exchange->building].number = exchange->nextNumber;
    int built = exchange->building;
    exchange->building = 1 - exchange->building;
    exchange->nextNumber++;

    // ready for the render thread
    exchange->signal.lock();
    exchange->ready = built;
    exchange->signal.unlock();
    exchange->signal.notify();
}

/**
 * Adds an image, a model or a shader ('item': its frame number set here) to
 * the retired ones, with the frame being built: that frame may still draw
 * with it.
 */
static void retire(FrameExchange *exchange, RetiredItem item) {
    exchange->signal.lock();

    // room in the list
    if (exchange->retiredCount == exchange->retiredRoom) {
        exchange->retiredRoom = exchange->retiredRoom == 0 ? 16 : exchange->retiredRoom * 2;
        size_t size = (size_t)exchange->retiredRoom * sizeof(RetiredItem);
        exchange->retired = (RetiredItem *)memory::reallocate(exchange->retired, size);
    }

    item.frameNumber = exchange->nextNumber;
    exchange->retired[exchange->retiredCount] = item;
    exchange->retiredCount++;
    exchange->signal.unlock();
}

/**
 * A copy of the clipboard's text.
 */
char *clipboardText(FrameExchange *exchange) {
    exchange->signal.lock();
    const char *text = exchange->clipboard != nullptr ? exchange->clipboard : "";
    char *copy = memory::copyText(text, strlen(text));
    exchange->signal.unlock();
    return copy;
}

/**
 * The program's text for the clipboard: its copy now, SDL's later.
 */
void setClipboardText(FrameExchange *exchange, const char *text) {
    exchange->signal.lock();
    memory::release(exchange->clipboard);
    memory::release(exchange->clipboardToSet);
    exchange->clipboard = memory::copyText(text, strlen(text));
    exchange->clipboardToSet = memory::copyText(text, strlen(text));
    exchange->signal.unlock();
}

/**
 * The text to put in SDL's clipboard, taken.
 */
char *takeClipboardToSet(FrameExchange *exchange) {
    exchange->signal.lock();
    char *text = exchange->clipboardToSet;
    exchange->clipboardToSet = nullptr;
    exchange->signal.unlock();
    return text;
}

/**
 * SDL's clipboard text, kept for the JS thread.
 */
void storeClipboardText(FrameExchange *exchange, const char *text) {
    exchange->signal.lock();
    memory::release(exchange->clipboard);
    exchange->clipboard = memory::copyText(text, strlen(text));
    exchange->signal.unlock();
}

/**
 * Retires an image.
 */
void retireImage(FrameExchange *exchange, Image *image) {
    retire(exchange, RetiredItem{ image, nullptr, nullptr, 0 });
}

/**
 * Retires a model.
 */
void retireModel(FrameExchange *exchange, Model *model) {
    retire(exchange, RetiredItem{ nullptr, model, nullptr, 0 });
}

/**
 * Retires a shader.
 */
void retireShader(FrameExchange *exchange, Shader *shader) {
    retire(exchange, RetiredItem{ nullptr, nullptr, shader, 0 });
}

/**
 * The JS thread ends.
 */
void finishExchange(FrameExchange *exchange, int exitCode) {
    exchange->signal.lock();
    exchange->jsFinished = true;
    exchange->exitCode = exitCode;
    exchange->signal.unlock();
    exchange->signal.notify();
}

// ### Render thread ############################################################

/**
 * Posts a message to the JS loop.
 */
bool postToGame(FrameExchange *exchange, int kind, void *data, size_t size, uint64_t *postedRun) {
    // under the lock: the JS thread may disconnect the mailbox meanwhile
    exchange->signal.lock();
    rt::Mailbox *mailbox = exchange->mailbox;
    if (mailbox != nullptr) {
        mailbox->post(exchange->source, kind, (uint8_t *)data, size, 0);
    }

    if (postedRun != nullptr) {
        *postedRun = exchange->runNumber;
    }

    exchange->signal.unlock();

    // no program: the data is not posted
    if (mailbox == nullptr) {
        memory::release(data);
        return false;
    }

    return true;
}

/**
 * The window asked for, once.
 */
bool takeWindowRequest(FrameExchange *exchange, WindowSettings *settings) {
    exchange->signal.lock();
    bool asked = exchange->windowAsked;
    if (asked) {
        *settings = exchange->window;
        exchange->windowAsked = false;
    }

    exchange->signal.unlock();
    return asked;
}

/**
 * Text input wanted by the program.
 */
bool textInputWanted(FrameExchange *exchange) {
    exchange->signal.lock();
    bool wanted = exchange->textInput;
    exchange->signal.unlock();
    return wanted;
}

/**
 * The mouse cursor wanted by the program.
 */
MouseCursor mouseCursorWanted(FrameExchange *exchange) {
    exchange->signal.lock();
    MouseCursor cursor = exchange->cursor;
    exchange->signal.unlock();
    return cursor;
}

/**
 * The mouse kept in the window, as the program wants it.
 */
bool mouseConfinedWanted(FrameExchange *exchange) {
    exchange->signal.lock();
    bool confined = exchange->mouseConfined;
    exchange->signal.unlock();
    return confined;
}

/**
 * The program connected now, if any.
 */
bool programConnected(FrameExchange *exchange, uint64_t *run) {
    exchange->signal.lock();
    bool connected = exchange->mailbox != nullptr;
    *run = exchange->runNumber;
    exchange->signal.unlock();
    return connected;
}

/**
 * Takes a ready frame.
 */
int takeReadyFrame(FrameExchange *exchange, int64_t timeoutMs, bool *finished) {
    exchange->signal.lock();

    // none ready and the program running: wait (once; the caller loops)
    bool waitable = exchange->ready < 0 && !exchange->jsFinished;
    if (waitable) {
        exchange->signal.wait(timeoutMs);
    }

    // the frame, taken
    int index = exchange->ready;
    exchange->ready = -1;
    *finished = exchange->jsFinished;
    exchange->signal.unlock();
    return index;
}

/**
 * Frees the retired images and models no frame still to draw can use.
 */
void freeRetired(FrameExchange *exchange, uint64_t drawnNumber, bool all) {
    exchange->signal.lock();

    // keep the others in place, in order
    int kept = 0;

    for (int i = 0; i < exchange->retiredCount; i++) {
        RetiredItem entry = exchange->retired[i];
        bool canGo = all || entry.frameNumber <= drawnNumber;
        if (!canGo) {
            exchange->retired[kept] = entry;
            kept++;
            continue;
        }

        // its GPU objects, then itself
        if (entry.image != nullptr) {
            releaseImageTexture(&entry.image->gpu);
            freeImage(entry.image);
        } else if (entry.model != nullptr) {
            releaseModelBuffers(&entry.model->gpu);
            freeModel(entry.model);
        } else {
            freeShader(entry.shader);
        }
    }

    exchange->retiredCount = kept;
    exchange->signal.unlock();
}
