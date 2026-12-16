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
import cascadeFile from "./lbpcascade_frontalface_improved.xml" with { type: "bytes" };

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
 * cv2's names: the aliases OpenCV gives (integral2, sumElems...).
 */
function aliases() {
    t.check("integral2", typeof cv.integral2 === "function");
    t.check("sumElems", typeof cv.sumElems === "function");
    t.check("no sum (cv2 names it sumElems)", /** @type {any} */ (cv).sum === undefined);
    t.equal("sumElems of [1, 2, 3]", cv.sumElems(NDArray.from([1, 2, 3], "float64"))[0], 6);
}

/**
 * Files never reach OpenCV: no file name, FileStorage in memory only.
 */
function files() {
    const clahe = cv.createCLAHE();
    t.check("no save(filename)", /** @type {any} */ (clahe).save === undefined);
    t.check("no CascadeClassifier.load(filename)", /** @type {any} */ (cv.CascadeClassifier.prototype).load === undefined);
    t.throws("FileStorage on a file", () => new cv.FileStorage("settings.yml", cv.FileStorage_READ), "Error", "in memory only");

    // written in memory, read again
    const written = new cv.FileStorage("", cv.FileStorage_WRITE | cv.FileStorage_MEMORY | cv.FileStorage_FORMAT_YAML);
    written.write("level", 128);
    written.write("ratio", 0.5);
    written.write("name", "washer");
    const text = written.releaseAndGetString();
    t.check("written as YAML", text.includes("level: 128"));

    const read = new cv.FileStorage(text, cv.FileStorage_READ | cv.FileStorage_MEMORY);
    t.check("opened", read.isOpened());
    t.equal("an integer", read.getNode("level").real(), 128);
    t.equal("a number", read.getNode("ratio").real(), 0.5);
    t.equal("a string", read.getNode("name").string(), "washer");
    t.equal("the keys", read.root().keys(), ["level", "ratio", "name"]);
    t.check("a node is an object", read.getNode("level") instanceof cv.FileNode);

    // an object of OpenCV written into it (CLAHE writes an empty map: its
    // implementation keeps Algorithm's write, as in cv2; YAML, where an
    // empty map reads back as a map)
    const out = new cv.FileStorage("", cv.FileStorage_WRITE | cv.FileStorage_MEMORY | cv.FileStorage_FORMAT_YAML);
    clahe.write(out, "clahe");
    const settings = new cv.FileStorage(out.releaseAndGetString(), cv.FileStorage_READ | cv.FileStorage_MEMORY);
    t.check("Algorithm.write(storage, name): its node", settings.getNode("clahe").isMap());
}

/**
 * A node points into its FileStorage and keeps it alive: the storage
 * collected or disposed, its nodes and their children still read it.
 */
function nodes() {
    const text = "%YAML:1.0\n---\nname: washer\nsizes: [ 3, 5 ]\n";
    const flags = cv.FileStorage_READ | cv.FileStorage_MEMORY;

    // the storage collected (unreachable once getNode returns)
    t.equal("a node, its storage collected", new cv.FileStorage(text, flags).getNode("name").string(), "washer");
    const sizes = new cv.FileStorage(text, flags).getNode("sizes");
    t.equal("a child, its storage collected", sizes.at(1).real(), 5);

    // the storage disposed, other storages made in its memory
    const storage = new cv.FileStorage(text, flags);
    const name = storage.getNode("name");
    const root = storage.root();
    storage.dispose();
    const others = [];
    for (let i = 0; i < 20; i++) {
        others.push(new cv.FileStorage("%YAML:1.0\n---\nother: 1\n", flags));
    }

    t.throws("the storage disposed", () => storage.getNode("name"), "Error", "disposed");
    t.equal("a node, its storage disposed", name.string(), "washer");
    const child = root.getNode("sizes");
    root.dispose();
    t.equal("a child of a node disposed", child.at(0).real(), 3);

    // the storage released: its nodes refused by OpenCV
    const released = new cv.FileStorage(text, flags);
    const kept = released.getNode("name");
    released.release();
    t.throws("a node, its storage released", () => kept.string(), "Error", "OpenCV error");
    t.check("no open (new FileStorage reads new content)", /** @type {any} */ (cv.FileStorage.prototype).open === undefined);
}

/**
 * The integers (an int, the fields of a size, a point, a rectangle...):
 * whole and of an int's range, else refused.
 */
function integers() {
    const image = new NDArray([8, 8], "uint8");
    const notIntegers = [["a fraction", 3.5], ["NaN", NaN], ["Infinity", Infinity], ["beyond an int", 2 ** 32 + 3]];

    for (const [label, width] of notIntegers) {
        t.throws(`a size of ${label}`, () => cv.GaussianBlur(image, { width, height: 3 }, 1), "TypeError", "of integers");
    }

    t.throws("an int of a fraction", () => cv.copyMakeBorder(image, 1.5, 0, 0, 0, cv.BORDER_CONSTANT), "TypeError", "top");
    t.throws("a point of a fraction", () => cv.ellipse2Poly({ x: 0.5, y: 0 }, { width: 2, height: 2 }, 0, 0, 360, 90), "TypeError", "center");
    t.throws("a list of integers with a fraction", () => cv.calcHist([image], [0.5], /** @type {any} */ (null), [4], [0, 256]), "TypeError", "channels");
    const corners = NDArray.from([[4, 4]], "float32");
    const criteria = { type: cv.TermCriteria_COUNT, maxCount: NaN, epsilon: 0.1 };
    t.throws("a criteria of NaN", () => cv.cornerSubPix(new NDArray([8, 8], "float32"), corners, { width: 1, height: 1 }, { width: -1, height: -1 }, criteria), "TypeError", "criteria");

    // the least int: accepted (OpenCV refuses it as a border, clips it as a point)
    t.throws("the least int reaches OpenCV", () => cv.copyMakeBorder(image, -2147483648, 0, 0, 0, cv.BORDER_CONSTANT), "Error", "OpenCV error");
    const clipped = cv.clipLine({ x: 0, y: 0, width: 10, height: 10 }, { x: -2147483648, y: 5 }, { x: 5, y: 5 });
    t.equal("a point of the least int", clipped, [true, { x: 0, y: 5 }, { x: 5, y: 5 }]);
}

/**
 * The strings: a \0 refused (OpenCV reads its strings as C strings and
 * would cut them there).
 */
function strings() {
    const out = new cv.FileStorage("", cv.FileStorage_WRITE | cv.FileStorage_MEMORY | cv.FileStorage_FORMAT_YAML);
    t.throws("a value with \\0", () => out.write("name", "wash\0er"), "TypeError", "write(name, val)");
    t.throws("a name with \\0", () => out.write("na\0me", 1), "TypeError", "without \\0");
    t.throws("a list with \\0", () => out.write("names", ["washer", "wash\0er"]), "TypeError", "write(name, val)");
    out.write("name", "washer");

    const read = new cv.FileStorage(out.releaseAndGetString(), cv.FileStorage_READ | cv.FileStorage_MEMORY);
    t.throws("a key with \\0", () => read.getNode("name\0zzz"), "TypeError", "without \\0");
    t.equal("a string without \\0", read.getNode("name").string(), "washer");
    t.throws("a text with \\0", () => cv.putText(new NDArray([16, 16], "uint8"), "a\0b", { x: 0, y: 10 }, cv.FONT_HERSHEY_SIMPLEX, 0.5, 255), "TypeError", "without \\0");
}

/**
 * A cascade read from a file imported into the package.
 */
function cascades() {
    const faces = new cv.CascadeClassifier();
    t.check("new: empty", faces.empty());
    t.throws("detect without a cascade", () => faces.detectMultiScale(new NDArray([64, 64], "uint8")), "Error", "OpenCV error");

    const storage = new cv.FileStorage(new TextDecoder().decode(cascadeFile), cv.FileStorage_READ | cv.FileStorage_MEMORY);
    t.check("read", faces.read(storage.getFirstTopLevelNode()));
    t.check("not empty", !faces.empty());
    t.equal("its window", faces.getOriginalWindowSize(), { width: 45, height: 45 });

    const plain = new NDArray([120, 160], "uint8");
    plain.data.fill(128);
    t.equal("no face in a plain image", faces.detectMultiScale(plain), []);
    t.equal("detectMultiScale2: rects and counts", faces.detectMultiScale2(plain, 1.2, 3), [[], []]);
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
    aliases();
    files();
    nodes();
    integers();
    strings();
    cascades();
    errors();
    t.done();
}
