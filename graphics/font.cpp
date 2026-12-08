/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "font.h"

#include <stdio.h>
#include <string.h>

#include <ft2build.h>
#include <freetype/freetype.h>
#include <freetype/ftmodapi.h>
#include <freetype/tttables.h>
#include <freetype/tttags.h>

#include "memory.h"

// Slots of a font's glyph table (a power of two); the table is full at
// GLYPH_SLOTS - 1 glyphs.
static const int GLYPH_SLOTS = 2048;

// Slots of a font's table of kerning pairs (a power of two); when it is
// three quarters full, further pairs are looked up each time, not kept.
static const int KERN_SLOTS = 4096;

// Empty pixels around each glyph in its page, so that filtering never reads
// a neighbour.
static const int PADDING = 1;

// Sides of the pages of a font: the smallest, enough for about four glyphs of
// its size on a row (doubled from it), and the largest.
static const int PAGE_SIDE_MIN = 512;
static const int GLYPHS_PER_ROW = 4;
static const int PAGE_SIDE_MAX = 4096;

// The side of the SDF pages: 64 glyphs of SDF_SIZE with their spread (about
// 64 x 64 pixels each) on a page of one channel, 256 KB (and 256 KB on the
// GPU); a Latin text uses about two pages.
static const int SDF_PAGE_SIDE = 512;

// FreeType's load flags: an anti-aliased bitmap at once, the outlines fitted
// to the pixels in both directions (the font's own hints, else the
// auto-hinter): the sharpest at small sizes (trial 4b).
static const int LOAD_FLAGS = FT_LOAD_RENDER | FT_LOAD_TARGET_NORMAL;

// ### Pages ####################################################################

/**
 * An empty page of side x side pixels: RGBA, or of one channel.
 */
static GlyphPage *newGlyphPage(int side, bool oneChannel) {
    GlyphPage *page = (GlyphPage *)memory::allocate(sizeof(GlyphPage));
    memset(page, 0, sizeof(*page));
    page->image = oneChannel ? newChannelImage(side, side) : newImage(side, side);
    return page;
}

/**
 * Finds room for a width x height rectangle on the shelves of the page: its
 * top left into (x, y). False when the page is full.
 */
static bool placeInPage(GlyphPage *page, int width, int height, int *x, int *y) {
    // the next shelf when this one has no room left
    bool shelfFull = page->shelfX + width > page->image->width;
    if (shelfFull) {
        page->shelfX = 0;
        page->shelfY += page->shelfHeight;
        page->shelfHeight = 0;
    }

    bool pageFull = page->shelfY + height > page->image->height;
    if (pageFull) {
        return false;
    }

    *x = page->shelfX;
    *y = page->shelfY;
    page->shelfX += width;
    if (height > page->shelfHeight) {
        page->shelfHeight = height;
    }

    return true;
}

/**
 * Room for a width x height rectangle in 'atlas': on its last page, else on
 * a new page added. The page into *page, its top left into (x, y). False
 * when the rectangle is larger than a page.
 */
static bool placeInAtlas(GlyphAtlas *atlas, int width, int height, GlyphPage **page, int *x, int *y) {
    // larger than a page: nowhere
    bool tooLarge = width > atlas->pageSide || height > atlas->pageSide;
    if (tooLarge) {
        return false;
    }

    // the last page, if it has room
    if (atlas->pageCount > 0) {
        GlyphPage *last = atlas->pages[atlas->pageCount - 1];
        if (placeInPage(last, width, height, x, y)) {
            *page = last;
            return true;
        }
    }

    // else a new page, where it fits
    size_t room = sizeof(GlyphPage *) * (size_t)(atlas->pageCount + 1);
    atlas->pages = (GlyphPage **)memory::reallocate(atlas->pages, room);
    GlyphPage *added = newGlyphPage(atlas->pageSide, atlas->oneChannel);
    atlas->pages[atlas->pageCount] = added;
    atlas->pageCount++;
    *page = added;
    return placeInPage(added, width, height, x, y);
}

/**
 * Hands the images of the pages of 'atlas' to the retirer, frees the pages.
 */
static void retireAtlas(GlyphAtlas *atlas, ImageRetirer *retire, void *opaque) {
    for (int i = 0; i < atlas->pageCount; i++) {
        retire(opaque, atlas->pages[i]->image);
        memory::release(atlas->pages[i]);
    }

    memory::release(atlas->pages);
}

// ### Fonts ####################################################################

/**
 * Reads the GPOS table of the face into 'kerning' (false: no table, or no
 * 'kern' feature in it).
 */
static bool loadGposKerning(FT_Face face, GposKerning *kerning) {
    // the table's length, then its bytes, as FreeType reads them from the file
    FT_ULong length = 0;
    FT_Error error = FT_Load_Sfnt_Table(face, TTAG_GPOS, 0, nullptr, &length);
    if (error != 0 || length == 0) {
        return false;
    }

    uint8_t *table = (uint8_t *)memory::allocate(length);
    error = FT_Load_Sfnt_Table(face, TTAG_GPOS, 0, table, &length);
    if (error != 0) {
        memory::release(table);
        return false;
    }

    // openGposKerning() owns the table from now
    return openGposKerning(table, length, kerning);
}

/**
 * Opens a font at a pixel size.
 */
Font *openFont(FT_Library library, const uint8_t *data, size_t size, int pixelSize, char *error,
               size_t errorSize) {
    // a copy of the file, which FreeType reads in place as long as the font
    // lives: the caller's bytes may go (a JS buffer can be transferred or
    // shrunk while the Font object still lives)
    uint8_t *copy = (uint8_t *)memory::allocate(size);
    memcpy(copy, data, size);

    // the face over the copy, at that size
    FT_Face face = nullptr;
    FT_Error failure = FT_New_Memory_Face(library, copy, (FT_Long)size, 0, &face);
    if (failure != 0) {
        memory::release(copy);
        snprintf(error, errorSize, "not a font FreeType reads (FreeType error %d)", failure);
        return nullptr;
    }

    FT_Set_Pixel_Sizes(face, 0, (FT_UInt)pixelSize);

    Font *font = (Font *)memory::allocate(sizeof(Font));
    memset(font, 0, sizeof(*font));
    font->face = face;
    font->library = library;
    font->data = copy;
    font->dataSize = size;
    font->pixelSize = pixelSize;

    // its pages: none yet, of a side that holds a few of its glyphs on a row;
    // its SDF pages (none yet either)
    font->atlas.pageSide = PAGE_SIDE_MIN;

    while (font->atlas.pageSide < pixelSize * GLYPHS_PER_ROW && font->atlas.pageSide < PAGE_SIDE_MAX) {
        font->atlas.pageSide *= 2;
    }

    font->sdfAtlas.pageSide = SDF_PAGE_SIDE;
    font->sdfAtlas.oneChannel = true;

    // the line metrics, in 26.6 fixed point; font units -> pixels by x_scale (16.16)
    const FT_Size_Metrics *metrics = &face->size->metrics;
    font->ascent = (float)metrics->ascender / 64.0f;
    font->lineHeight = (float)metrics->height / 64.0f;
    font->unitsToPixels = (float)metrics->x_scale / 65536.0f / 64.0f;

    // kerning: GPOS first, the old 'kern' table as a fallback
    loadGposKerning(face, &font->gpos);
    font->hasKernTable = FT_HAS_KERNING(face);

    // the empty tables of pairs and glyphs
    font->pairs = (KernPair *)memory::allocate(KERN_SLOTS * sizeof(KernPair));
    memset(font->pairs, 0, KERN_SLOTS * sizeof(KernPair));
    font->glyphs = (Glyph *)memory::allocate(GLYPH_SLOTS * sizeof(Glyph));
    memset(font->glyphs, 0, GLYPH_SLOTS * sizeof(Glyph));
    return font;
}

/**
 * Closes the font.
 */
void closeFont(Font *font, ImageRetirer *retire, void *opaque) {
    // its pages, bitmaps and SDF: their images retired, the pages freed
    retireAtlas(&font->atlas, retire, opaque);
    retireAtlas(&font->sdfAtlas, retire, opaque);

    // then the rest; the copy of the file once both faces are done with it
    if (font->sdfFace != nullptr) {
        FT_Done_Face(font->sdfFace);
    }

    memory::release(font->sdfGlyphs);
    FT_Done_Face(font->face);
    memory::release(font->data);
    releaseGposKerning(&font->gpos);
    memory::release(font->pairs);
    memory::release(font->glyphs);
    memory::release(font);
}

// ### Glyphs ###################################################################

/**
 * Renders 'codepoint' with FreeType into 'glyph', its bitmap packed into a
 * page of the font ('frame' notes the rectangle). A glyph larger than a page
 * keeps a size of 0.
 */
static void renderGlyph(Font *font, uint32_t codepoint, Frame *frame, Glyph *glyph) {
    glyph->codepoint = codepoint;
    glyph->index = FT_Get_Char_Index(font->face, codepoint);

    // the anti-aliased bitmap (a missing character gives the font's .notdef)
    FT_Error error = FT_Load_Glyph(font->face, glyph->index, LOAD_FLAGS);
    if (error != 0) {
        return;
    }

    const FT_GlyphSlot slot = font->face->glyph;
    const FT_Bitmap *bitmap = &slot->bitmap;
    glyph->advance = (float)slot->advance.x / 64.0f;
    glyph->left = slot->bitmap_left;
    glyph->top = slot->bitmap_top;

    bool hasPixels = bitmap->width > 0 && bitmap->rows > 0;
    if (!hasPixels) {
        return;
    }

    // its place in a page of the font, padded
    int width = (int)bitmap->width;
    int height = (int)bitmap->rows;
    int x = 0;
    int y = 0;
    GlyphPage *page = nullptr;
    if (!placeInAtlas(&font->atlas, width + 2 * PADDING, height + 2 * PADDING, &page, &x, &y)) {
        printf("qjsfx: a glyph of %d x %d pixels is larger than a page of its font\n", width, height);
        return;
    }

    x += PADDING;
    y += PADDING;

    // the coverage as white premultiplied by itself, into the page
    Image *image = page->image;

    for (int row = 0; row < height; row++) {
        const uint8_t *source = bitmap->buffer + row * bitmap->pitch;
        uint32_t *target = image->pixels + (size_t)(y + row) * (size_t)image->width + (size_t)x;

        for (int column = 0; column < width; column++) {
            uint32_t coverage = source[column];
            target[column] = (coverage << 24) | (coverage << 16) | (coverage << 8) | coverage;
        }
    }

    // the render thread copies that rectangle before drawing the frame
    addUpload(frame, image, x, y, width, height);

    glyph->width = width;
    glyph->height = height;
    glyph->page = image;
    glyph->u0 = (float)x / (float)image->width;
    glyph->v0 = (float)y / (float)image->height;
    glyph->u1 = (float)(x + width) / (float)image->width;
    glyph->v1 = (float)(y + height) / (float)image->height;
}

/**
 * The glyph of a character, rendered the first time.
 */
const Glyph *glyphOf(Font *font, uint32_t codepoint, Frame *frame) {
    // open addressing: from the hash of the codepoint to its slot or a free one
    uint32_t slot = (codepoint * 2654435761u) & (uint32_t)(GLYPH_SLOTS - 1);

    for (int probe = 0; probe < GLYPH_SLOTS; probe++) {
        Glyph *glyph = &font->glyphs[slot];
        if (glyph->codepoint == codepoint) {
            return glyph;
        }

        bool isFree = glyph->codepoint == 0;
        if (isFree) {
            renderGlyph(font, codepoint, frame, glyph);
            return glyph;
        }

        slot = (slot + 1) & (uint32_t)(GLYPH_SLOTS - 1);
    }

    return nullptr;
}

// ### SDF glyphs ###############################################################

/**
 * Opens the SDF face of the font (the same file, unhinted outlines at
 * SDF_SIZE) and its empty glyph table. False when FreeType refuses.
 */
static bool openSdfFace(Font *font) {
    FT_Face face = nullptr;
    FT_Error failure = FT_New_Memory_Face(font->library, font->data, (FT_Long)font->dataSize, 0, &face);
    if (failure != 0) {
        return false;
    }

    FT_Set_Pixel_Sizes(face, 0, (FT_UInt)SDF_SIZE);
    font->sdfFace = face;
    font->sdfGlyphs = (Glyph *)memory::allocate(GLYPH_SLOTS * sizeof(Glyph));
    memset(font->sdfGlyphs, 0, GLYPH_SLOTS * sizeof(Glyph));
    return true;
}

/**
 * Renders the SDF of 'codepoint' into 'glyph' (its sizes in SDF pixels), its
 * distances packed into an SDF page (one channel). A glyph without an outline, or larger than a page, keeps a size of
 * 0.
 */
static void renderSdfGlyph(Font *font, uint32_t codepoint, Frame *frame, Glyph *glyph) {
    glyph->codepoint = codepoint;
    glyph->index = FT_Get_Char_Index(font->sdfFace, codepoint);

    // the outline unhinted (its shape at any scale), then its distances
    FT_Error error = FT_Load_Glyph(font->sdfFace, glyph->index, FT_LOAD_NO_HINTING);
    if (error == 0) {
        error = FT_Render_Glyph(font->sdfFace->glyph, FT_RENDER_MODE_SDF);
    }

    if (error != 0) {
        return;
    }

    const FT_GlyphSlot slot = font->sdfFace->glyph;
    const FT_Bitmap *bitmap = &slot->bitmap;
    glyph->left = slot->bitmap_left;
    glyph->top = slot->bitmap_top;

    bool hasPixels = bitmap->width > 0 && bitmap->rows > 0;
    if (!hasPixels) {
        return;
    }

    // its place in an SDF page, padded (the padding: far outside, 0)
    int width = (int)bitmap->width;
    int height = (int)bitmap->rows;
    int x = 0;
    int y = 0;
    GlyphPage *page = nullptr;
    if (!placeInAtlas(&font->sdfAtlas, width + 2 * PADDING, height + 2 * PADDING, &page, &x, &y)) {
        printf("qjsfx: an SDF glyph of %d x %d pixels is larger than a page\n", width, height);
        return;
    }

    x += PADDING;
    y += PADDING;

    // the distances (128: the outline, more: inside), row by row into the
    // page's one channel
    Image *image = page->image;

    for (int row = 0; row < height; row++) {
        const uint8_t *source = bitmap->buffer + row * bitmap->pitch;
        uint8_t *target = image->channel + (size_t)(y + row) * (size_t)image->width + (size_t)x;
        memcpy(target, source, (size_t)width);
    }

    addUpload(frame, image, x, y, width, height);

    glyph->width = width;
    glyph->height = height;
    glyph->page = image;
    glyph->u0 = (float)x / (float)image->width;
    glyph->v0 = (float)y / (float)image->height;
    glyph->u1 = (float)(x + width) / (float)image->width;
    glyph->v1 = (float)(y + height) / (float)image->height;
}

/**
 * The SDF glyph of a character, rendered the first time.
 */
const Glyph *sdfGlyphOf(Font *font, uint32_t codepoint, Frame *frame) {
    // the SDF face, the first time
    bool opened = font->sdfFace != nullptr || openSdfFace(font);
    if (!opened) {
        return nullptr;
    }

    // open addressing: from the hash of the codepoint to its slot or a free one
    uint32_t slot = (codepoint * 2654435761u) & (uint32_t)(GLYPH_SLOTS - 1);

    for (int probe = 0; probe < GLYPH_SLOTS; probe++) {
        Glyph *glyph = &font->sdfGlyphs[slot];
        if (glyph->codepoint == codepoint) {
            return glyph;
        }

        bool isFree = glyph->codepoint == 0;
        if (isFree) {
            renderSdfGlyph(font, codepoint, frame, glyph);
            return glyph;
        }

        slot = (slot + 1) & (uint32_t)(GLYPH_SLOTS - 1);
    }

    return nullptr;
}

// ### Kerning ##################################################################

/**
 * The kerning of the pair (left, right) in pixels, from GPOS, else from the
 * 'kern' table; 0 without either.
 */
static float lookUpKerning(const Font *font, uint32_t left, uint32_t right) {
    bool hasGpos = font->gpos.table != nullptr;
    if (hasGpos) {
        int units = gposKerning(&font->gpos, (uint16_t)left, (uint16_t)right);
        return (float)units * font->unitsToPixels;
    }

    if (font->hasKernTable) {
        FT_Vector delta;
        FT_Get_Kerning(font->face, left, right, FT_KERNING_DEFAULT, &delta);
        return (float)delta.x / 64.0f;
    }

    return 0.0f;
}

/**
 * The kerning of a pair, looked up once and then kept.
 */
float kerningOf(Font *font, uint32_t left, uint32_t right) {
    // open addressing: from the hash of the pair to its slot or a free one
    uint32_t key = (left << 16) | (right & 0xFFFF);
    uint32_t slot = (key * 2654435761u) & (uint32_t)(KERN_SLOTS - 1);

    for (int probe = 0; probe < KERN_SLOTS; probe++) {
        KernPair *pair = &font->pairs[slot];
        if (pair->used && pair->key == key) {
            return pair->kerning;
        }

        if (!pair->used) {
            break;
        }

        slot = (slot + 1) & (uint32_t)(KERN_SLOTS - 1);
    }

    // not kept yet: looked up, kept while the table has room ('slot' is free)
    float kerning = lookUpKerning(font, left, right);
    bool hasRoom = font->pairCount < KERN_SLOTS * 3 / 4;
    if (hasRoom) {
        KernPair *pair = &font->pairs[slot];
        pair->key = key;
        pair->used = true;
        pair->kerning = kerning;
        font->pairCount++;
    }

    return kerning;
}

// ### Measure ##################################################################

/**
 * The advance of 'codepoint' in pixels and its glyph index: from the glyph
 * table when it is rendered already, else loaded by FreeType without a bitmap
 * (same hinting: the same advance as once rendered).
 */
float glyphAdvance(Font *font, uint32_t codepoint, uint32_t *index) {
    // rendered already: its slot in the table
    uint32_t slot = (codepoint * 2654435761u) & (uint32_t)(GLYPH_SLOTS - 1);

    for (int probe = 0; probe < GLYPH_SLOTS; probe++) {
        const Glyph *glyph = &font->glyphs[slot];
        if (glyph->codepoint == codepoint) {
            *index = glyph->index;
            return glyph->advance;
        }

        if (glyph->codepoint == 0) {
            break;
        }

        slot = (slot + 1) & (uint32_t)(GLYPH_SLOTS - 1);
    }

    // else only loaded, hinted as when rendered, without its bitmap
    *index = FT_Get_Char_Index(font->face, codepoint);
    FT_Error error = FT_Load_Glyph(font->face, *index, LOAD_FLAGS & ~FT_LOAD_RENDER);
    return error == 0 ? (float)font->face->glyph->advance.x / 64.0f : 0.0f;
}

/**
 * The width of a text.
 */
float textWidth(Font *font, const char *text) {
    float width = 0.0f;
    uint32_t previousIndex = 0;
    const char *p = text;

    while (*p != '\0') {
        uint32_t index = 0;
        float advance = glyphAdvance(font, nextCodepoint(&p), &index);
        if (previousIndex != 0) {
            width += kerningOf(font, previousIndex, index);
        }

        width += advance;
        previousIndex = index;
    }

    return width;
}

// ### UTF-8 ####################################################################

/**
 * The next character of a UTF-8 text.
 */
uint32_t nextCodepoint(const char **text) {
    const uint8_t *p = (const uint8_t *)*text;
    uint32_t first = p[0];

    // how many bytes follow the first one, and its own bits
    int more = 0;
    uint32_t codepoint = first;
    if (first >= 0xF0) {
        more = 3;
        codepoint = first & 0x07;
    } else if (first >= 0xE0) {
        more = 2;
        codepoint = first & 0x0F;
    } else if (first >= 0xC0) {
        more = 1;
        codepoint = first & 0x1F;
    }

    // the continuation bytes, 10xxxxxx each
    for (int i = 1; i <= more; i++) {
        bool isContinuation = (p[i] & 0xC0) == 0x80;
        if (!isContinuation) {
            *text += 1;
            return 0xFFFD;
        }

        codepoint = (codepoint << 6) | (p[i] & 0x3F);
    }

    *text += 1 + more;
    return codepoint;
}
