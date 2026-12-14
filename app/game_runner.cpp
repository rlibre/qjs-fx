/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx (the runner of its devices, common/agent/runner.cpp).

#include "game_runner.h"

#include <stdio.h>
#include <string.h>

#include "desktop_permissions.h"
#include "files.h"
#include "memory.h"
#include "package.h"
#include "package_manifest.h"
#include "permissions.h"

/**
 * Gives what the runs use.
 */
void GameRunner::attach(agent::Agent *agent, agent::Debugger *debugger, agent::RamStorage *ram, Game *game,
                        StartPackage start, RunGrants grants) {
    _agent = agent;
    _debugger = debugger;
    _ram = ram;
    _game = game;
    _start = start;
    _grants = grants;
}

/**
 * Asks for a run: the running program is stopped first, mainLoop() runs
 * the package again.
 */
void GameRunner::run() {
    _signal.lock();
    _runRequested = true;
    stopLocked();
    _signal.notify();
    _signal.unlock();
}

/**
 * Cancels a pending run and stops the running program.
 */
void GameRunner::stop() {
    _signal.lock();
    _runRequested = false;
    stopLocked();
    _signal.unlock();
}

/**
 * What a restart would do: the current package runs again.
 */
void GameRunner::reset() {
    run();
}

/**
 * True while a run is in progress.
 */
bool GameRunner::running() {
    _signal.lock();
    bool isRunning = _running;
    _signal.unlock();
    return isRunning;
}

/**
 * Not measured.
 */
void GameRunner::jsHeap(size_t *used, size_t *peak) {
    *used = 0;
    *peak = 0;
}

/**
 * Not measured.
 */
void GameRunner::jsLoad(int *load, int *peak) {
    *load = 0;
    *peak = 0;
}

/**
 * The window was closed.
 */
void GameRunner::quit() {
    _signal.lock();
    _quitRequested = true;
    _runRequested = false;
    stopLocked();
    _signal.notify();
    _signal.unlock();
}

/**
 * Runs the packages asked for until quit().
 */
int GameRunner::mainLoop() {
    int lastCode = 0;

    for (;;) {
        // wait for a run request or the end (under _signal)
        _signal.lock();

        while (!_runRequested && !_quitRequested) {
            _signal.wait(-1);
        }

        if (_quitRequested) {
            _signal.unlock();
            return lastCode;
        }

        // clear the request before the run: a RUN arriving during the run
        // runs the package again afterwards; running from now on, no stop
        // asked yet, the debugger forgets the abort of the previous run
        _runRequested = false;
        _stop.beginRun();
        _running = true;
        _debugger->prepareRun();
        _signal.unlock();

        // run, outside the lock
        int code = 0;
        _programExited = false;
        bool started = runOnce(&code);

        // not running any more; a run that started tells the tool (EXITED)
        _signal.lock();
        _running = false;
        _signal.unlock();

        if (started) {
            lastCode = code;
            _agent->sendExited(code);
        }

        // qjsfx-run --exit (one run only), or a program that called
        // process.exit: qjsfx-run ends, its window closed, with the code of
        // the run (a package that did not start: 1)
        bool ends = _exitAfterRun || _programExited;
        if (ends) {
            return started ? code : 1;
        }
    }
}

/**
 * One run only.
 */
void GameRunner::exitAfterRun() {
    _exitAfterRun = true;
}

/**
 * Asks the running program to stop.
 */
void GameRunner::stopLocked() {
    if (!_running) {
        return;
    }

    // stop JS code at the next interrupt and end the event loop if it
    // exists, then leave a debugger pause
    _stop.requestStop();
    _debugger->abortRun();
}

/**
 * One run: the package in RAM, else the one of the command line.
 */
bool GameRunner::runOnce(int *exitCode) {
    // the package the tool loaded, kept alive until the end of the run;
    // ${executableFolder}: the current folder of qjsfx-run
    size_t size = 0;
    char buildId[64] = "";
    const uint8_t *loaded = _ram->acquire(&size, buildId, sizeof(buildId));
    if (loaded != nullptr) {
        char *folder = files::currentDirectory();
        char *arguments[1] = { _start.arguments != nullptr ? _start.arguments[0] : (char *)"qjsfx-run" };
        *exitCode = runPackage(loaded, size, buildId, folder != nullptr ? folder : ".", 1, arguments);
        memory::release(folder);
        _ram->release(loaded);
        return true;
    }

    // else the package of the command line
    if (_start.data == nullptr) {
        fprintf(stderr, "qjsfx-run: no package to run\n");
        return false;
    }

    *exitCode = runPackage(_start.data, _start.size, nullptr, _start.folder, _start.argumentCount,
                           _start.arguments);
    return true;
}

/**
 * One run of a package.
 */
int GameRunner::runPackage(const uint8_t *data, size_t size, const char *buildId, const char *folder,
                           int argumentCount, char **arguments) {
    // its entries
    package::Reader reader;
    if (!reader.open(data, size)) {
        fprintf(stderr, "qjsfx-run: not a valid package: %s\n", reader.error());
        return 1;
    }

    // what its manifest says: its build id (the package in RAM has its own
    // already) and its window, which the render thread applies before its
    // first frame
    char manifestId[64];
    WindowSettings window;
    PackageIcon icon;
    readManifest(&reader, manifestId, sizeof(manifestId), &window, &icon);
    askWindow(_game->exchange, &window, icon.png, icon.size);

    // tell the tool which package starts (STARTED)
    _agent->sendStarted(buildId != nullptr ? buildId : manifestId);

    // what it may reach: the options of the command line, then its manifest
    rt::Permissions permissions;
    const char *rootFolder = _grants.rootFolder;

    for (int i = 0; i < _grants.optionCount; i++) {
        bool known = false;
        desktop::readRunOption(_grants.options[i], &permissions, &rootFolder, &known);
    }

    if (!desktop::applyDesktopSection(data, size, folder, rootFolder, &permissions)) {
        return 1;
    }

    // run it with the debugger's hooks
    GameRunHooks extra = {};
    extra.opaque = this;
    extra.started = &started;
    extra.finished = &finished;
    extra.interrupt = &interrupt;
    extra.moduleLoaded = &moduleLoaded;
    return runGamePackage(_game, &reader, &permissions, argumentCount, arguments, &extra);
}

// ### hooks of a run (JS thread) ##############################################

/**
 * Loop created, the main module not read yet: lets stopLocked() end the loop
 * and starts the debugger on it.
 */
void GameRunner::started(void *opaque, rt::Loop *loop) {
    // the stop can end the loop now; kept to read at the end of the run
    GameRunner *runner = (GameRunner *)opaque;
    runner->_stop.started(loop);
    runner->_loop = loop;

    // start the debugger on this loop
    runner->_debugger->start(loop->context(), loop);
}

/**
 * Run ended (context still alive): finishes the debugger, releases the
 * mailbox, remembers whether the program called process.exit.
 */
void GameRunner::finished(void *opaque) {
    // the debugger first: it frees its JS values while the context is alive
    GameRunner *runner = (GameRunner *)opaque;
    runner->_debugger->finish();
    runner->_stop.finished();

    // process.exit: mainLoop() then ends qjsfx-run
    bool hasLoop = runner->_loop != nullptr;
    runner->_programExited = hasLoop && runner->_loop->exitedByProgram();
    runner->_loop = nullptr;
}

/**
 * Runs the light debugger requests, then returns non-zero to stop the JS
 * code if a stop was requested.
 */
int GameRunner::interrupt(JSRuntime *, void *opaque) {
    GameRunner *runner = (GameRunner *)opaque;
    runner->_debugger->poll();
    return runner->_stop.interrupt() ? 1 : 0;
}

/**
 * A module was read, not evaluated yet: the debugger may wait for the tool.
 */
void GameRunner::moduleLoaded(void *opaque, const char *name) {
    ((GameRunner *)opaque)->_debugger->moduleLoaded(name);
}
