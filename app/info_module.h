/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The native module "sys/info" (user, 2026-12-14: the benchmarks say where
// they were measured):
//   import { systemInfo } from "sys/info";
//   const info = systemInfo();   // os, cpu, memory, gpu, display, build
// What the system does not tell is null, never a guess. No permission.
#pragma once

#include <webgpu/webgpu.h>

#include "frame_exchange.h"

/**
 * Reads what the module tells of the GPU from 'adapter' (main thread, after
 * startGpu, before any program runs; nullptr: no GPU, gpu is null).
 */
void             readGpuInfo(WGPUAdapter adapter);

/**
 * Registers the native module "sys/info" (before any program runs); it reads
 * how the frames are shown from 'exchange' (borrowed, outlives the programs).
 */
void             registerInfoModule(FrameExchange *exchange);
