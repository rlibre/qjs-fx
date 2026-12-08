/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of newFont() keeping its own copy of the file (graphics/font.cpp,
// 2026-12-08): FreeType reads the bytes of a font as long as it lives, and
// once read them in place in the program's buffer. A font over a buffer of
// the JS heap must survive that buffer transferred away and freed, or shrunk;
// the memory freed is taken again and filled with junk, then the same text
// is measured again (font.width() loads every glyph not rendered yet from the
// file's bytes). Before the fix the width went from 324 to 7220.
import { newFont } from "qjsfx/graphics";
import { Tests } from "test/assert";
import fontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };

const t = new Tests("fontcopy");

const SAMPLE = "Wavy jumps of quartz";
const SIZE = 32;

/**
 * Transfers the buffer of 'array' to a new buffer, dropped when this returns:
 * 'array' is detached and the bytes are freed.
 */
function moveAway(array) {
    const moved = array.buffer.transfer();
    return moved.byteLength;
}

/**
 * Allocates a few buffers of 'size' bytes filled with junk, kept: the memory
 * just freed is likely among them.
 */
function reuseMemory(size) {
    const kept = [];
    for (let i = 0; i < 8; i++) {
        const block = new Uint8Array(size);
        block.fill(0x5a);
        kept.push(block);
    }

    return kept;
}

export function load() {
    // the reference: a font over the bytes of the package (never freed)
    const reference = newFont(fontFile, SIZE).width(SAMPLE);
    t.check("the reference width is measured", reference > 0, `${reference}`);

    // a font over a copy of the bytes in the JS heap, its buffer transferred
    // away and freed, the memory reused
    const copy = new Uint8Array(fontFile);
    const transferred = newFont(copy, SIZE);
    t.equal("a font over a JS buffer: the same width", transferred.width(SAMPLE), reference);

    const movedSize = moveAway(copy);
    const junk = reuseMemory(fontFile.length);
    t.check("the buffer was transferred (detached)", copy.byteLength === 0 && movedSize === fontFile.length);
    t.equal("after the transfer: the same width", transferred.width(SAMPLE), reference);

    // a font over a resizable buffer, shrunk to 16 bytes, the memory reused
    const resizable = new ArrayBuffer(fontFile.length, { maxByteLength: fontFile.length });
    new Uint8Array(resizable).set(fontFile);
    const shrunk = newFont(new Uint8Array(resizable), SIZE);
    resizable.resize(16);
    junk.push(...reuseMemory(fontFile.length));
    t.equal("after the buffer shrunk: the same width", shrunk.width(SAMPLE), reference);

    t.done();
}
