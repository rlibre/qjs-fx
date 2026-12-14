/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The icon of a game ("icon" of qjsfx.json, user, 2026-12-08: its window and
// its executable): a square PNG, from ICON_MIN_SIDE to ICON_MAX_SIDE pixels,
// read and checked here. The build puts it into the package (entry
// ICON_ENTRY, named by the manifest's "icon"), which qjsfx-run and the player
// give to the window; `qjsfx build --executable` also makes it the icon of
// the executable file (executable.js). Without it, the default icon of
// qjsfx. Only its header is read here: the runner decodes it (lodepng, its
// size checked again first).
import * as fs from "sys/fs";
import { join } from "stdlib/path";

// The entry of the package that holds the icon.
export const ICON_ENTRY = "icon.png";

// The sides an icon may have, pixels: Windows shows icons up to 256 (larger
// ones it cannot keep in an executable), and below 16 nothing is seen.
const ICON_MIN_SIDE = 16;
const ICON_MAX_SIDE = 256;

// The first bytes of every PNG file, then the IHDR chunk: its length (13)
// and type, the width and the height (32 bits, big endian) at 16 and 20.
const PNG_SIGNATURE = [0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a];
const IHDR_TYPE = "IHDR";
const WIDTH_OFFSET = 16;
const HEIGHT_OFFSET = 20;
const HEADER_SIZE = 24;

/**
 * True when 'bytes' starts with the signature of a PNG and its IHDR chunk.
 */
function isPng(bytes) {
    const longEnough = bytes.length >= HEADER_SIZE;
    if (!longEnough) {
        return false;
    }

    const signed = PNG_SIGNATURE.every((byte, index) => bytes[index] === byte);
    const chunkType = String.fromCharCode(...bytes.subarray(12, 16));
    return signed && chunkType === IHDR_TYPE;
}

/**
 * The icon of 'project' (from loadProject): { path (as written in
 * qjsfx.json), data (the PNG's bytes), side (pixels) }, or null without
 * "icon". Throws an Error that says what is wrong with it: missing, not a
 * PNG, not square, too small or too large.
 */
export function readIcon(project) {
    if (project.icon === undefined) {
        return null;
    }

    // its bytes
    const where = `qjsfx.json: 'icon' (${project.icon})`;
    const file = join(project.directory, project.icon);
    if (!fs.existsSync(file)) {
        throw new Error(`${where}: no such file`);
    }

    const data = fs.readFileSync(file);
    if (!isPng(data)) {
        throw new Error(`${where}: not a PNG file`);
    }

    // its size, from its header
    const view = new DataView(data.buffer, data.byteOffset, data.byteLength);
    const width = view.getUint32(WIDTH_OFFSET);
    const height = view.getUint32(HEIGHT_OFFSET);
    if (width !== height) {
        throw new Error(`${where}: ${width} x ${height}, an icon must be square`);
    }

    const sideValid = width >= ICON_MIN_SIDE && width <= ICON_MAX_SIDE;
    if (!sideValid) {
        throw new Error(`${where}: ${width} x ${height}, an icon is ${ICON_MIN_SIDE} to ${ICON_MAX_SIDE} pixels a side`
            + ` (${ICON_MAX_SIDE} is best: Windows makes the small sizes from it)`);
    }

    return { path: project.icon, data, side: width };
}
