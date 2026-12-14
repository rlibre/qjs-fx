/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The colors of the Labo (user, 2026-12-11: a slate palette, #141E2B to
// #E8E9E2, for the Labo only; a vivid green, a darker red, white text on
// the red), and its theme of stdlib/ui painted with them (makeTheme).
import { makeTheme } from "stdlib/ui";

/**
 * A color [r, g, b, a] from its CSS text "#rrggbb".
 */
function rgb(text, alpha = 1) {
    const channel = at => parseInt(text.slice(at, at + 2), 16) / 255;
    return [channel(1), channel(3), channel(5), alpha];
}

// The colors, by their use.
export const COLORS = {
    screen: rgb("#141E2B"),       // the window
    screenDeep: rgb("#0E1620"),   // the screens of the plots
    panel: rgb("#26394D"),        // the panels
    raised: rgb("#33495F"),       // what stands out of a panel
    line: rgb("#26394D"),         // the grids of the plots
    lineBright: rgb("#405B72"),   // the middle lines of the scope, the borders
    accent: rgb("#B2C1C5"),       // what shows a value
    text: rgb("#E8E9E2"),
    dimText: rgb("#B2C1C5"),
    dark: rgb("#141E2B"),         // text over a light color
    white: rgb("#FFFFFF"),        // text over the red
    channel1: rgb("#F2C94C"),     // yellow
    channel2: rgb("#2EEA6E"),     // green
    filtered: rgb("#D7263D"),     // red
};

// The theme of the page.
export const LABO_THEME = makeTheme({
    screen: COLORS.screen,
    text: COLORS.text,
    dimText: COLORS.dimText,
    onAccent: COLORS.text,
    field: rgb("#1C2B3B"),
    raised: COLORS.raised,
    raisedHover: COLORS.lineBright,
    track: COLORS.raised,
    trackHover: COLORS.lineBright,
    thumb: COLORS.text,
    thumbHover: COLORS.white,
    thumbBorder: null,
    mark: COLORS.text,
    accent: COLORS.accent,
    accentHover: COLORS.text,
    accentActive: rgb("#71899B"),
    solid: COLORS.lineBright,
    solidHover: rgb("#4E6A83"),
    solidActive: COLORS.raised,
    focus: COLORS.accent,
    disabled: COLORS.panel,
    success: COLORS.channel2,
    warning: COLORS.channel1,
    danger: COLORS.filtered,
    dialog: COLORS.panel,
    tooltip: rgb("#E8E9E2", 0.97),
    tooltipText: COLORS.screen,
    indicator: rgb("#71899B", 0.6),
});

// The style of a panel of the page.
export const PANEL_STYLE = {
    background: COLORS.panel,
    borderColor: COLORS.lineBright,
    borderWidth: 1,
    radius: 10,
    paddingX: 12,
    paddingY: 10,
};
