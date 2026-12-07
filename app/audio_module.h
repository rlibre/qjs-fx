/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Sound, with SDL3_mixer (3rdparty, built with the WAV, OGG Vorbis, MP3 and
// FLAC decoders), and the native module "qjsfx/audio" (API agreed by the
// user, 2026-12-05):
//   import { newSound, setVolume } from "qjsfx/audio";
//   const boom = newSound(bytes, { stream = false });
//       a sound from the bytes of a WAV / OGG / MP3 / FLAC file (an import
//       with { type: "bytes" }): decoded into memory at once (sound effects),
//       or with stream: true decoded while it plays (music); boom.duration
//       in seconds (-1 when the file does not say)
//   const voice = boom.play({ volume = 1, pan = 0, pitch = 1, loop = false });
//       plays it: volume 0..1 (more amplifies), pan -1 left .. 1 right,
//       pitch a speed ratio (2: an octave up, faster), loop for ever
//   voice.stop(), voice.isPlaying(), voice.setVolume(v), voice.setPan(p),
//   voice.setPitch(r)                  while it plays
//   setVolume(v)                       the volume of everything
// A voice plays to its end even when the program drops it. The mixing runs
// on SDL's audio thread; these calls come from the JS thread (SDL3_mixer is
// safe from any thread). Every voice of a program stops when it ends.
#pragma once

/**
 * Opens the audio device and the mixer (once, before any program runs).
 * False after printing why: the programs then get an error from newSound().
 */
bool             startAudio();

/**
 * Closes the mixer and the device (at the end).
 */
void             stopAudio();

/**
 * The start of a run: every voice free, the volume of everything at 1.
 */
void             beginAudioRun();

/**
 * The end of a run: every voice stopped (the sounds of the program are
 * freed with it).
 */
void             endAudioRun();

/**
 * Registers the native module "qjsfx/audio" (before any program runs).
 */
void             registerAudioModule();
