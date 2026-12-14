/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The system services of system.h on SDL3. Only the random bytes need the
// system itself (SDL has no source of cryptographic quality): one small part
// per system, as in qjsx's platform_host.cpp.
#include "system.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include <SDL3/SDL.h>

#if defined(_WIN32)
#include <windows.h>
#include <bcrypt.h>
#elif defined(__APPLE__)
#include <stdlib.h>
#else
#include <sys/random.h>
#endif

namespace sys {

// ### Clock, sleep, fatal stop #################################################

/**
 * Milliseconds of SDL's clock (the performance counter on Windows: it moves
 * every millisecond, unlike GetTickCount64 and its steps of 15.6 ms).
 */
int64_t monotonicMs() {
    return (int64_t)(SDL_GetTicksNS() / 1000000u);
}

/**
 * Nanoseconds of SDL's clock (the performance counter on Windows).
 */
uint64_t monotonicNs() {
    return SDL_GetTicksNS();
}

/**
 * Prints the message on stderr and aborts (a debugger or the system catches
 * it).
 */
void fatal(const char *message) {
    fprintf(stderr, "qjsfx: fatal: %s\n", message);
    fflush(stderr);
    abort();
}

/**
 * Blocks the calling thread.
 */
void sleepMs(int64_t milliseconds) {
    if (milliseconds > 0) {
        SDL_DelayNS((Uint64)milliseconds * 1000000u);
    }
}

// ### Random bytes #############################################################

/**
 * The system's generator: BCryptGenRandom on Windows (by pieces of at most
 * 4 GB: its size is a ULONG), arc4random_buf on macOS (never fails), getrandom
 * on Linux (again after an interruption or a partial answer).
 */
void randomBytes(void *buffer, size_t size) {
#if defined(_WIN32)
    uint8_t *next = (uint8_t *)buffer;

    while (size > 0) {
        // one piece
        ULONG piece = size > 0xFFFFFFFFu ? 0xFFFFFFFFu : (ULONG)size;
        NTSTATUS status = BCryptGenRandom(nullptr, next, piece, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
        if (status != 0) {
            fatal("the system gave no random bytes (BCryptGenRandom)");
        }

        // the rest
        next += piece;
        size -= piece;
    }
#elif defined(__APPLE__)
    arc4random_buf(buffer, size);
#else
    uint8_t *next = (uint8_t *)buffer;

    while (size > 0) {
        // as many as it gives; interrupted: again
        ssize_t got = getrandom(next, size, 0);
        if (got < 0 && errno == EINTR) {
            continue;
        }

        // no answer at all: nothing can go on without random numbers
        if (got <= 0) {
            fatal("the system gave no random bytes (getrandom)");
        }

        // the rest
        next += got;
        size -= (size_t)got;
    }
#endif
}

// ### Threads ##################################################################

namespace {

// What a new thread receives: its body and its argument.
struct ThreadStart {
    ThreadFunction *run;       // the body
    void           *argument;  // given to it; owned by the body from then
};

/**
 * Entry point of the threads made by startThread(): frees the start record,
 * runs the body.
 */
int threadEntry(void *parameter) {
    ThreadStart start = *(ThreadStart *)parameter;
    free(parameter);
    start.run(start.argument);
    return 0;
}

} // namespace

/**
 * A detached SDL thread, with its stack size when one is given.
 */
bool startThread(ThreadFunction *run, void *argument, ThreadOptions options) {
    // the start record, freed by the thread
    ThreadStart *start = (ThreadStart *)malloc(sizeof(ThreadStart));
    if (start == nullptr) {
        fatal("out of memory starting a thread");
    }

    start->run = run;
    start->argument = argument;

    // the thread: name and stack through SDL's properties
    SDL_PropertiesID properties = SDL_CreateProperties();
    SDL_SetPointerProperty(properties, SDL_PROP_THREAD_CREATE_ENTRY_FUNCTION_POINTER, (void *)threadEntry);
    SDL_SetStringProperty(properties, SDL_PROP_THREAD_CREATE_NAME_STRING, options.name);
    SDL_SetPointerProperty(properties, SDL_PROP_THREAD_CREATE_USERDATA_POINTER, start);
    if (options.stackSize != DEFAULT_STACK) {
        SDL_SetNumberProperty(properties, SDL_PROP_THREAD_CREATE_STACKSIZE_NUMBER, (Sint64)options.stackSize);
    }

    SDL_Thread *thread = SDL_CreateThreadWithProperties(properties);
    SDL_DestroyProperties(properties);
    if (thread == nullptr) {
        free(start);
        return false;
    }

    // nobody joins it
    SDL_DetachThread(thread);
    return true;
}

// ### Locks ####################################################################

/**
 * An SDL mutex (recursive).
 */
Mutex::Mutex() {
    _mutex = SDL_CreateMutex();
    if (_mutex == nullptr) {
        fatal("SDL_CreateMutex failed");
    }
}

/**
 * Destroys it.
 */
Mutex::~Mutex() {
    SDL_DestroyMutex((SDL_Mutex *)_mutex);
}

/**
 * Takes it.
 */
void Mutex::lock() {
    SDL_LockMutex((SDL_Mutex *)_mutex);
}

/**
 * Releases it.
 */
void Mutex::unlock() {
    SDL_UnlockMutex((SDL_Mutex *)_mutex);
}

/**
 * An SDL mutex and condition.
 */
Signal::Signal() {
    _mutex = SDL_CreateMutex();
    _condition = SDL_CreateCondition();
    if (_mutex == nullptr || _condition == nullptr) {
        fatal("SDL_CreateMutex / SDL_CreateCondition failed");
    }
}

/**
 * Destroys them.
 */
Signal::~Signal() {
    SDL_DestroyCondition((SDL_Condition *)_condition);
    SDL_DestroyMutex((SDL_Mutex *)_mutex);
}

/**
 * Takes the lock.
 */
void Signal::lock() {
    SDL_LockMutex((SDL_Mutex *)_mutex);
}

/**
 * Releases the lock.
 */
void Signal::unlock() {
    SDL_UnlockMutex((SDL_Mutex *)_mutex);
}

/**
 * Waits on the condition, the lock released meanwhile; false on timeout.
 */
bool Signal::wait(int64_t timeoutMs) {
    // forever: SDL's -1; else the delay, at most what SDL's int32 holds
    Sint32 timeout = -1;
    if (timeoutMs >= 0) {
        timeout = timeoutMs > 0x7FFFFFFF ? 0x7FFFFFFF : (Sint32)timeoutMs;
    }

    return SDL_WaitConditionTimeout((SDL_Condition *)_condition, (SDL_Mutex *)_mutex, timeout);
}

/**
 * Wakes every waiter.
 */
void Signal::notify() {
    SDL_BroadcastCondition((SDL_Condition *)_condition);
}

} // namespace sys
