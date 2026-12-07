/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx (the stop of a run in its devices' runner, common/agent/runner.cpp).

// Stopping a running program from another thread (the window closed, the
// tool's STOP or RUN): two ways at once, as qjsx does:
//   - the interrupt handler of the runtime (interrupt()) stops JS code that
//     never returns to the loop;
//   - a message to the loop (a control source) ends the event loop when the
//     program is idle.
// A stop asked before the loop exists is kept and acted on once it does.
// Shared by qjsfx-run (game_runner.h) and the player.
#pragma once

#include "loop.h"
#include "system.h"

class ProgramStop {
public:
    /**
     * JS thread, before a run: no stop asked yet.
     */
    void             beginRun();

    /**
     * Any thread: stops the running program (see the top of the file).
     */
    void             requestStop();

    /**
     * JS thread, RunHooks::started: the loop exists; a stop asked before is
     * acted on now.
     */
    void             started(rt::Loop *loop);

    /**
     * JS thread, RunHooks::finished: the loop has ended.
     */
    void             finished();

    /**
     * JS thread, from the interrupt handler of the runtime: true to stop the
     * JS code (the loop is ended first, so that the exception QuickJS throws
     * to stop it is dropped silently, as after process.exit, instead of being
     * reported as uncaught).
     */
    bool             interrupt();

private:
    /**
     * Loop message posted by requestStop(): ends the event loop.
     */
    static void      onControl(void *opaque, const rt::Message *message);

    sys::Mutex         _mutex;                      // protects _mailbox and _controlSource
    rt::Mailbox       *_mailbox = nullptr;          // of the running loop, retained; nullptr: none
    rt::SourceId       _controlSource = { -1, 0 };  // onControl() in that loop; id -1: none
    int                _stopRequested = 0;          // atomic
    rt::Loop          *_loop = nullptr;             // JS thread only
};
