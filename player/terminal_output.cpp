/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "terminal_output.h"

#ifdef _WIN32

#include <stdio.h>
#include <windows.h>

/**
 * True when the standard handle 'which' was redirected by whoever started
 * the player (a file, a pipe, NUL): a valid handle that is not a console.
 */
static bool isRedirected(DWORD which) {
    HANDLE handle = GetStdHandle(which);
    bool valid = handle != nullptr && handle != INVALID_HANDLE_VALUE && GetFileType(handle) != FILE_TYPE_UNKNOWN;

    DWORD mode = 0;
    bool console = valid && GetConsoleMode(handle, &mode);
    return valid && !console;
}

/**
 * stdout and stderr to the console of the parent terminal, unless
 * redirected; nothing when the parent has no console (a double-click).
 */
void attachTerminalOutput() {
    // what the terminal redirected stays as it is
    bool outputRedirected = isRedirected(STD_OUTPUT_HANDLE);
    bool errorRedirected = isRedirected(STD_ERROR_HANDLE);
    if (outputRedirected && errorRedirected) {
        return;
    }

    // the console of the terminal, if the player was started from one
    if (!AttachConsole(ATTACH_PARENT_PROCESS)) {
        return;
    }

    // the streams not redirected reopened on it
    if (!outputRedirected) {
        freopen("CONOUT$", "w", stdout);
    }

    if (!errorRedirected) {
        freopen("CONOUT$", "w", stderr);
    }
}

#else

/**
 * Nothing to do: the standard streams are the terminal's.
 */
void attachTerminalOutput() {
}

#endif
