/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of qjsfx/camera (app/camera_module.cpp) without opening a camera: the
// machine running the tests may have none, and a test must not turn one on.
// The list of the cameras and its form, then what openCamera refuses. The
// cameras opened for real are tried by hand (doc/guide/camera.md).
import { listCameras, openCamera } from "qjsfx/camera";
import { Tests } from "test/assert";

const t = new Tests("camera");

export function load() {
    // the list, of the cameras present (maybe none), twice: the second
    // starts the cameras again (none open)
    const cameras = listCameras();
    t.check("a list", Array.isArray(cameras));
    t.equal("listed again: the same ids", listCameras().map(camera => camera.id), cameras.map(camera => camera.id));

    for (const camera of cameras) {
        t.check("an id", Number.isInteger(camera.id) && camera.id > 0);
        t.check("a name", typeof camera.name === "string");
        t.check("a position", ["front", "back", "unknown"].includes(camera.position));
        t.check("modes", camera.modes.every(mode => mode.width > 0 && mode.height > 0 && typeof mode.format === "string"));
    }

    // what openCamera refuses
    t.throws("no options", () => openCamera(1, /** @type {any} */ (undefined)), "TypeError");
    t.throws("no format", () => openCamera(1, /** @type {any} */ ({ width: 640 })), "TypeError", "format");
    t.throws("an unknown format", () => openCamera(1, /** @type {any} */ ({ format: "yuv" })), "TypeError", "format");
    t.throws("an unknown option", () => openCamera(1, /** @type {any} */ ({ format: "rgba", zoom: 2 })), "TypeError");
    t.throws("no such camera", () => openCamera(0, { format: "rgba" }), "Error", "no camera");
    t.throws("an id of no camera", () => openCamera(4000000000, { format: "rgb" }), "Error", "no camera");

    t.done();
}
