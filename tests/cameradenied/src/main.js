/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of qjsfx/camera without the permission of the cameras: nothing is
// listed nor opened.
import { listCameras, openCamera } from "qjsfx/camera";
import { Tests } from "test/assert";

const t = new Tests("cameradenied");

export function load() {
    t.throws("listCameras refused", () => listCameras(), "Error", "not granted");
    t.throws("openCamera refused", () => openCamera(1, { format: "rgba" }), "Error", "not granted");
    t.done();
}
