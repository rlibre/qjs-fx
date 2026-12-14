/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The native module "qjsfx/camera" (doc/guide/camera.md), on SDL3's camera
// (built in our static SDL, Media Foundation on Windows):
//   listCameras()                       [{ id, name, position, modes }]
//   openCamera(id, { width, height, fps, format })   a Camera, its video started
//   camera.read(into?)                  the latest frame { pixels, timestamp }, or null
//   camera.state                        "pending" | "open" | "denied" | "lost" | "closed"
//   camera.stats                        { received, skipped, fps }
//   camera.width, height, fps; camera.close()
// Needs the permission "camera" (desktop.permissions.camera, --allow-camera).
// The ids are qjsfx's, kept while a camera stays plugged in: SDL's change
// each time its subsystem restarts (listCameras with no camera open).
// The JS thread calls SDL's camera functions (SDL allows any thread); the
// render thread, which gets SDL's events, says when a camera is unplugged
// (cameraRemoved). The cameras of a program close with it (their objects are
// finalized when its runtime is freed).
#pragma once

#include <stdint.h>

/**
 * Registers the native module "qjsfx/camera" (before the program runs).
 */
void             registerCameraModule();

/**
 * The render thread got SDL_EVENT_CAMERA_DEVICE_REMOVED for the camera 'id':
 * a program's camera of that id is "lost" from now. Any thread.
 */
void             cameraRemoved(uint32_t id);
