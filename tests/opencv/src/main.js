/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of the plugin opencv (plugins/opencv, its functions generated from
// OpenCV's headers): the API of cv2 on NDArrays, the results written into a
// destination given, regions and channels, the results of several values,
// the simple types, the errors.
import { NDArray } from "qjsfx/ndarray";
import * as cv from "plugin/opencv";
import { Tests } from "test/assert";

const t = new Tests("opencv");

/**
 * An RGBA image of 'height' x 'width' filled with 'rgba'.
 */
function filled(height, width, rgba) {
    const image = new NDArray([height, width, 4], "uint8");
    for (let i = 0; i < height * width; i++) {
        image.data.set(rgba, i * 4);
    }

    return image;
}

/**
 * The module: its constants, NDArray again.
 */
function module() {
    t.check("cv.NDArray is qjsfx/ndarray's", cv.NDArray === NDArray);
    t.equal("a constant", cv.THRESH_BINARY, 0);
    t.equal("a constant of base.hpp", cv.BORDER_DEFAULT, 4);
    t.equal("a constant of a class", cv.TermCriteria_EPS, 2);
    t.check("COLOR_RGBA2GRAY", typeof cv.COLOR_RGBA2GRAY === "number");
}

/**
 * Colors, filters, results written in place.
 */
function images() {
    const red = filled(4, 6, [255, 0, 0, 255]);
    const gray = cv.cvtColor(red, cv.COLOR_RGBA2GRAY);
    t.equal("cvtColor: a gray image", [...gray.shape], [4, 6]);
    t.equal("cvtColor: red's gray", gray.data[0], 76);

    const blurred = cv.GaussianBlur(gray, { width: 3, height: 3 }, 1);
    t.equal("GaussianBlur: same shape", [...blurred.shape], [4, 6]);
    const again = cv.GaussianBlur(gray, { width: 3, height: 3 }, 1, blurred);
    t.check("GaussianBlur: the destination given, written in place", again === blurred);

    const added = cv.add(gray, 50);
    t.equal("add a number", added.data[0], 126);

    const [level, binary] = cv.threshold(gray, 100, 255, cv.THRESH_BINARY);
    t.equal("threshold: its value first", level, 100);
    t.equal("threshold: then the image", binary.data[0], 0);
}

/**
 * Contours, rectangles, measures.
 */
function shapes() {
    const mask = new NDArray([40, 60], "uint8");
    for (let y = 10; y < 30; y++) {
        mask.data.fill(255, y * 60 + 15, y * 60 + 45);
    }

    const [contours, hierarchy] = cv.findContours(mask, cv.RETR_EXTERNAL, cv.CHAIN_APPROX_SIMPLE);
    t.equal("findContours: one contour", contours.length, 1);
    t.equal("findContours: a contour of int32 [N, 1, 2]", [contours[0].dtype, contours[0].shape[1], contours[0].shape[2]], ["int32", 1, 2]);
    t.check("findContours: its hierarchy", hierarchy instanceof NDArray);
    t.equal("boundingRect", cv.boundingRect(contours[0]), { x: 15, y: 10, width: 30, height: 20 });
    t.equal("contourArea", cv.contourArea(contours[0]), 551);

    const [minimum, maximum, minimumAt, maximumAt] = cv.minMaxLoc(mask);
    t.equal("minMaxLoc: values then points", [minimum, maximum, minimumAt, maximumAt], [0, 255, { x: 0, y: 0 }, { x: 15, y: 10 }]);

    const moments = cv.moments(mask, true);
    t.equal("moments: an object", moments.m00, 600);
    t.equal("mean: 4 numbers", cv.mean(mask).length, 4);

    const kernel = cv.getStructuringElement(cv.MORPH_RECT, { width: 3, height: 3 });
    t.equal("a matrix returned", [...kernel.shape], [3, 3]);
    const rotated = cv.minAreaRect(contours[0]);
    t.equal("minAreaRect: { center, size, angle }", Object.keys(rotated), ["center", "size", "angle"]);
}

/**
 * Regions (in place, without copy), channels (copied in, refused out).
 */
function views() {
    const image = filled(20, 20, [0, 0, 0, 255]);
    const piece = image.region({ x: 5, y: 5, width: 10, height: 10 });
    cv.add(piece, [100, 0, 0, 0], piece);
    t.equal("a region written in place", image.data[(7 * 20 + 7) * 4], 100);
    t.equal("outside the region: unchanged", image.data[(2 * 20 + 2) * 4], 0);

    const [, binary] = cv.threshold(image.channel("red"), 50, 255, cv.THRESH_BINARY);
    t.equal("a channel as an input (copied)", binary.data[7 * 20 + 7], 255);
    t.throws("a channel as an output", () => cv.threshold(image, 50, 255, cv.THRESH_BINARY, image.channel("red")), "TypeError", "channel");
}

/**
 * Objects of OpenCV: made by a function, used by their methods, disposed.
 */
function objects() {
    const clahe = cv.createCLAHE(2, { width: 8, height: 8 });
    t.check("an object of its class", clahe instanceof cv.CLAHE);
    t.equal("a method returning a number", clahe.getClipLimit(), 2);
    t.equal("a method of its base (Algorithm)", typeof clahe.getDefaultName(), "string");

    const gray = new NDArray([32, 32], "uint8");
    gray.data.fill(80, 0, 512);
    t.equal("a method returning an array", [...clahe.apply(gray).shape], [32, 32]);

    clahe.dispose();
    t.throws("disposed", () => clahe.getClipLimit(), "Error", "disposed");
}

/**
 * The errors: arguments refused, OpenCV's own.
 */
function errors() {
    t.throws("a wrong argument", () => cv.GaussianBlur(/** @type {any} */ ("image"), { width: 3, height: 3 }, 1), "TypeError", "GaussianBlur(src, ksize, sigmaX[, dst");
    t.throws("a size not an object", () => cv.GaussianBlur(new NDArray([4, 4], "uint8"), /** @type {any} */ (3), 1), "TypeError", "ksize");
    t.throws("OpenCV's error", () => cv.GaussianBlur(new NDArray([4, 4], "uint8"), { width: 2, height: 2 }, 1), "Error", "OpenCV error");
    t.throws("too few arguments", () => /** @type {any} */ (cv.cvtColor)(new NDArray([4, 4], "uint8")), "TypeError", "arguments");
}

export function load() {
    module();
    images();
    shapes();
    views();
    objects();
    errors();
    t.done();
}
