/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * The cameras of the computer: webcams, USB cameras. A camera is opened in
 * the size, rate and format the program asks for; `read()` gives its latest
 * frame as an NDArray, which `image.replacePixels` draws and OpenCV takes.
 *
 * Needs the permission of the cameras: `"desktop": { "permissions": {
 * "camera": true } }` in qjsfx.json, or `--allow-camera` of qjsfx-run.
 *
 * @example
 * import { listCameras, openCamera } from "qjsfx/camera";
 * import { newImage } from "qjsfx/graphics";
 *
 * let camera, video, frame = null;
 *
 * export function load() {
 *     const [first] = listCameras();
 *     camera = openCamera(first.id, { width: 1280, height: 720, fps: 30, format: "rgba" });
 *     video = newImage(camera.width, camera.height);
 * }
 *
 * export function update(dt) {
 *     frame = camera.read(frame?.pixels);
 *     if (frame) {
 *         video.replacePixels(frame.pixels);
 *     }
 * }
 *
 * export function draw(g) {
 *     g.draw(video, g.width / 2, g.height / 2);
 * }
 *
 * @module qjsfx/camera
 */
declare module "qjsfx/camera" {
    import { NDArray } from "qjsfx/ndarray";

    /**
     * A way the camera delivers its frames itself.
     */
    interface CameraMode {
        /**
         * Pixels.
         */
        width: number;
        height: number;

        /**
         * Frames a second.
         */
        fps: number;

        /**
         * The camera's own format ("NV12", "YUY2", "MJPG"...).
         */
        format: string;
    }

    /**
     * A camera present.
     */
    interface CameraInfo {
        /**
         * The number to open it with; valid while it stays plugged in.
         */
        id: number;

        /**
         * Its name, as the system gives it.
         */
        name: string;

        /**
         * Where it looks: "unknown" for a USB camera.
         */
        position: "front" | "back" | "unknown";

        /**
         * What it delivers itself: a size and a rate of one of them need no
         * scaling.
         */
        modes: CameraMode[];
    }

    /**
     * How a camera is opened. A size or a rate left out is the camera's
     * first mode's.
     */
    interface CameraOptions {
        /**
         * The size of the frames, pixels: another size than the camera's is
         * scaled.
         */
        width?: number;
        height?: number;

        /**
         * The rate asked: the camera takes the nearest it has.
         */
        fps?: number;

        /**
         * "rgba" (4 channels) or "rgb" (3 channels); always given.
         */
        format: "rgba" | "rgb";
    }

    /**
     * A frame of a camera.
     */
    interface CameraFrame {
        /**
         * Its pixels, red first: `[height, width, 4]` ("rgba") or
         * `[height, width, 3]` ("rgb"), uint8.
         */
        pixels: NDArray<"uint8">;

        /**
         * When the camera took it, milliseconds on the clock of
         * `performance.now()`.
         */
        timestamp: number;
    }

    /**
     * What a camera received since it was opened.
     */
    interface CameraStats {
        /**
         * Frames delivered by the camera.
         */
        received: number;

        /**
         * Frames replaced by a newer one before a `read()`.
         */
        skipped: number;

        /**
         * The rate of the frames delivered, over the last second.
         */
        fps: number;
    }

    /**
     * A camera opened by {@link openCamera}.
     */
    class Camera {
        /**
         * Made by {@link openCamera} only.
         */
        private constructor();

        /**
         * The size of its frames, pixels.
         */
        readonly width: number;
        readonly height: number;

        /**
         * The rate it works at: the nearest it has to the one asked.
         */
        readonly fps: number;

        /**
         * "pending": the system waits for the user to allow the camera;
         * "open": the video comes; "denied": the user or the system refused
         * it; "lost": it was unplugged; "closed": `close()` was called.
         */
        readonly state: "pending" | "open" | "denied" | "lost" | "closed";

        /**
         * What it received since it was opened.
         */
        readonly stats: CameraStats;

        /**
         * The latest frame delivered since the previous call, or null when
         * none came (or the camera is not open). Never waits; the frames in
         * between are skipped.
         *
         * @param into an NDArray to write the frame into instead of a new
         *   one, when it has the frame's shape (uint8, contiguous).
         * @throws Error once the camera is closed.
         */
        read(into?: NDArray | null): CameraFrame | null;

        /**
         * Stops the camera. A program that ends closes its cameras.
         */
        close(): void;
    }

    /**
     * The cameras present now: an empty array when there is none. When no
     * camera is open, cameras plugged in since are seen too; right after a
     * camera is plugged in, this may wait a few seconds for the system to
     * start it. A camera keeps its id while it stays plugged in.
     *
     * @throws Error when the cameras are not granted.
     */
    function listCameras(): CameraInfo[];

    /**
     * Opens the camera `id` (of {@link listCameras}) and starts its video.
     *
     * @throws TypeError for a format not given, or an unknown option;
     *   Error when the cameras are not granted, or the camera is gone or
     *   cannot be opened.
     */
    function openCamera(id: number, options: CameraOptions): Camera;
}
