/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The styles of stdlib/ui: plain JS objects.
//
// A style is a set of properties (below). A theme gives one per kind of
// component, by STATE: "base" always applies, then the states the component
// is in, in this order, each one over the previous: "hover", "active",
// "checked", "selected", "focus", "disabled" (the names of CSS and the web:
// "active" while pressed; "checked" for a box, a switch, a tab; "selected"
// for the line of a list). A
// component's own `style` option is laid over its theme's, the same way (its
// plain properties over "base", its state objects over the states).
//
// The lines of a list are not components, but the theme styles them as
// such, by state ("hover", "selected", "disabled"): the entry "ListRow", then
// "PopupListRow" for the list of a dropdown; they inherit from the list.
//
// The font, the text color and the mouse cursor are INHERITED, as in CSS
// (user, 2026-12-07): a component that does not set them (or sets them to
// "inherit") takes its parent's; no other property ever is. Their defaults are set at the ROOT,
// by the theme's entry "Ui" (its base) and the font given to Ui, not on
// every component; the components that paint their own background (a field,
// a list, a dialog...) set their own text color, as a browser's style sheet
// does for its inputs.
//
// Properties:
//   background    [r, g, b, a?] 0..1, a gradient { gradient: "horizontal" |
//                 "vertical", stops: [[offset, color], ...] } spread over it,
//                 or null: none
//   borderColor   [r, g, b, a?], a gradient, or null: none
//   borderWidth   pixels (the same in every state: the content is inside it)
//   outlineColor  [r, g, b, a?], or null: none; a ring drawn just OUTSIDE
//                 the component (the focus), which changes nothing of its
//                 size, border or content (as CSS's outline). It is drawn
//                 under the component's background or mark: it needs one.
//   outlineWidth  pixels
//   radius        of the corners, pixels
//   paddingX      inside, left and right, pixels
//   paddingY      inside, top and bottom, pixels
//   textColor     [r, g, b, a?], or "inherit" (inherited)
//   font          a Font of qjsfx/graphics, or "inherit" (inherited)
//   cursor        the mouse cursor over it, CSS's names: "default" (the
//                 arrow), "pointer" (the hand: what is clicked), "text" (the
//                 I-beam: a text field), "none" (hidden: a game's page), or
//                 "inherit" (inherited); over nothing that takes the mouse,
//                 the page's (or the layer on top's)
//   accent        the color of what shows a value: the fill of a slider, a
//                 checked box, a switch on, a gauge in its optimum zone
//   warning       a gauge's fill in a zone next to its optimum one
//   danger        a gauge's fill in its far zone
//   thickness     of a gauge's bar or arc, pixels
//   fill          a gauge's fill: "zone" (the color of the value's zone, the
//                 default) or "gradient" (a gradient of the zones' colors
//                 over its whole track)
//   track         the color of the rail of a slider or a switch
//   knob          the color of the knob of a slider or a switch
//   gap           between the children of a box, pixels
//   overflow      "visible" (the default: what it draws may go out of it) or
//                 "hidden": its content, text and children cut to its
//                 padding box (its bounds less its border), as CSS's; not
//                 inherited. A text field, a list, a view that scrolls, a
//                 canvas, a dropdown's value always cut theirs.
//   minWidth      the least width of a dialog, pixels (bounded by the
//                 window), so that a short message does not make a narrow box
//
// Two themes, darkTheme (the default) and lightTheme, painted by makeTheme
// from a palette (below); a program gives its own with the `theme` option of
// Ui, made from one of them: { ...defaultTheme, Button: { ... } }. The entry
// "Ui" also gives the background of the window, which the program clears
// with (ui.background): the interface does not paint it, a game draws under.

// The states, in the order they are laid over "base".
export const STATES = ["hover", "active", "checked", "selected", "focus", "disabled"];

// The properties a component takes from its parent when it does not set them
// (or sets them to INHERIT).
export const INHERITED = ["font", "textColor", "cursor"];

// The value of an inherited property that asks for the parent's explicitly
// (a Button following its parent's color).
export const INHERIT = "inherit";

// The colors of a theme: what makeTheme paints each part with.
//   screen         the background of the window (Ui's, read by ui.background)
//   text           the text; dimText: a disabled or secondary one
//   onAccent       the text over the accent (a button, a menu item hovered)
//   field          the inside of a field, a list, a checkbox
//   raised         a menu, a popup list, a tab hovered
//   raisedHover    the borders, a scroll indicator of a list
//   track          the rail of a slider or a switch; trackHover: hovered
//   knob           the knob of a slider or a switch; knobHover: a slider's,
//                  hovered
//   accent         a value, a button; accentHover, accentActive: its states
//   focus          the focus ring, a border hovered
//   disabled       what shows a value, disabled
//   success        a gauge's value in its optimum zone (green, as a <meter>)
//   warning        a gauge's value in a zone next to its optimum one
//   danger         a gauge's value in its far zone
//   dialog         the background of a dialog
//   tooltip        the background of a tooltip; tooltipText: its text
//   indicator      the scroll indicator of a ScrollView
const DARK = {
    screen: [0.09, 0.1, 0.13, 1],
    text: [0.92, 0.93, 0.96, 1],
    dimText: [0.55, 0.57, 0.62, 1],
    onAccent: [1, 1, 1, 1],
    field: [0.14, 0.15, 0.19, 1],
    raised: [0.22, 0.24, 0.3, 1],
    raisedHover: [0.27, 0.3, 0.37, 1],
    track: [0.22, 0.24, 0.3, 1],
    trackHover: [0.27, 0.3, 0.37, 1],
    knob: [0.95, 0.96, 1, 1],
    knobHover: [1, 1, 1, 1],
    accent: [0.26, 0.52, 0.96, 1],
    accentHover: [0.36, 0.6, 1, 1],
    accentActive: [0.2, 0.42, 0.82, 1],
    focus: [0.55, 0.75, 1, 1],
    disabled: [0.3, 0.31, 0.34, 1],
    success: [0.3, 0.78, 0.42, 1],
    warning: [0.98, 0.8, 0.2, 1],
    danger: [0.93, 0.32, 0.3, 1],
    dialog: [0.16, 0.17, 0.21, 1],
    tooltip: [0.05, 0.05, 0.07, 0.95],
    tooltipText: [0.92, 0.93, 0.96, 1],
    indicator: [0.5, 0.52, 0.58, 0.6],
};

const LIGHT = {
    screen: [0.94, 0.95, 0.97, 1],
    text: [0.11, 0.12, 0.15, 1],
    dimText: [0.47, 0.49, 0.54, 1],
    onAccent: [1, 1, 1, 1],
    field: [1, 1, 1, 1],
    raised: [0.86, 0.87, 0.9, 1],
    raisedHover: [0.78, 0.8, 0.85, 1],
    track: [0.74, 0.76, 0.81, 1],
    trackHover: [0.66, 0.68, 0.74, 1],
    knob: [0.9, 0.91, 0.94, 1],
    knobHover: [1, 1, 1, 1],
    accent: [0.18, 0.44, 0.88, 1],
    accentHover: [0.26, 0.52, 0.95, 1],
    accentActive: [0.13, 0.35, 0.74, 1],
    focus: [0.3, 0.55, 0.98, 1],
    disabled: [0.8, 0.81, 0.84, 1],
    success: [0.13, 0.6, 0.27, 1],
    warning: [0.85, 0.65, 0, 1],
    danger: [0.82, 0.2, 0.2, 1],
    dialog: [0.99, 0.99, 1, 1],
    tooltip: [0.15, 0.16, 0.19, 0.95],
    tooltipText: [0.95, 0.96, 0.98, 1],
    indicator: [0.35, 0.37, 0.42, 0.6],
};

/**
 * A theme painted with the colors of 'palette' (DARK, LIGHT): the same
 * shapes, sizes and states for every palette.
 */
function makeTheme(palette) {
    // the focus ring of the components that take the keyboard: an outline,
    // out of the border (a thicker border moved the content of a list)
    const focusRing = { outlineColor: palette.focus, outlineWidth: 2 };

    return {
        // the root: what every component inherits (the font is the one given
        // to Ui), and the background of the window
        Ui: {
            base: { textColor: palette.text, background: palette.screen, cursor: "default" },
        },
        Component: {
            base: {},
        },
        Page: {
            base: { paddingX: 16, paddingY: 16, gap: 10 },
        },
        Box: {
            base: { gap: 8 },
        },
        Label: {
            base: {},
            disabled: { textColor: palette.dimText },
        },
        Button: {
            base: { background: palette.accent, textColor: palette.onAccent,
                    radius: 6, paddingX: 16, paddingY: 8, cursor: "pointer" },
            hover: { background: palette.accentHover },
            active: { background: palette.accentActive },
            focus: focusRing,
            disabled: { background: palette.disabled, textColor: palette.dimText, cursor: "default" },
        },
        Checkbox: {
            base: { background: palette.field, borderColor: palette.raisedHover, accent: palette.accent,
                    borderWidth: 1, radius: 4, gap: 8, cursor: "pointer" },
            hover: { borderColor: palette.focus },
            focus: focusRing,
            disabled: { textColor: palette.dimText, accent: palette.disabled, cursor: "default" },
        },
        Switch: {
            base: { track: palette.track, accent: palette.accent, knob: palette.knob, gap: 8, cursor: "pointer" },
            hover: { track: palette.trackHover },
            focus: focusRing,
            disabled: { textColor: palette.dimText, accent: palette.disabled, knob: palette.dimText,
                        cursor: "default" },
        },
        Slider: {
            base: { track: palette.track, accent: palette.accent, knob: palette.knob, cursor: "pointer" },
            hover: { knob: palette.knobHover },
            focus: focusRing,
            disabled: { accent: palette.disabled, knob: palette.dimText, cursor: "default" },
        },
        List: {
            base: { background: palette.field, borderColor: palette.raised, textColor: palette.text,
                    track: palette.raisedHover, borderWidth: 1, radius: 6, paddingX: 10, paddingY: 6,
                    cursor: "pointer" },
            focus: focusRing,
            disabled: { textColor: palette.dimText, cursor: "default" },
        },
        // a line of a list (the mouse over it, the one selected)
        ListRow: {
            base: { background: null },
            hover: { background: palette.raisedHover },
            selected: { background: palette.accent, textColor: palette.onAccent },
            disabled: { textColor: palette.dimText },
        },
        TextField: {
            base: { background: palette.field, borderColor: palette.raisedHover, textColor: palette.text,
                    accent: palette.accent, track: palette.dimText,
                    borderWidth: 1, radius: 6, paddingX: 10, paddingY: 6, cursor: "text" },
            hover: { borderColor: palette.focus },
            focus: focusRing,
            disabled: { textColor: palette.dimText, cursor: "default" },
        },
        ImageView: {
            base: {},
        },
        Dropdown: {
            base: { background: palette.field, borderColor: palette.raisedHover, textColor: palette.text,
                    track: palette.dimText,
                    borderWidth: 1, radius: 6, paddingX: 10, paddingY: 6, cursor: "pointer" },
            hover: { borderColor: palette.focus },
            focus: focusRing,
            disabled: { textColor: palette.dimText, cursor: "default" },
        },
        PopupList: {
            base: { background: palette.raised, borderColor: palette.raisedHover, textColor: palette.text,
                    borderWidth: 1, radius: 6 },
        },
        // a line of the list of a dropdown, over ListRow: the one under the
        // mouse takes the accent, as a menu item
        PopupListRow: {
            hover: { background: palette.accent, textColor: palette.onAccent },
        },
        Menu: {
            base: { background: palette.raised, borderColor: palette.raisedHover, textColor: palette.text,
                    borderWidth: 1, radius: 6, paddingX: 4, paddingY: 4, gap: 0 },
        },
        MenuItem: {
            base: { background: null, radius: 4, paddingX: 12, paddingY: 6, cursor: "pointer" },
            hover: { background: palette.accent, textColor: palette.onAccent },
            focus: { background: palette.accent, textColor: palette.onAccent },
            disabled: { textColor: palette.dimText, background: null, cursor: "default" },
        },
        Dialog: {
            base: { background: palette.dialog, borderColor: palette.raisedHover, textColor: palette.text,
                    borderWidth: 1, radius: 10, paddingX: 22, paddingY: 18, gap: 16, minWidth: 320 },
        },
        Tooltip: {
            base: { background: palette.tooltip, borderColor: palette.raisedHover, textColor: palette.tooltipText,
                    radius: 4, paddingX: 8, paddingY: 4 },
        },
        Tabs: {
            base: { gap: 0 },
        },
        Tab: {
            base: { background: null, textColor: palette.dimText, accent: palette.accent,
                    radius: 6, paddingX: 14, paddingY: 8, cursor: "pointer" },
            hover: { background: palette.raised },
            checked: { textColor: palette.text },
            focus: { ...focusRing, background: palette.raised },
            disabled: { textColor: palette.disabled, cursor: "default" },
        },
        ScrollView: {
            base: { track: palette.indicator },
        },
        Grid: {
            base: { gap: 10 },
        },
        // a value shown (a bar or a dial), its fill by zone as HTML's <meter>:
        // green, yellow, red (user, 2026-12-07)
        Gauge: {
            base: { track: palette.track, accent: palette.success, warning: palette.warning, danger: palette.danger,
                    radius: 5, thickness: 10, fill: "zone" },
            disabled: { accent: palette.disabled, warning: palette.disabled, danger: palette.disabled,
                        textColor: palette.dimText },
        },
        Canvas: {
            base: {},
        },
    };
}

// The two themes of stdlib/ui; the default is the dark one.
export const darkTheme = makeTheme(DARK);
export const lightTheme = makeTheme(LIGHT);
export const defaultTheme = darkTheme;

// The dimming of the page under a modal layer (a dialog).
export const MODAL_SHADE = [0, 0, 0, 0.45];

/**
 * The style of a component: its theme's for its kinds (the most general
 * first: Component, then e.g. Box, then VBox) and its own `style` option,
 * each "base" then each state it is in; the inherited properties it leaves
 * unset (or sets to "inherit") taken from 'parentStyle' (null: none).
 * Returns a new plain object. Throws a TypeError for an "inherit" on a
 * property that is not inherited.
 */
export function resolveStyle(theme, kinds, own, states, parentStyle) {
    const style = {};

    // a layer of properties: its plain properties only (not its states)
    const lay = layer => {
        if (layer === undefined || layer === null) {
            return;
        }

        for (const [name, value] of Object.entries(layer)) {
            const isState = STATES.includes(name) || name === "base";
            if (isState) {
                continue;
            }

            const badInherit = value === INHERIT && !INHERITED.includes(name);
            if (badInherit) {
                throw new TypeError(`style: "${INHERIT}" is only for ${INHERITED.join(", ")}, not ${name}`);
            }

            style[name] = value;
        }
    };

    // the theme's kinds and the own style, base first, then the states in order
    const sources = [...kinds.map(kind => theme[kind]), own];
    for (const source of sources) {
        lay(source?.base);
        lay(own === source ? source : undefined);
    }

    for (const state of STATES) {
        if (!states[state]) {
            continue;
        }

        for (const source of sources) {
            lay(source?.[state]);
        }
    }

    // what it does not set, or sets to "inherit", taken from its parent
    for (const name of INHERITED) {
        const inherits = style[name] === undefined || style[name] === INHERIT;
        if (inherits) {
            style[name] = parentStyle !== null ? parentStyle[name] : undefined;
        }
    }

    return style;
}
