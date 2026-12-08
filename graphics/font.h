/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Fonts with FreeType (trial 4b): a glyph is rendered the FIRST time it is
// drawn, packed into a page of its font (an image, shelves of rows), the
// frame being built noting the rectangle for the render thread to upload;
// then it is a quad of that image like a sprite. Each font has its own
// pages (user, 2026-12-05: one atlas shared by every font filled up and was
// never emptied): a new one when the last is full, all of them handed back
// when the font is closed (closeFont gives their images to a retirer: the
// render thread frees them once no frame draws them). Any Unicode
// character of the font (UTF-8 text), normal hinting, kerning from the GPOS
// table (gpos_kerning.h) else from the old 'kern' table, each pair looked up
// once. JS thread only (FreeType's library and faces are used there alone).
//
// Text drawn scaled or turned (user, 2026-12-07: the UI at 150 %; trial
// temp/sdftrial) takes its glyphs' SHAPES from signed distance fields
// instead: FreeType's SDF renderer, once per glyph at SDF_SIZE pixels, into
// pages of their own; the shader computes the coverage from the distance at
// any scale (renderer.cpp, SHAPE_GLYPH_SDF). The advances and the kerning
// stay those of the font's size (the layout measured is the one drawn). The
// SDF face is opened, and its pages made, the first time a scaled text
// needs them.
#pragma once

#include <stdint.h>

#include "frame.h"
#include "gpos_kerning.h"

// FreeType's types, without its headers here.
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_FaceRec_ *FT_Face;

// The pixels per em of the SDF glyphs, and how far (in those pixels) their
// distances reach out of and into the outline (FreeType's default spread).
static const int SDF_SIZE = 48;
static const int SDF_SPREAD = 8;

// A page of a font: an image its glyphs go into, packed in shelves.
struct GlyphPage {
    Image             *image;          // owned until the font is closed: white glyphs, alpha = coverage, premultiplied
    int                shelfX;         // where the next glyph goes on the current shelf
    int                shelfY;         // top of the current shelf
    int                shelfHeight;    // tallest glyph on it
};

// The pages of glyphs of one kind (bitmaps, or SDF).
struct GlyphAtlas {
    GlyphPage        **pages;          // memory::allocate'd array of its pages, owned; the last one is filled
    int                pageCount;      // pages in it
    int                pageSide;       // pixels of a side of its pages
    bool               oneChannel;     // its pages are one-channel images (the SDF: the distances)
};

// Takes the image of a page of a closed font (the render thread frees it
// once no frame draws it).
typedef void ImageRetirer(void *opaque, Image *image);

// A glyph of a font, once rendered.
struct Glyph {
    uint32_t           codepoint;      // its character; 0: free slot of the table
    uint32_t           index;          // FreeType's glyph index (kerning)
    float              advance;        // pen move after it, pixels
    int                left;           // bitmap left from the pen, pixels (an SDF glyph: SDF pixels)
    int                top;            // bitmap top above the baseline, pixels (an SDF glyph: SDF pixels)
    int                width;          // bitmap size, pixels (0: nothing drawn, a space)
    int                height;
    Image             *page;           // the image of the page it is in (of its font); nullptr: none
    float              u0;             // its rectangle in the page, 0..1
    float              v0;
    float              u1;
    float              v1;
};

// The kerning of a pair of glyphs, once looked up.
struct KernPair {
    uint32_t           key;            // left glyph << 16 | right glyph
    bool               used;           // the slot holds a pair
    float              kerning;        // added to the left glyph's advance, pixels
};

// A font at one pixel size.
struct Font {
    FT_Face            face;           // owned
    FT_Library         library;        // borrowed: opens the SDF face
    uint8_t           *data;           // memory::allocate'd copy of the file, owned; FreeType reads it in place
    size_t             dataSize;       // bytes of it
    int                pixelSize;      // pixels per em
    GlyphAtlas         atlas;          // the pages of its bitmap glyphs
    FT_Face            sdfFace;        // owned: the same file at SDF_SIZE; nullptr: not opened yet
    GlyphAtlas         sdfAtlas;       // the pages of its SDF glyphs
    Glyph             *sdfGlyphs;      // memory::allocate'd hash table of the SDF glyphs; nullptr: none yet
    float              ascent;         // top of the line to the baseline, pixels
    float              lineHeight;     // from one line to the next, pixels
    float              unitsToPixels;  // font units -> pixels at this size
    GposKerning        gpos;           // owned: GPOS kerning; empty without
    bool               hasKernTable;   // the face has an old 'kern' table (FreeType reads it)
    KernPair          *pairs;          // memory::allocate'd hash table of the pairs looked up
    int                pairCount;      // pairs in it
    Glyph             *glyphs;         // memory::allocate'd hash table of the glyphs rendered
};

/**
 * Opens the font held in 'data' ('size' bytes of a TTF / OTF file, copied:
 * the caller's bytes need not outlive the call) at 'pixelSize' pixels per
 * em; its glyphs go into pages of its own. nullptr on failure, with a
 * message in 'error' (at most 'errorSize' bytes, always ended).
 */
Font            *openFont(FT_Library library, const uint8_t *data, size_t size, int pixelSize, char *error,
                          size_t errorSize);

/**
 * Closes the font: the image of each of its pages goes to retire(opaque,
 * image), which owns it from then on.
 */
void             closeFont(Font *font, ImageRetirer *retire, void *opaque);

/**
 * The glyph of 'codepoint', rendered and packed the first time ('frame' then
 * notes the rectangle to upload; a new page is added when the last one has
 * no room). nullptr when the font's table is full.
 */
const Glyph     *glyphOf(Font *font, uint32_t codepoint, Frame *frame);

/**
 * The SDF glyph of 'codepoint' (its sizes in SDF pixels; its page an SDF
 * page of one channel: a pixel is its distance, 0.5 on the outline), rendered
 * the first time (the SDF face opened the first time). nullptr when it
 * cannot be (the table full, the face not opened).
 */
const Glyph     *sdfGlyphOf(Font *font, uint32_t codepoint, Frame *frame);

/**
 * The advance of 'codepoint' in pixels, its glyph index into *index: from
 * its glyph when rendered already, else only loaded (no bitmap, nothing in
 * the pages; the same hinting: the same advance).
 */
float            glyphAdvance(Font *font, uint32_t codepoint, uint32_t *index);

/**
 * The kerning of a pair of glyph indices, in pixels.
 */
float            kerningOf(Font *font, uint32_t left, uint32_t right);

/**
 * The width of UTF-8 'text' in pixels: the advances and the kerning, as
 * drawText() moves the pen. The glyphs not rendered yet are only measured
 * (FreeType loads them without a bitmap): nothing goes to the atlas.
 */
float            textWidth(Font *font, const char *text);

/**
 * The next character of UTF-8 'text', moving *text past it (a broken
 * sequence gives U+FFFD and moves one byte).
 */
uint32_t         nextCodepoint(const char **text);
