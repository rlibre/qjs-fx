/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Kerning read from the GPOS table of an OpenType / TrueType font: the pair
// adjustments (lookup type 2, PairPos formats 1 and 2, also when wrapped in a
// type 9 Extension) of the lookups of every 'kern' feature. Only the X
// advance of the first glyph is used: that is the kerning of horizontal
// text. Everything else of GPOS (marks, cursive attachment, contexts, device
// tables) is ignored, as is GSUB. Every read is checked against the table's
// length: a broken font gives no kerning, never a read outside the table.
//
// Reference: the OpenType specification, "GPOS - The Glyph Positioning
// Table" and "OpenType Layout Common Table Formats" (Coverage, ClassDef,
// FeatureList, LookupList).
#pragma once

#include <stddef.h>
#include <stdint.h>

// The kerning of a font: its GPOS table and the lookups to apply.
struct GposKerning {
    uint8_t           *table;          // copy of the GPOS table, memory::allocate'd; owned
    size_t             size;           // bytes of the table
    uint16_t          *lookups;        // memory::allocate'd: indices of the 'kern' lookups, in lookup list order
    int                lookupCount;    // how many
};

/**
 * Takes the GPOS table 'table' (memory::allocate'd, 'size' bytes; owned from now, freed
 * here on failure) and finds its 'kern' lookups. False when it has none: no
 * GPOS kerning (*kerning is then empty).
 */
bool             openGposKerning(uint8_t *table, size_t size, GposKerning *kerning);

/**
 * Frees the table and the lookups.
 */
void             releaseGposKerning(GposKerning *kerning);

/**
 * The kerning between glyph 'left' and glyph 'right' (glyph indices), in font
 * units: added to the advance of 'left'. 0 when no lookup has the pair.
 */
int              gposKerning(const GposKerning *kerning, uint16_t left, uint16_t right);
