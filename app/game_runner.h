/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx (the runner of its devices, common/agent/runner.cpp).

// The programs of qjsfx-run, one after the other on the JS thread, on
// request of the agent (the qjsfx tool: RUN, STOP) or of the window (closed:
// quit). qjsfx-run always listens for the tool (user, 2026-12-05): its window
// stays open between programs.
//
// Which package a run takes: the one the tool loaded in RAM (UPLOAD), else
// the one given on the command line. Each run gets its permissions again:
// the options of the command line plus the "desktop" section of its
// manifest (desktop_permissions.h).
//
// Stopping a running program: ProgramStop (program_stop.h); the debugger is
// told too (abortRun): a program paused in the debugger leaves its pause
// loop.
#pragma once

#include "agent.h"
#include "debugger.h"
#include "game.h"
#include "loop.h"
#include "program_stop.h"
#include "ram_storage.h"
#include "system.h"

// What the agent would install in flash on a board: qjsfx-run installs
// nothing, a package goes to RAM (the tool sends it so). Refuses every
// upload, never has a package.
class NoStorage : public agent::Storage {
public:
    /**
     * Refused: nothing is installed.
     */
    agent::UploadStart beginUpload(size_t) override {
        return agent::UploadStart::Failed;
    }

    /**
     * Never called (beginUpload refuses).
     */
    bool             writeUpload(size_t, const uint8_t *, size_t) override {
        return false;
    }

    /**
     * Never called (beginUpload refuses).
     */
    bool             finishUpload(const char *) override {
        return false;
    }

    /**
     * Nothing to drop.
     */
    void             abortUpload() override {
    }

    /**
     * No installed package.
     */
    bool             installed(char *, size_t, size_t *) override {
        return false;
    }
};

// The package given on the command line, if any.
struct StartPackage {
    const uint8_t     *data;           // the whole file; borrowed, outlives the runner; nullptr: none
    size_t             size;           // bytes
    const char        *folder;         // ${executableFolder} of its permissions: its folder; borrowed
    int                argumentCount;  // process.argv of its runs
    char             **arguments;      // borrowed
};

// What the command line grants every program.
struct RunGrants {
    char             **options;        // the permission options (-A, -R...), as typed; borrowed
    int                optionCount;    // how many
    const char        *rootFolder;     // --qjsfx-root-folder=; nullptr: none; borrowed
};

class GameRunner : public agent::Controller {
public:
    /**
     * Gives what the runs use (borrowed, called once before any request
     * can arrive).
     */
    void             attach(agent::Agent *agent, agent::Debugger *debugger, agent::RamStorage *ram, Game *game,
                            StartPackage start, RunGrants grants);

    /**
     * Stops the running program if any, starts a package (any thread).
     */
    void             run() override;

    /**
     * Stops the running program, cancels a pending run (any thread).
     */
    void             stop() override;

    /**
     * qjsfx-run cannot restart: the current package runs again.
     */
    void             reset() override;

    /**
     * True while a run is in progress (any thread).
     */
    bool             running() override;

    /**
     * Not measured in qjsfx-run (QuickJS's own allocator): 0.
     */
    void             jsHeap(size_t *used, size_t *peak) override;

    /**
     * Not measured in qjsfx-run: 0.
     */
    void             jsLoad(int *load, int *peak) override;

    /**
     * The window was closed: the running program stops and mainLoop()
     * returns (any thread).
     */
    void             quit();

    /**
     * JS thread: runs the packages asked for until quit() (or the end of the
     * first run after exitAfterRun(), or of a run that called process.exit).
     * Returns the exit code of the last run (0 if none ran).
     */
    int              mainLoop();

    /**
     * mainLoop() returns at the end of the first run (qjsfx-run --exit: the
     * tests). Before mainLoop().
     */
    void             exitAfterRun();

private:
    /**
     * Asks the running program to stop; _signal held. Nothing if none runs.
     */
    void             stopLocked();

    /**
     * One run (marked running by mainLoop()): the package in RAM, else the
     * one of the command line. *exitCode receives its exit code. False if
     * there is no package (nothing started).
     */
    bool             runOnce(int *exitCode);

    /**
     * One run of 'data' ('size' bytes, its build id 'buildId'); its
     * permissions from the grants and from its manifest ('folder':
     * ${executableFolder}). Returns its exit code.
     */
    int              runPackage(const uint8_t *data, size_t size, const char *buildId, const char *folder,
                                int argumentCount, char **arguments);

    // ### hooks of a run (JS thread) ##########################################

    /**
     * The loop exists: the stop can end it; the debugger starts on it.
     */
    static void      started(void *opaque, rt::Loop *loop);

    /**
     * The loop has ended: the debugger finishes, the mailbox is released.
     */
    static void      finished(void *opaque);

    /**
     * Interrupt handler: the light debugger requests, then the stop.
     */
    static int       interrupt(JSRuntime *runtime, void *opaque);

    /**
     * A module was read: the debugger sets its stops (it may wait there).
     */
    static void      moduleLoaded(void *opaque, const char *name);

    agent::Agent      *_agent = nullptr;            // borrowed, set by attach()
    agent::Debugger   *_debugger = nullptr;         // borrowed, set by attach()
    agent::RamStorage *_ram = nullptr;              // borrowed: the package the tool loaded
    Game              *_game = nullptr;             // borrowed: what the JS thread works with
    StartPackage       _start = {};                 // the package of the command line
    RunGrants          _grants = {};                // what the command line grants
    rt::Loop          *_loop = nullptr;             // the run's, from started() to finished() (JS thread)
    bool               _programExited = false;      // the last run called process.exit (JS thread)
    sys::Signal        _signal;                     // protects the fields below
    bool               _runRequested = false;       // mainLoop() must run a package
    bool               _quitRequested = false;      // mainLoop() must return
    bool               _exitAfterRun = false;       // mainLoop() returns after the first run (--exit)
    bool               _running = false;            // from the run request taken to its end
    ProgramStop        _stop;                       // stops the running program (its own lock)
};
