/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "gpos_kerning.h"

#include <string.h>

#include "memory.h"

// Lookup types of GPOS used here.
static const uint16_t LOOKUP_PAIR = 2;
static const uint16_t LOOKUP_EXTENSION = 9;

// The bits of a ValueFormat: which 16-bit fields a ValueRecord holds, in
// this order. Kerning is the X advance.
static const uint16_t VALUE_X_PLACEMENT = 0x0001;
static const uint16_t VALUE_Y_PLACEMENT = 0x0002;
static const uint16_t VALUE_X_ADVANCE = 0x0004;

// A reader of the table: big-endian numbers at offsets from its start. A read
// past the end gives 0 and clears 'ok' for good; the caller checks 'ok' once
// after a group of reads.
struct Reader {
    const uint8_t     *data;           // the table; borrowed
    size_t             size;           // its bytes
    bool               ok;             // no read went past the end
};

// ### Reading ##################################################################

/**
 * The unsigned 16-bit number at 'offset' (0, and ok cleared, past the end).
 */
static uint16_t u16(Reader *reader, size_t offset) {
    bool fits = offset + 2 <= reader->size;
    if (!fits) {
        reader->ok = false;
        return 0;
    }

    const uint8_t *p = reader->data + offset;
    return (uint16_t)((p[0] << 8) | p[1]);
}

/**
 * The signed 16-bit number at 'offset'.
 */
static int16_t s16(Reader *reader, size_t offset) {
    return (int16_t)u16(reader, offset);
}

/**
 * The unsigned 32-bit number at 'offset'.
 */
static uint32_t u32(Reader *reader, size_t offset) {
    uint32_t high = u16(reader, offset);
    uint32_t low = u16(reader, offset + 2);
    return (high << 16) | low;
}

/**
 * Bytes of a ValueRecord of 'valueFormat': 2 per field present (the eight low
 * bits; the others are reserved).
 */
static size_t valueRecordSize(uint16_t valueFormat) {
    size_t size = 0;

    for (int bit = 0; bit < 8; bit++) {
        bool hasField = (valueFormat & (1u << bit)) != 0;
        if (hasField) {
            size += 2;
        }
    }

    return size;
}

/**
 * The X advance of the ValueRecord at 'offset' of 'valueFormat' (0 when the
 * record has none): after the X and Y placements when present.
 */
static int xAdvanceOf(Reader *reader, size_t offset, uint16_t valueFormat) {
    bool hasXAdvance = (valueFormat & VALUE_X_ADVANCE) != 0;
    if (!hasXAdvance) {
        return 0;
    }

    size_t position = offset;
    if (valueFormat & VALUE_X_PLACEMENT) {
        position += 2;
    }

    if (valueFormat & VALUE_Y_PLACEMENT) {
        position += 2;
    }

    return s16(reader, position);
}

// ### Coverage and classes #####################################################

/**
 * The coverage index of 'glyph' in the Coverage table at 'offset', or -1 when
 * the table does not cover it. Format 1: a sorted array of glyphs; format 2:
 * sorted ranges (start, end, coverage index of start).
 */
static int coverageIndex(Reader *reader, size_t offset, uint16_t glyph) {
    uint16_t format = u16(reader, offset);
    uint16_t count = u16(reader, offset + 2);

    // binary search over 'count' records of 2 (format 1) or 6 (format 2) bytes
    int low = 0;
    int high = (int)count - 1;

    while (low <= high && reader->ok) {
        int middle = (low + high) / 2;

        if (format == 1) {
            uint16_t middleGlyph = u16(reader, offset + 4 + (size_t)middle * 2);
            if (glyph < middleGlyph) {
                high = middle - 1;
            } else if (glyph > middleGlyph) {
                low = middle + 1;
            } else {
                return middle;
            }
        } else if (format == 2) {
            size_t record = offset + 4 + (size_t)middle * 6;
            uint16_t start = u16(reader, record);
            uint16_t end = u16(reader, record + 2);
            if (glyph < start) {
                high = middle - 1;
            } else if (glyph > end) {
                low = middle + 1;
            } else {
                return u16(reader, record + 4) + (glyph - start);
            }
        } else {
            return -1;
        }
    }

    return -1;
}

/**
 * The class of 'glyph' in the ClassDef table at 'offset' (0: every glyph it
 * does not list). Format 1: classes of a run of glyphs from a start glyph;
 * format 2: sorted ranges (start, end, class).
 */
static int glyphClass(Reader *reader, size_t offset, uint16_t glyph) {
    uint16_t format = u16(reader, offset);

    // format 1: startGlyphID, glyphCount, classValues[]
    if (format == 1) {
        uint16_t start = u16(reader, offset + 2);
        uint16_t count = u16(reader, offset + 4);
        bool isInRun = glyph >= start && glyph < start + count;
        return isInRun ? u16(reader, offset + 6 + (size_t)(glyph - start) * 2) : 0;
    }

    // format 2: classRangeCount, then (start, end, class) records, binary search
    if (format == 2) {
        int low = 0;
        int high = (int)u16(reader, offset + 2) - 1;

        while (low <= high && reader->ok) {
            int middle = (low + high) / 2;
            size_t record = offset + 4 + (size_t)middle * 6;
            uint16_t start = u16(reader, record);
            uint16_t end = u16(reader, record + 2);
            if (glyph < start) {
                high = middle - 1;
            } else if (glyph > end) {
                low = middle + 1;
            } else {
                return u16(reader, record + 4);
            }
        }
    }

    return 0;
}

// ### Pair adjustment ##########################################################

/**
 * PairPos format 1 at 'offset': for the covered first glyph, its PairSet of
 * (second glyph, value1, value2) records sorted by second glyph. True when the
 * pair is there (*advance: value1's X advance).
 */
static bool pairFormat1(Reader *reader, size_t offset, int coverage, uint16_t right, int *advance) {
    uint16_t valueFormat1 = u16(reader, offset + 4);
    uint16_t valueFormat2 = u16(reader, offset + 6);
    uint16_t pairSetCount = u16(reader, offset + 8);
    if (!reader->ok || coverage >= pairSetCount) {
        return false;
    }

    // the PairSet of the first glyph
    size_t pairSet = offset + u16(reader, offset + 10 + (size_t)coverage * 2);
    uint16_t pairCount = u16(reader, pairSet);
    size_t recordSize = 2 + valueRecordSize(valueFormat1) + valueRecordSize(valueFormat2);

    // binary search of the second glyph
    int low = 0;
    int high = (int)pairCount - 1;

    while (low <= high && reader->ok) {
        int middle = (low + high) / 2;
        size_t record = pairSet + 2 + (size_t)middle * recordSize;
        uint16_t secondGlyph = u16(reader, record);
        if (right < secondGlyph) {
            high = middle - 1;
        } else if (right > secondGlyph) {
            low = middle + 1;
        } else {
            *advance = xAdvanceOf(reader, record + 2, valueFormat1);
            return reader->ok;
        }
    }

    return false;
}

/**
 * PairPos format 2 at 'offset': a matrix of value records by the class of
 * the first glyph (ClassDef1) and of the second (ClassDef2). True when the
 * first glyph is covered (the subtable applies, even with a 0 adjustment).
 */
static bool pairFormat2(Reader *reader, size_t offset, uint16_t left, uint16_t right, int *advance) {
    uint16_t valueFormat1 = u16(reader, offset + 4);
    uint16_t valueFormat2 = u16(reader, offset + 6);
    size_t classDef1 = offset + u16(reader, offset + 8);
    size_t classDef2 = offset + u16(reader, offset + 10);
    uint16_t class1Count = u16(reader, offset + 12);
    uint16_t class2Count = u16(reader, offset + 14);

    // the classes of the two glyphs, inside the matrix
    int class1 = glyphClass(reader, classDef1, left);
    int class2 = glyphClass(reader, classDef2, right);
    bool isInMatrix = class1 < class1Count && class2 < class2Count;
    if (!reader->ok || !isInMatrix) {
        return false;
    }

    // the record of (class1, class2): value1 first
    size_t recordSize = valueRecordSize(valueFormat1) + valueRecordSize(valueFormat2);
    size_t record = offset + 16 + ((size_t)class1 * class2Count + (size_t)class2) * recordSize;
    *advance = xAdvanceOf(reader, record, valueFormat1);
    return reader->ok;
}

/**
 * A PairPos subtable at 'offset': true when it applies to (left, right), its
 * X advance of the first glyph into *advance.
 */
static bool pairSubtable(Reader *reader, size_t offset, uint16_t left, uint16_t right, int *advance) {
    uint16_t format = u16(reader, offset);
    size_t coverage = offset + u16(reader, offset + 2);

    // the first glyph must be covered
    int index = coverageIndex(reader, coverage, left);
    if (!reader->ok || index < 0) {
        return false;
    }

    if (format == 1) {
        return pairFormat1(reader, offset, index, right, advance);
    }

    if (format == 2) {
        return pairFormat2(reader, offset, left, right, advance);
    }

    return false;
}

/**
 * The adjustment of the lookup at 'offset' for (left, right): its first
 * subtable that applies (an Extension subtable is followed to the subtable it
 * wraps). 0 when none applies.
 */
static int lookupAdjustment(Reader *reader, size_t offset, uint16_t left, uint16_t right) {
    uint16_t lookupType = u16(reader, offset);
    uint16_t subtableCount = u16(reader, offset + 4);

    for (int i = 0; i < subtableCount && reader->ok; i++) {
        size_t subtable = offset + u16(reader, offset + 6 + (size_t)i * 2);
        uint16_t type = lookupType;

        // Extension: format 1, the real type, a 32-bit offset from it
        if (type == LOOKUP_EXTENSION) {
            type = u16(reader, subtable + 2);
            subtable += u32(reader, subtable + 4);
        }

        if (type != LOOKUP_PAIR) {
            continue;
        }

        int advance = 0;
        if (pairSubtable(reader, subtable, left, right, &advance)) {
            return advance;
        }
    }

    return 0;
}

// ### Opening ##################################################################

/**
 * True when 'index' is among the 'count' first entries of 'list'.
 */
static bool contains(const uint16_t *list, int count, uint16_t index) {
    for (int i = 0; i < count; i++) {
        if (list[i] == index) {
            return true;
        }
    }

    return false;
}

/**
 * Sorts the lookup indices in increasing order (the order lookups apply in).
 */
static void sortLookups(uint16_t *lookups, int count) {
    // insertion sort: a few lookups only
    for (int i = 1; i < count; i++) {
        uint16_t value = lookups[i];
        int j = i - 1;

        while (j >= 0 && lookups[j] > value) {
            lookups[j + 1] = lookups[j];
            j--;
        }

        lookups[j + 1] = value;
    }
}

/**
 * Finds the 'kern' lookups of the table.
 */
bool openGposKerning(uint8_t *table, size_t size, GposKerning *kerning) {
    memset(kerning, 0, sizeof(*kerning));
    Reader reader = { table, size, true };

    // header: version 1.x, then the offsets of the feature and lookup lists
    uint16_t major = u16(&reader, 0);
    size_t featureList = u16(&reader, 6);
    size_t lookupList = u16(&reader, 8);
    uint16_t featureCount = u16(&reader, featureList);
    uint16_t lookupCount = u16(&reader, lookupList);
    if (!reader.ok || major != 1) {
        memory::release(table);
        return false;
    }

    // every feature tagged 'kern': its lookup indices, without repeats
    uint16_t *lookups = (uint16_t *)memory::allocate((size_t)lookupCount * sizeof(uint16_t) + 2);
    int found = 0;

    for (int f = 0; f < featureCount && reader.ok; f++) {
        size_t record = featureList + 2 + (size_t)f * 6;
        bool isKern = record + 4 <= size && memcmp(table + record, "kern", 4) == 0;
        if (!isKern) {
            continue;
        }

        size_t feature = featureList + u16(&reader, record + 4);
        uint16_t indexCount = u16(&reader, feature + 2);

        for (int i = 0; i < indexCount && reader.ok; i++) {
            uint16_t index = u16(&reader, feature + 4 + (size_t)i * 2);
            bool isNew = index < lookupCount && !contains(lookups, found, index);
            if (isNew) {
                lookups[found] = index;
                found++;
            }
        }
    }

    // none (or a broken table): no GPOS kerning
    if (!reader.ok || found == 0) {
        memory::release(lookups);
        memory::release(table);
        return false;
    }

    sortLookups(lookups, found);
    kerning->table = table;
    kerning->size = size;
    kerning->lookups = lookups;
    kerning->lookupCount = found;
    return true;
}

/**
 * Frees the table and the lookups.
 */
void releaseGposKerning(GposKerning *kerning) {
    memory::release(kerning->table);
    memory::release(kerning->lookups);
    memset(kerning, 0, sizeof(*kerning));
}

/**
 * The kerning of a pair: the adjustments of every 'kern' lookup, added.
 */
int gposKerning(const GposKerning *kerning, uint16_t left, uint16_t right) {
    if (kerning->table == nullptr) {
        return 0;
    }

    Reader reader = { kerning->table, kerning->size, true };
    size_t lookupList = u16(&reader, 8);
    int total = 0;

    for (int i = 0; i < kerning->lookupCount && reader.ok; i++) {
        // the lookup's table, from the lookup list (its flag is not needed
        // to read pairs of consecutive glyphs)
        size_t lookup = lookupList + u16(&reader, lookupList + 2 + (size_t)kerning->lookups[i] * 2);
        total += lookupAdjustment(&reader, lookup, left, right);
    }

    return reader.ok ? total : 0;
}
