/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The few system services the runtime needs: clock, sleep, threads, locks,
// random bytes, fatal stop. ONE implementation (system.cpp), on SDL3, the same
// for Windows, Linux and macOS: qjsfx runs on the desktop only. The names are
// those of qjsx's platform layer (platform.h), in the namespace sys, so that
// code copied from qjsx keeps its calls.
#pragma once

#include <stddef.h>
#include <stdint.h>

namespace sys {

/**
 * Milliseconds from an arbitrary origin, never going backwards. Signed on
 * purpose: deadlines minus now give negative delays for expired timers.
 */
int64_t monotonicMs();

/**
 * Nanoseconds of the same clock as monotonicMs (performance.now, the
 * measures of the frames).
 */
uint64_t monotonicNs();

/**
 * Stops the program after printing 'message' on stderr (abort). For what
 * nothing can go on after (out of memory).
 */
[[noreturn]] void fatal(const char *message);

/**
 * Blocks the calling thread (never the JS thread while JS code waits).
 */
void sleepMs(int64_t milliseconds);

/**
 * Fills 'buffer' with 'size' random bytes of cryptographic quality, from the
 * system's source. Any thread. Does not fail: a source that cannot answer is
 * fatal. The runtime goes through rt::randomBytes (random.h), which may
 * replace it by a reproducible sequence.
 */
void randomBytes(void *buffer, size_t size);

#ifdef QJSX_NATIVE_PROFILER
// Measure (QJSX_NATIVE_PROFILER, the build 'premake5 ... --native-profiler',
// Windows only; from qjsx, 2026-12-11): a sample of the native profiler that
// is not an instruction address.
const uint32_t NATIVE_SAMPLE_OUTSIDE = 0xFFFFFFF2;      // in a system library (a wait, I/O)
const uint32_t NATIVE_SAMPLE_C_LIBRARY = 0xFFFFFFF3;    // in the C library (malloc, free, memcpy...)

/**
 * Starts sampling, every 'intervalUs' microseconds, the instruction address
 * where the calling thread (the JS thread) is, into a new buffer of at most
 * 'capacity' samples (the previous one is freed). JS thread. False when it
 * cannot. A sample is the offset of the address from the base of the
 * executable (64-bit addresses do not fit), or a NATIVE_SAMPLE_* marker.
 */
bool nativeProfileStart(int intervalUs, int capacity);

/**
 * Stops sampling. Returns the samples, valid until the next start; '*count'
 * gets their number.
 */
const uint32_t *nativeProfileStop(int *count);
#endif

// How a thread is started.
struct ThreadOptions {
    const char *name;        // shown by debuggers
    size_t      stackSize;   // bytes; DEFAULT_STACK: SDL's default
};

const size_t DEFAULT_STACK = 0;

/**
 * Options of a thread with the default stack.
 */
inline ThreadOptions defaultThreadOptions(const char *name) {
    return ThreadOptions{ name, DEFAULT_STACK };
}

// Body of a thread started by startThread().
typedef void ThreadFunction(void *argument);

/**
 * Starts a detached thread running run(argument) (nobody joins it: the
 * thread ends when run returns). Returns false on failure; 'argument' is
 * then still owned by the caller.
 */
bool startThread(ThreadFunction *run, void *argument, ThreadOptions options);

/**
 * Atomic reference counting (gcc / clang builtins): adds 1, returns the new
 * value.
 */
inline int atomicIncrement(int *value) {
    return __atomic_add_fetch(value, 1, __ATOMIC_ACQ_REL);
}

/**
 * Subtracts 1, returns the new value (0: the last reference is gone).
 */
inline int atomicDecrement(int *value) {
    return __atomic_sub_fetch(value, 1, __ATOMIC_ACQ_REL);
}

// Mutex alone (no condition), recursive: the thread that holds it may lock
// it again, and must unlock it as many times (SDL's mutexes are recursive).
class Mutex {
public:
    /**
     * Creates the lock (unlocked).
     */
    Mutex();

    /**
     * Destroys the lock: must not be held.
     */
    ~Mutex();
    Mutex(const Mutex &) = delete;
    Mutex &operator=(const Mutex &) = delete;

    /**
     * Blocks until the calling thread holds the lock; returns at once if it
     * already holds it (recursive).
     */
    void  lock();

    /**
     * Releases one lock() of the calling thread.
     */
    void  unlock();

private:
    void *_mutex;  // SDL_Mutex; owned
};

// Mutex + condition: a queue filled by producer threads and emptied by the
// JS thread.
class Signal {
public:
    /**
     * Creates the lock (unlocked) and the condition.
     */
    Signal();

    /**
     * Destroys the lock and the condition: nobody may hold or wait on them.
     */
    ~Signal();
    Signal(const Signal &) = delete;
    Signal &operator=(const Signal &) = delete;

    /**
     * Blocks until the calling thread holds the lock.
     */
    void  lock();

    /**
     * Releases the lock held by the calling thread.
     */
    void  unlock();

    /**
     * Called with the lock held; releases it while waiting. timeoutMs < 0
     * waits forever. Returns false on timeout. May return early (spurious
     * wake up): the caller checks its own condition again.
     */
    bool  wait(int64_t timeoutMs);

    /**
     * Wakes EVERY thread waiting in wait() (lock held or not); each checks its
     * own condition. Nobody waiting: nothing is kept for a later wait():
     * change the state the waiters check under the lock, then notify.
     */
    void  notify();

private:
    void *_mutex;      // SDL_Mutex; owned
    void *_condition;  // SDL_Condition; owned
};

} // namespace sys
