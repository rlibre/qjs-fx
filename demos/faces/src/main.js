/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Visages: the faces the camera sees, found by a cascade of OpenCV
// (plugin/opencv, cv.CascadeClassifier) and framed on the video. The
// camera is chosen in the menu at the top right. The detection runs on the
// frame in gray, made smaller: its time is shown with the number of faces
// and the rate of the camera.
import { listCameras, openCamera } from "qjsfx/camera";
import { newFont, newImage } from "qjsfx/graphics";
import * as cv from "plugin/opencv";
import { Ui, Page, HBox, Label, Dropdown } from "stdlib/ui";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import cascadeFile from "./lbpcascade_frontalface_improved.xml" with { type: "bytes" };

const WIDTH = 1280;                 // pixels of the video asked for
const HEIGHT = 720;
const DETECTION_WIDTH = 640;        // pixels: the frame is made this wide for the detection
const SMALLEST_FACE = 45;           // pixels of the smaller frame: the window of the cascade
const BAR_HEIGHT = 48;              // pixels of the interface: the bar at the top
const REPORT_PERIOD = 500;          // ms between two updates of the figures

// the interface
let ui;
let font;
let statusLabel;

// the camera and its video
let cameras = [];                   // what listCameras() gave
let camera = null;                  // the camera open, or null
let video = null;                   // its image on the GPU
let frame = null;                   // its latest frame (its pixels kept for the next)

// the detection: its cascade, its arrays kept from frame to frame, the
// faces found (in pixels of the video)
let cascade;
let gray = null;
let small = null;
let equalized = null;
let faces = [];

// the figures shown
let detectionTime = 0;              // ms, summed since the last report
let detections = 0;
let lastReport = 0;

/**
 * The cascade of faces, read from the file imported into the package: in
 * memory, as files never reach OpenCV.
 */
function loadCascade() {
    const text = new TextDecoder().decode(cascadeFile);
    const storage = new cv.FileStorage(text, cv.FileStorage_READ | cv.FileStorage_MEMORY);
    const loaded = new cv.CascadeClassifier();
    loaded.read(storage.getFirstTopLevelNode());
    storage.release();
    return loaded;
}

/**
 * Opens the camera of the list at 'index', after closing the one open.
 */
function openSelected(index) {
    // the one open: closed, its frames forgotten
    if (camera !== null) {
        camera.close();
    }

    frame = null;
    faces = [];

    // the new one, and an image of its size
    camera = openCamera(cameras[index].id, { width: WIDTH, height: HEIGHT, fps: 30, format: "rgba" });
    video = newImage(camera.width, camera.height);
}

/**
 * The faces of the frame 'pixels' (RGBA): gray, smaller, its contrast
 * spread, then the cascade; their rectangles brought back to the video.
 */
function detect(pixels) {
    // gray, at the size of the detection
    const scale = DETECTION_WIDTH / pixels.shape[1];
    const size = { width: DETECTION_WIDTH, height: Math.round(pixels.shape[0] * scale) };
    gray = cv.cvtColor(pixels, cv.COLOR_RGBA2GRAY, gray);
    small = cv.resize(gray, size, small, 0, 0, cv.INTER_AREA);
    equalized = cv.equalizeHist(small, equalized);

    // the faces, in pixels of the smaller frame
    const minimum = { width: SMALLEST_FACE, height: SMALLEST_FACE };
    const found = cascade.detectMultiScale(equalized, 1.1, 4, 0, minimum);

    // back to the video
    return found.map(face => ({
        x: face.x / scale,
        y: face.y / scale,
        width: face.width / scale,
        height: face.height / scale,
    }));
}

/**
 * The figures of the bar: the faces, the time of the detection, the rate
 * of the camera.
 */
function report() {
    const mean = detections > 0 ? detectionTime / detections : 0;
    const rate = camera !== null ? camera.stats.fps.toFixed(1) : "0";
    const plural = faces.length > 1 ? "s" : "";
    statusLabel.text = `${faces.length} visage${plural}  ·  détection ${mean.toFixed(1)} ms  ·  caméra ${rate} i/s`;
    detectionTime = 0;
    detections = 0;
}

export function load() {
    cascade = loadCascade();
    cameras = listCameras();

    // the bar: the title, the figures, the menu of the cameras at the right
    font = newFont(regularFile, 17);
    ui = new Ui({ font });
    statusLabel = new Label({ text: "" });
    const names = cameras.map(info => info.name);
    const menu = new Dropdown({
        items: names,
        selected: cameras.length > 0 ? 0 : -1,
        placeholder: "Aucune caméra",
        width: 320,
        onSelect: index => openSelected(index),
    });

    ui.show(new Page({
        style: { paddingX: 0, paddingY: 0 },
        children: [
            new HBox({
                height: BAR_HEIGHT,
                align: "center",
                gap: 16,
                style: { paddingX: 14, background: [0.11, 0.13, 0.16, 0.92] },
                children: [
                    new Label({ text: "Visages" }),
                    statusLabel,
                    new HBox({ grow: 1 }),
                    menu,
                ],
            }),
        ],
    }));

    // the first camera, if any
    if (cameras.length > 0) {
        openSelected(0);
    }
}

export function update() {
    // the latest frame: shown, and its faces found
    const latest = camera !== null && camera.state === "open" ? camera.read(frame?.pixels) : null;
    if (latest !== null) {
        frame = latest;
        video.replacePixels(frame.pixels);

        const before = performance.now();
        faces = detect(frame.pixels);
        detectionTime += performance.now() - before;
        detections++;
    }

    // the figures, twice a second
    const now = performance.now();
    if (now - lastReport >= REPORT_PERIOD) {
        report();
        lastReport = now;
    }
}

/**
 * A message in the middle of the window.
 */
function message(g, text) {
    g.font(font);
    g.color(0.7, 0.74, 0.78);
    g.print(text, (g.width - font.width(text)) / 2, g.height / 2);
}

export function draw(g) {
    g.clear(0.07, 0.08, 0.09);

    // the video, as large as the window allows under the bar
    const top = BAR_HEIGHT * g.devicePixelRatio;
    const hasVideo = video !== null && frame !== null;
    if (hasVideo) {
        const scale = Math.min(g.width / video.width, (g.height - top) / video.height);
        const left = (g.width - video.width * scale) / 2;
        const upper = top + (g.height - top - video.height * scale) / 2;
        g.color(1, 1, 1);
        g.draw(video, left + (video.width * scale) / 2, upper + (video.height * scale) / 2, 0, scale);

        // a green frame around each face
        g.color(0.25, 0.9, 0.4);
        for (const face of faces) {
            const x = left + face.x * scale;
            const y = upper + face.y * scale;
            const w = face.width * scale;
            const h = face.height * scale;
            g.line(x, y, x + w, y, 3);
            g.line(x + w, y, x + w, y + h, 3);
            g.line(x + w, y + h, x, y + h, 3);
            g.line(x, y + h, x, y, 3);
        }
    } else if (cameras.length === 0) {
        message(g, "Aucune caméra branchée.");
    } else if (camera !== null && camera.state === "denied") {
        message(g, "L'accès à la caméra est refusé.");
    } else if (camera !== null && camera.state === "lost") {
        message(g, "La caméra a été débranchée.");
    } else {
        message(g, "Démarrage de la caméra…");
    }

    ui.draw(g);
}

export function mousepressed(x, y, button) { ui.mousepressed(x, y, button); }
export function mousereleased(x, y, button) { ui.mousereleased(x, y, button); }
export function mousemoved(x, y) { ui.mousemoved(x, y); }
export function wheelmoved(dx, dy) { ui.wheelmoved(dx, dy); }
export function keypressed(key, scancode, repeat) { ui.keypressed(key, scancode, repeat); }
export function textinput(text) { ui.textinput(text); }
