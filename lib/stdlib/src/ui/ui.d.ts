/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * A user interface in RETAINED mode: a tree of components built once by code
 * (pages of boxes of buttons, sliders, lists...), laid out like CSS flex
 * boxes, styled by a theme of plain objects, drawn whole at each frame by
 * `ui.draw(g)`.
 *
 * The program gives the interface its events, one line per function it
 * exports; each method returns true when the interface used the event (the
 * game then leaves it).
 *
 * Keyboard: Tab / Shift+Tab move the focus, Enter / Space press a button or
 * toggle a box, the arrows move a slider or a list, a text field takes the
 * text typed while it has the focus.
 *
 * @example
 * import { newFont } from "qjsfx/graphics";
 * import { Ui, Page, Label, Slider, Button } from "stdlib/ui";
 * import fontFile from "./OpenSans-Regular.ttf" with { type: "bytes" };
 *
 * let ui;
 * let volume = 0.5;
 *
 * export function load() {
 *     ui = new Ui({ font: newFont(fontFile, 18) });
 *     ui.show(new Page({ children: [
 *         new Label({ text: "Options" }),
 *         new Slider({ value: volume, onChange: value => { volume = value; } }),
 *         new Button({ text: "Jouer", onClick: () => console.log("go") }),
 *     ] }));
 * }
 *
 * export function draw(g) { ui.draw(g); }
 * export function mousepressed(x, y, button) { ui.mousepressed(x, y, button); }
 * export function mousereleased(x, y, button) { ui.mousereleased(x, y, button); }
 * export function mousemoved(x, y) { ui.mousemoved(x, y); }
 * export function wheelmoved(dx, dy) { ui.wheelmoved(dx, dy); }
 * export function keypressed(key, scancode, repeat) { ui.keypressed(key, scancode, repeat); }
 * export function textinput(text) { ui.textinput(text); }
 *
 * @module stdlib/ui
 */
declare module "stdlib/ui" {
    import type { Font, Graphics, Image } from "qjsfx/graphics";

    /**
     * A color: red, green, blue and optionally alpha, 0..1 each.
     */
    type Color = [number, number, number] | [number, number, number, number];

    /**
     * A gradient of a style (user, 2026-12-07), spread over what it paints:
     * "horizontal" (left to right, the default) or "vertical" (top to
     * bottom), its stops `[offset 0..1, color]`. Where there is no rectangle
     * to spread it over (a text, a mark), the color of its first stop.
     */
    interface StyleGradient {
        gradient?: "horizontal" | "vertical";
        stops: [number, Color][];
    }

    /**
     * The properties of a style. Each is optional; `font` and `textColor`
     * are inherited from the parent (as in CSS) when not set or set to
     * "inherit"; no other property is.
     */
    interface StyleProperties {
        /** The background, a color or a gradient; null: none. */
        background?: Color | StyleGradient | null;
        /** The border, a color or a gradient; null: none. */
        borderColor?: Color | StyleGradient | null;
        /** Its width in pixels (keep it the same in every state: the content is inside it). */
        borderWidth?: number;
        /**
         * A ring just OUTSIDE the component (the focus), as CSS's outline: it
         * changes nothing of its size, border or content. Drawn under its
         * background or mark, which must cover it. null: none.
         */
        outlineColor?: Color | null;
        /** The width of the outline, pixels. */
        outlineWidth?: number;
        /** The radius of the corners, pixels. */
        radius?: number;
        /** Inside, left and right, pixels. */
        paddingX?: number;
        /** Inside, top and bottom, pixels. */
        paddingY?: number;
        /** The color of the text (inherited; "inherit": the parent's, even over the theme). */
        textColor?: Color | "inherit";
        /** The font of the text (inherited; "inherit": the parent's, even over the theme). */
        font?: Font | "inherit";
        /**
         * The mouse cursor over it, CSS's names (inherited; "inherit": the
         * parent's): "default" the arrow, "pointer" the hand (the theme's for
         * what is clicked), "text" the I-beam (a text field), "none" hidden
         * (a game's page). Over nothing that takes the mouse: the page's (or
         * the layer on top's).
         */
        cursor?: "default" | "pointer" | "text" | "none" | "inherit";
        /** What shows a value: a slider's fill, a checked box, a switch on, a list's selected line. */
        accent?: Color;
        /** The rail of a slider or a switch, a list's scroll bar, a field's placeholder. */
        track?: Color;
        /** The knob of a slider or a switch (the web's "thumb"). */
        thumb?: Color;
        /** The mark of a Knob, that points at its value. */
        mark?: Color;
        /** Between the children of a box, pixels. */
        gap?: number;
        /** A gauge's fill in a zone next to its optimum one. */
        warning?: Color;
        /** A gauge's fill in its far zone. */
        danger?: Color;
        /** The thickness of a gauge's bar or arc, pixels. */
        thickness?: number;
        /**
         * A gauge's fill: "zone" (the default: the color of the value's
         * zone) or "gradient" (a gradient of the zones' colors over its whole
         * track: the part filled shows the colors up to the value).
         */
        fill?: "zone" | "gradient";
        /**
         * "visible" (the default): what it draws may go out of it; "hidden":
         * its content, text and children cut to its bounds less its border,
         * as CSS's (not inherited). A text field, a list, a view that
         * scrolls, a canvas, a dropdown's value always cut theirs.
         */
        overflow?: "visible" | "hidden";
        /**
         * The least width of a dialog, pixels (bounded by the window): a
         * short message does not make a narrow box. The theme gives 320.
         */
        minWidth?: number;
    }

    /**
     * A style by state: "base" always applies, then each state the component
     * is in, in this order, each over the previous one. The names are CSS's:
     * "active" while pressed; "checked" for a checkbox, a switch, a tab;
     * "selected" for the line of a list.
     */
    interface StateStyles {
        base?: StyleProperties;
        hover?: StyleProperties;
        active?: StyleProperties;
        checked?: StyleProperties;
        selected?: StyleProperties;
        focus?: StyleProperties;
        disabled?: StyleProperties;
    }

    /**
     * The `style` option of a component: plain properties (laid over the
     * theme's "base") and state objects (over the theme's states).
     */
    type Style = StyleProperties & StateStyles;

    /**
     * A theme: the styles of each kind of component, by its class name
     * ("Component" for all, "Box", "VBox", "HBox", "Page", "Label",
     * "Button", "Checkbox", "Switch", "Slider", "List", "TextField",
     * "ImageView", "Gauge", "Knob"...); a component takes those of its kinds, the most general
     * first. The entry "Ui" (its base) is the ROOT every page and layer
     * inherits from: the default text color (and font, unless Ui's option
     * gives one); its background is the window's, read by `ui.background`.
     * Make one from another: `{ ...defaultTheme, Button: { ... } }`.
     */
    type Theme = { [kind: string]: StateStyles };

    /** The dark theme. */
    const darkTheme: Theme;

    /** The light theme: the same shapes and sizes as the dark one. */
    const lightTheme: Theme;

    /** The default theme: the dark one. */
    const defaultTheme: Theme;

    /**
     * The colors a theme is painted with (makeTheme): each [r, g, b, a?]
     * from 0 to 1; thumbBorder may be null (no ring around a slider's knob).
     */
    interface Palette {
        /** The background of the window (ui.background). */
        screen: Color;
        /** The text; dimText: a disabled or secondary one. */
        text: Color;
        dimText: Color;
        /** The text over the accent or a solid (a button, a line selected). */
        onAccent: Color;
        /** The inside of a field, a list, a checkbox. */
        field: Color;
        /** A menu, a popup list, a tab hovered; raisedHover: the borders. */
        raised: Color;
        raisedHover: Color;
        /** The rail of a slider or a switch, a knob's arc; trackHover: hovered. */
        track: Color;
        trackHover: Color;
        /** The knob of a slider or a switch; thumbHover: a slider's, hovered. */
        thumb: Color;
        thumbHover: Color;
        /** The ring around a slider's knob; null: none. */
        thumbBorder: Color | null;
        /** The mark of a Knob. */
        mark: Color;
        /** What shows a value (a slider's fill, a box checked, a knob's arc), and its states. */
        accent: Color;
        accentHover: Color;
        accentActive: Color;
        /** What carries text over a color (a button, a line selected), and its states. */
        solid: Color;
        solidHover: Color;
        solidActive: Color;
        /** The focus ring, a border hovered. */
        focus: Color;
        /** What shows a value, disabled. */
        disabled: Color;
        /** A gauge's zones: optimum, next to it, far. */
        success: Color;
        warning: Color;
        danger: Color;
        /** The background of a dialog. */
        dialog: Color;
        /** The background of a tooltip, its text. */
        tooltip: Color;
        tooltipText: Color;
        /** The scroll indicator of a ScrollView. */
        indicator: Color;
    }

    /**
     * A theme of the same shapes, sizes and states as darkTheme and
     * lightTheme, painted with the colors of 'palette': a program's own
     * colors without writing every entry.
     */
    function makeTheme(palette: Palette): Theme;

    /**
     * The options every component takes.
     */
    interface ComponentOptions {
        /** To find it: `find(id)`. */
        id?: string;
        /** A fixed place in its parent's content area (out of a box's flow). */
        x?: number;
        y?: number;
        /** A fixed size, pixels; else its content's. */
        width?: number;
        height?: number;
        /** In a box: its share of the space left (0: none, the default). */
        grow?: number;
        /** In a box: its own alignment across the box, over the box's `align`. */
        alignSelf?: "start" | "center" | "end" | "stretch";
        /** False: not drawn, out of the layout. */
        visible?: boolean;
        /** False: shown disabled, takes no input. */
        enabled?: boolean;
        /** Laid over the theme's. */
        style?: Style;
        /** A text shown near the mouse when it rests on the component (600 ms). */
        tooltip?: string;
        /** Its children. */
        children?: Component[];
    }

    /**
     * The base of every component; a program may extend it (override
     * measure(), drawContent(g), the on... methods).
     */
    class Component {
        constructor(options?: ComponentOptions);

        /** Its id; null. */
        id: string | null;
        /** Its parent; null. */
        readonly parent: Component | null;
        /** Its children. */
        readonly children: Component[];
        /** Where the layout put it, the interface's pixels (the window's at 100 %). */
        readonly bounds: { x: number; y: number; width: number; height: number };
        /** Drawn and laid out. */
        visible: boolean;
        /** Takes input (shown disabled when false). */
        enabled: boolean;

        /** Adds a child (at the end, or at `index`); returns it. */
        add<T extends Component>(child: T, index?: number): T;
        /** Removes a child. */
        remove(child: Component): void;
        /** Removes every child. */
        clear(): void;
        /** The component of this id among itself and its descendants; null. */
        find(id: string): Component | null;
        /** Its size or content changed: laid out again before the next frame. */
        invalidate(): void;
        /** Its style, resolved from the theme and its own. */
        resolvedStyle(): StyleProperties;
        /** The size its content wants, padding included (to override). */
        measure(): { width: number; height: number };
        /** Draws what it shows over its background (to override). */
        drawContent(g: Graphics): void;

        // What a component of the program overrides to take input: the
        // getters say what it takes (all false here); the Ui calls the
        // on... methods (the mouse in the interface's pixels, the window's
        // at 100 %).

        /** Takes the mouse; else the mouse goes to what is under it. */
        get interactive(): boolean;
        /** Takes the keyboard: Tab stops on it. */
        get focusable(): boolean;
        /**
         * Keeps a press that moves; false: a ScrollView around it takes the
         * press over once the mouse moved a few pixels (it then gets neither
         * onClick nor onRelease).
         */
        get keepsDrag(): boolean;
        /** Editable, as the web's contentEditable: the text typed while it has the focus goes to it (onInput). */
        get editable(): boolean;
        /** A button went down over it (it is then pressed, "active"). */
        onPress(x: number, y: number): void;
        /** The mouse moved over it. */
        onHover(x: number, y: number): void;
        /** The mouse moved while it is pressed. */
        onDrag(x: number, y: number): void;
        /** The button went up, after a press on it (wherever the mouse is). */
        onRelease(x: number, y: number): void;
        /** The button went up over it, after a press on it. */
        onClick(x: number, y: number): void;
        /** A key while it has the focus; true when it used it. */
        onKey(key: string): boolean;
        /** Text typed while it has the focus (when editable), as the web's input event; true when it used it. */
        onInput(text: string): boolean;
        /** The wheel over it; true when it used it (else its parent gets it). */
        onWheel(dx: number, dy: number): boolean;
        /** It got the keyboard focus. */
        onFocus(): void;
        /** It lost the keyboard focus. */
        onBlur(): void;
    }

    /**
     * The options of a box.
     */
    interface BoxOptions extends ComponentOptions {
        /** Along the box: "start" (default), "center", "end", "between". */
        justify?: "start" | "center" | "end" | "between";
        /** Across the box: "stretch" (default), "start", "center", "end". */
        align?: "start" | "center" | "end" | "stretch";
        /** Pixels between two children (default: the style's). */
        gap?: number;
        /** Children that do not fit go on a new line. */
        wrap?: boolean;
    }

    /**
     * Places its children in a row or a column, as a CSS flex box: each its
     * size, the space left shared by `grow`, the rest by `justify`; across by
     * `align`.
     */
    class Box extends Component {
        constructor(options?: BoxOptions & { direction?: "row" | "column" });
    }

    /** A column of children. */
    class VBox extends Box {
        constructor(options?: BoxOptions);
    }

    /** A row of children. */
    class HBox extends Box {
        constructor(options?: BoxOptions);
    }

    /**
     * A page: a column that fills the window, its children centered across
     * by default. Shown by `ui.show()` / `ui.push()`.
     */
    class Page extends Box {
        constructor(options?: BoxOptions);
    }

    /** A line of text. */
    class Label extends Component {
        constructor(options?: ComponentOptions & { text?: string });
        text: string;
    }

    /** A button: onClick() when clicked, or Enter / Space with the focus. */
    class Button extends Component {
        constructor(options?: ComponentOptions & { text?: string; onClick?: (button: Button) => void });
        text: string;
    }

    /** The options of a Checkbox or a Switch. */
    interface ToggleOptions extends ComponentOptions {
        text?: string;
        checked?: boolean;
        onChange?: (checked: boolean, component: Component) => void;
    }

    /** A box to check, with its text. */
    class Checkbox extends Component {
        constructor(options?: ToggleOptions);
        text: string;
        checked: boolean;
    }

    /** A switch, on or off, with its text. */
    class Switch extends Component {
        constructor(options?: ToggleOptions);
        text: string;
        checked: boolean;
    }

    /**
     * A slider from `min` to `max`: dragged, or moved by the arrows (a step;
     * without step a hundredth of the range), Home, End.
     */
    class Slider extends Component {
        constructor(options?: ComponentOptions & {
            min?: number; max?: number; step?: number; value?: number;
            onChange?: (value: number, slider: Slider) => void;
        });
        min: number;
        max: number;
        step: number;
        value: number;
    }

    /**
     * Lines of text, one selected, that scroll: the wheel, a drag (released
     * while moving, it goes on and slows down; a press stops it), the
     * arrows, Page Up / Page Down, Home, End. A press selects the line under
     * it at once; Enter calls onActivate. Its scroll bar only shows the
     * scroll, seen while it moves. Its lines are styled by the theme's
     * "ListRow" ("PopupListRow" over it in a dropdown's list), by state:
     * "hover" (under the mouse), "selected", "disabled".
     */
    class List extends Component {
        constructor(options?: ComponentOptions & {
            items?: string[]; selected?: number;
            onSelect?: (index: number, item: string, list: List) => void;
            onActivate?: (index: number, item: string, list: List) => void;
        });
        items: string[];
        /** The index of the line selected; -1: none. */
        selected: number;
    }

    /**
     * A field of one line of text: the text typed while it has the focus,
     * Backspace, Delete (Ctrl: a word), the arrows, Home, End (with Shift
     * they select; Ctrl+arrows: word by word); the mouse selects by dragging,
     * Shift+click from the caret, a double click a word; Ctrl+A selects
     * everything; Ctrl+C / X / V copy, cut, paste (the system's clipboard);
     * Enter calls onSubmit.
     */
    class TextField extends Component {
        constructor(options?: ComponentOptions & {
            text?: string; placeholder?: string; maxLength?: number;
            onChange?: (text: string, field: TextField) => void;
            onSubmit?: (text: string, field: TextField) => void;
        });
        text: string;
        placeholder: string;
        /** The text selected; "" when none. */
        readonly selectedText: string;
        /** Selects from `start` to `end` (characters; the caret at `end`). */
        select(start: number, end: number): void;
    }

    /**
     * A value chosen among items: shows it; a click, Enter, Space or Down
     * open its list under it (over it without room), which a click or Enter
     * chooses from and Escape or a click elsewhere closes; Up / Down while
     * closed choose the previous / next item.
     */
    class Dropdown extends Component {
        constructor(options?: ComponentOptions & {
            items?: string[]; selected?: number; placeholder?: string;
            onSelect?: (index: number, item: string, dropdown: Dropdown) => void;
        });
        items: string[];
        /** The index of the item chosen; -1: none. */
        selected: number;
        placeholder: string;
        /** Opens its list. */
        open(): void;
        /** Closes its list. */
        close(): void;
    }

    /**
     * A row of tabs over the content of the one chosen (the others are
     * hidden); the arrows on a tab choose the one beside it.
     */
    class Tabs extends Box {
        constructor(options?: ComponentOptions & {
            tabs?: { title: string; content: Component }[];
            selected?: number;
            gap?: number;
            onChange?: (index: number, tabs: Tabs) => void;
        });
        /** The index of the tab shown. */
        selected: number;
    }

    /**
     * One child (`content`) larger than its place, scrolled: the wheel
     * (across: a wheel that turns sideways, or up and down with Shift
     * held), a drag (with inertia), even one that starts on a
     * button in it (the button then gets no click, and the focus goes back
     * where it was; a slider, a text field, a list or a canvas with onDrag
     * keep their drag); the keyboard focus
     * scrolls it to show the component that gets it. Its bars, as on iOS,
     * only show the scroll: seen while it moves, then faded out.
     */
    class ScrollView extends Component {
        constructor(options?: ComponentOptions & { content?: Component });
        /** Its content: its first child; null. */
        readonly content: Component | null;
        /** The scroll, pixels. */
        readonly scrollX: number;
        readonly scrollY: number;
        /** Scrolls to (x, y), within its bounds; true when it moved. */
        scrollTo(x: number, y: number): boolean;
    }

    /**
     * Children in rows and columns (row by row): each column as wide as its
     * widest child, the width left shared by `columnGrow`; each child fills
     * the width of its column.
     */
    class Grid extends Component {
        constructor(options?: ComponentOptions & {
            columns?: number; gap?: number; columnGrow?: number[];
            align?: "start" | "center" | "end" | "stretch";
        });
    }

    /**
     * A place the program draws itself (a chart, an oscilloscope...): at each
     * frame onDraw draws with `g`, its origin at the canvas's top left, cut
     * to it; the mouse comes in the same coordinates. The 3D (g.model) does
     * not go in a canvas.
     */
    class Canvas extends Component {
        constructor(options?: ComponentOptions & {
            onDraw?: (g: Graphics, width: number, height: number, canvas: Canvas) => void;
            onPress?: (x: number, y: number, canvas: Canvas) => void;
            onDrag?: (x: number, y: number, canvas: Canvas) => void;
            onRelease?: (x: number, y: number, canvas: Canvas) => void;
            onHover?: (x: number, y: number, canvas: Canvas) => void;
            /** True when it used the wheel. */
            onWheel?: (dx: number, dy: number, canvas: Canvas) => boolean;
            /** True when it used the key (with focusable: true). */
            onKey?: (key: string, canvas: Canvas) => boolean;
            /** Takes the keyboard (Tab stops on it). */
            focusable?: boolean;
        });
    }

    /**
     * A value shown, never set by the mouse or the keyboard, as HTML's
     * `<meter>`: a bar (horizontal or vertical, filled from its start) or a
     * dial (an arc of 270 degrees open at the bottom, filled clockwise). Its
     * fill takes the style's `accent` while the value is in the optimum
     * region, `warning` in a region next to it, `danger` in the far one,
     * by HTML's rules on `low`, `high` and `optimum`. Its `text`, if any, is
     * written in its middle. Style: track, accent, warning, danger, radius
     * (a bar's corners), thickness. Default size: 200 long (a bar), 120 x
     * 120 (a dial).
     */
    class Gauge extends Component {
        /**
         * HTML's defaults: min 0, max 1, value min, low min, high max,
         * optimum the middle; each bound within the others as HTML binds
         * them. A TypeError for another kind or orientation.
         */
        constructor(options?: ComponentOptions & {
            /** "bar" (default) or "dial". */
            kind?: "bar" | "dial";
            /** A bar's: "horizontal" (default) or "vertical". */
            orientation?: "horizontal" | "vertical";
            value?: number;
            min?: number;
            max?: number;
            /** The top of the low region. */
            low?: number;
            /** The bottom of the high region. */
            high?: number;
            /** The best value: says which region is good. */
            optimum?: number;
            /** Written in its middle ("": none). */
            text?: string;
        });
        /** Within min..max. */
        value: number;
        text: string;
        readonly kind: "bar" | "dial";
        readonly orientation: "horizontal" | "vertical";
        readonly min: number;
        readonly max: number;
        readonly low: number;
        readonly high: number;
        readonly optimum: number;
    }

    /**
     * A value turned as a knob of an audio device: an arc of 270 degrees
     * open at the bottom (the dial of Gauge), filled clockwise up to the
     * value, a round body in its middle with a mark pointing at the value;
     * the value's text under it when `format` is given. A vertical drag
     * turns it (up: more; the whole range over 200 pixels, ten times
     * slower with Shift held), a notch of the wheel or an arrow by a step
     * (a hundredth of the range without step), Page Up / Page Down by ten,
     * Home and End to the ends; a double click gives back `defaultValue`.
     * Style: track, accent, mark (the mark), background and borderColor (the
     * body), thickness (the arc's band: default a twelfth of its size),
     * textColor and font (its text). Default size: 48 x 48 (`size`).
     */
    class Knob extends Component {
        constructor(options?: ComponentOptions & {
            min?: number; max?: number; step?: number; value?: number;
            /** What a double click gives back; default: `value`. */
            defaultValue?: number;
            /** The side of its dial, pixels (default 48). */
            size?: number;
            /** The text written under it (none: no text). */
            format?: (value: number) => string;
            onChange?: (value: number, knob: Knob) => void;
        });
        min: number;
        max: number;
        step: number;
        /** Within min..max, on a step; set: onChange is not called. */
        value: number;
        defaultValue: number;
    }

    /**
     * A layer over the page (Ui.openLayer, a dropdown's list, a menu, a
     * dialog).
     */
    interface Layer {
        readonly root: Component;
        readonly modal: boolean;
    }

    /** An image of qjsfx/graphics, scaled to fit its bounds, centered. */
    class ImageView extends Component {
        constructor(options?: ComponentOptions & { image?: Image });
        image: Image | null;
    }

    /**
     * The interface: its pages, its theme, the events of the program. It
     * works in its own pixels, the window's over the screen's display scale
     * (`g.devicePixelRatio`: 1.5 at 150 %), and draws scaled by it: its
     * components keep their size on every screen, their text sharp. Sizes,
     * bounds, styles and a Canvas's drawing are in its pixels; the mouse
     * events and popupMenu take the window's points, as the program gets
     * them.
     */
    class Ui {
        /**
         * @param options font: the text of every component unless a style
         *   gives another (stdlib/ui has no font of its own); theme: default
         *   `defaultTheme`.
         */
        constructor(options?: { font?: Font; titleFont?: Font; theme?: Theme });

        /** The theme; set another: every style resolved again from the next frame. */
        theme: Theme;
        /**
         * The background of the window, from the theme ("Ui"): what the
         * program clears with, its red, green and blue (the interface
         * does not paint it: a game may draw under it); null: none.
         */
        readonly background: Color | null;
        /** The page shown; null. */
        readonly page: Page | null;
        /** The component with the keyboard focus; null. */
        readonly focused: Component | null;
        /** The mouse, in the interface's pixels (the last event's). */
        readonly mouseX: number;
        readonly mouseY: number;

        /** Shows `page` alone. */
        show(page: Page): void;
        /** Shows `page` over the one shown. */
        push(page: Page): void;
        /** Back to the page under the one shown. */
        pop(): void;
        /** The focus to `component` (null: none). */
        setFocus(component: Component | null): void;
        /** The focus to the next (or previous) component that takes the keyboard. */
        moveFocus(backwards?: boolean): void;

        /**
         * Opens a layer over the page: `place` gives where its root goes
         * (asked at each layout); `modal` shades and blocks what is under
         * it; `dismissable` closes it when the mouse presses outside it;
         * `focus` gets the keyboard; Escape calls onCancel and closes it.
         */
        openLayer(options: {
            root: Component;
            place: (windowWidth: number, windowHeight: number) => { x: number; y: number; width: number; height: number };
            modal?: boolean;
            dismissable?: boolean;
            focus?: Component | null;
            onClose?: () => void;
            onCancel?: () => void;
        }): Layer;
        /** Closes a layer (and those over it); the focus goes back. */
        closeLayer(layer: Layer): void;
        /**
         * A context menu at the window point (x, y), kept in the window; a
         * click on an item closes it, then calls its onClick.
         */
        popupMenu(x: number, y: number, items: { text: string; onClick?: () => void; enabled?: boolean }[]): Layer;
        /**
         * A modal dialog centered in the window: a click on a button calls
         * its onClick, then closes the dialog unless onClick returns false;
         * Escape calls onCancel.
         */
        dialog(options: {
            title?: string;
            content?: Component | string;
            buttons?: { text: string; onClick?: () => boolean | void }[];
            onCancel?: () => void;
            width?: number;
        }): Layer;
        /** A question with two answers (default "Non" / "Oui"); Escape: onNo. */
        confirm(message: string, options?: {
            title?: string; yes?: string; no?: string; onYes?: () => void; onNo?: () => void;
        }): Layer;

        /** Lays out (when needed) and draws the page shown, its layers, the tooltip. */
        draw(g: Graphics): void;
        mousepressed(x: number, y: number, button: number): boolean;
        mousereleased(x: number, y: number, button: number): boolean;
        mousemoved(x: number, y: number): boolean;
        wheelmoved(dx: number, dy: number): boolean;
        keypressed(key: string, scancode?: string, repeat?: boolean): boolean;
        textinput(text: string): boolean;
    }

    /**
     * g.color() from a style's color, or g.gradient() from a style's
     * gradient spread over `rect` (window pixels; without it: the color of
     * its first stop). For components of the program.
     */
    function setColor(g: Graphics, color: Color | StyleGradient,
                      rect?: { x: number; y: number; width: number; height: number }): void;

    /**
     * The outline of a style around a rectangle of corner `radius`, to draw
     * under the shape it surrounds (for components of the program).
     */
    function drawOutline(g: Graphics, style: StyleProperties, x: number, y: number, width: number, height: number,
                         radius: number): void;

    /** A line of text in a style's font and color, centered in `height` from `top`. */
    function drawText(g: Graphics, style: StyleProperties, text: string, left: number, top: number, height: number): void;

    /** The size of a line of text in a style's font. */
    function textSize(style: StyleProperties, text: string): { width: number; height: number };
}
