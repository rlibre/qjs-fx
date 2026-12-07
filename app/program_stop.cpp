/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx (the stop of a run in its devices' runner, common/agent/runner.cpp).

#include "program_stop.h"

/**
 * No stop asked yet.
 */
void ProgramStop::beginRun() {
    __atomic_store_n(&_stopRequested, 0, __ATOMIC_RELEASE);
}

/**
 * Stops the running program: the flag the interrupt handler reads, and a
 * message that ends the loop if it exists.
 */
void ProgramStop::requestStop() {
    __atomic_store_n(&_stopRequested, 1, __ATOMIC_RELEASE);

    _mutex.lock();
    if (_mailbox != nullptr) {
        _mailbox->post(_controlSource, 0, nullptr, 0, 0);
    }

    _mutex.unlock();
}

/**
 * The loop exists: the mailbox retained and the control source added, so
 * that requestStop() can end it; a stop asked while the run was starting
 * (nothing posted then) ends it now.
 */
void ProgramStop::started(rt::Loop *loop) {
    _loop = loop;

    _mutex.lock();
    _mailbox = loop->mailbox();
    _mailbox->retain();
    _controlSource = loop->addSource(&onControl, this);

    bool stopPending = __atomic_load_n(&_stopRequested, __ATOMIC_ACQUIRE) != 0;
    if (stopPending) {
        _mailbox->post(_controlSource, 0, nullptr, 0, 0);
    }

    _mutex.unlock();
}

/**
 * The loop has ended: the mailbox released; requestStop() no longer posts.
 */
void ProgramStop::finished() {
    _mutex.lock();
    _mailbox->release();
    _mailbox = nullptr;
    _mutex.unlock();

    _loop = nullptr;
}

/**
 * True to stop the JS code, the loop ended first.
 */
bool ProgramStop::interrupt() {
    bool stop = __atomic_load_n(&_stopRequested, __ATOMIC_ACQUIRE) != 0;
    if (stop && _loop != nullptr) {
        _loop->exit(0);
    }

    return stop;
}

/**
 * Ends the event loop.
 */
void ProgramStop::onControl(void *opaque, const rt::Message *) {
    ((ProgramStop *)opaque)->_loop->exit(0);
}
