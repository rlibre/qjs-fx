/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// stdlib/ui: a user interface in RETAINED mode (user, 2026-12-07): a tree
// of components built once by code (pages of boxes of buttons, sliders,
// lists...), laid out as flex boxes, styled by a theme of plain objects,
// drawn whole at each frame with g, given the program's mouse and keyboard.
//
//   const ui = new Ui({ font });
//   ui.show(new Page({ children: [
//       new Label({ text: "Options" }),
//       new Slider({ value: 0.5, onChange: v => { volume = v; } }),
//       new Button({ text: "Jouer", onClick: () => start() }),
//   ] }));
//
//   export function draw(g) { ui.draw(g); }
//   export function mousepressed(x, y, b) { ui.mousepressed(x, y, b); }
//   ... mousereleased, mousemoved, wheelmoved, keypressed, textinput: each
//   returns true when the interface used the event (the game leaves it).
//
// The Ui: the pages (a stack: show, push, pop); the LAYERS over the page
// (openLayer: a dropdown's list, a context menu, a dialog; the one on top
// gets the mouse and the keys first; a light one closes when the mouse
// presses outside it, a modal one shades and blocks what is under it;
// Escape closes the one on top); the layout (again only when the tree or
// the window changed); the clip stack of the components that cut their
// children; the mouse (the component under it is "hover" and gets onHover;
// a press is captured by its component until released: "active", onDrag,
// onClick when released over it; a ScrollView around it watches it and takes
// it over once the mouse moved, unless the component keeps its drag); the
// scroll indicators flashed when a page is shown or a layer opens; the
// tooltip of the component the mouse
// rests on; the focus (Tab / Shift+Tab within the layer on top, else the
// page; a click; the keys and the text typed go to the focused component;
// qjsfx/input's text input runs while a TextField has it; the ScrollViews
// around it scroll to show it).
//
// The components are re-exported as they are, with "export ... from".
import { isKeyDown, startTextInput, stopTextInput, setCursor } from "qjsfx/input";
import { defaultTheme, resolveStyle, MODAL_SHADE } from "stdlib/ui/theme";
import { setColor } from "stdlib/ui/component";
import { openMenu, openDialog, openConfirm, drawTooltip } from "stdlib/ui/popups";

export { defaultTheme, darkTheme, lightTheme, makeTheme } from "stdlib/ui/theme";
export { Component, setColor, drawText, drawOutline, textSize } from "stdlib/ui/component";
export { Box, VBox, HBox, Page } from "stdlib/ui/box";
export { Label, Button, Checkbox, Switch, Slider, ImageView } from "stdlib/ui/controls";
export { List } from "stdlib/ui/list";
export { TextField } from "stdlib/ui/textfield";
export { Tabs, ScrollView, Grid } from "stdlib/ui/containers";
export { Dropdown } from "stdlib/ui/popups";
export { Canvas } from "stdlib/ui/canvas";
export { Gauge } from "stdlib/ui/gauge";
export { Knob } from "stdlib/ui/knob";

// The mouse button that presses components (the left one).
const MAIN_BUTTON = 1;

// The time the mouse must rest on a component before its tooltip shows (ms).
const TOOLTIP_DELAY_MS = 600;

export class Ui {
    /**
     * An interface: font (a Font of qjsfx/graphics, the text of every
     * component unless a style gives another), titleFont (the title of the
     * dialogs; default: font), theme (default: defaultTheme).
     */
    constructor(options = {}) {
        this.activeTheme = options.theme ?? defaultTheme;
        this.fontOption = options.font ?? null;
        this.rootStyle = this.makeRootStyle();
        this.titleFont = options.titleFont ?? options.font ?? null;
        this.pages = [];
        this.layers = [];
        this.layoutNeeded = true;
        this.laidOutWidth = 0;
        this.laidOutHeight = 0;
        this.clips = [];
        this.hovered = null;
        this.captured = null;
        this.watcher = null;     // the ScrollView watching the press captured; null
        // the focus before a watched press, given back if the ScrollView takes it
        this.focusBeforePress = null;
        this.focused = null;
        this.mouseX = 0;                // the mouse, in the interface's pixels
        this.mouseY = 0;
        // the display scale of the last frame drawn (g.devicePixelRatio): the
        // interface's pixels are the window's over it (user, 2026-12-07: the
        // same size on every screen); fixedPixelRatio: the tests' instead
        this.pixelRatio = 1;
        this.fixedPixelRatio = null;
        this.restingSince = Date.now();
        this.cursorShown = "default";   // the mouse cursor set last (setCursor)
    }

    // ### Theme #################################################################

    /**
     * The theme in force.
     */
    get theme() {
        return this.activeTheme;
    }

    /**
     * Another theme, from the next frame: the styles of every page and layer
     * resolved again, the layout made again (sizes may change).
     */
    set theme(value) {
        this.activeTheme = value;
        this.rootStyle = this.makeRootStyle();

        for (const root of [...this.pages, ...this.layers.map(layer => layer.root)]) {
            root.restyle();
        }

        this.layoutNeeded = true;
    }

    /**
     * The style the pages and the layers inherit from (font, textColor): the
     * theme's entry "Ui" (its base), the font option over its font.
     */
    makeRootStyle() {
        const themed = resolveStyle(this.activeTheme, ["Ui"], null, {}, null);
        return { ...themed, font: this.fontOption ?? themed.font ?? null };
    }

    /**
     * The background of the window, from the theme's entry "Ui": the color
     * the program clears with (the interface does not paint it); null: none.
     */
    get background() {
        return this.rootStyle.background ?? null;
    }

    // ### Pages #################################################################

    /**
     * The page shown now; null.
     */
    get page() {
        return this.pages.length > 0 ? this.pages[this.pages.length - 1] : null;
    }

    /**
     * Shows 'page' alone (the stack emptied).
     */
    show(page) {
        this.leavePage();
        this.pages = [page];
        this.enterPage();
    }

    /**
     * Shows 'page' over the one shown (pop() comes back).
     */
    push(page) {
        this.leavePage();
        this.pages.push(page);
        this.enterPage();
    }

    /**
     * Back to the page under the one shown (nothing when it is the last).
     */
    pop() {
        if (this.pages.length < 2) {
            return;
        }

        this.leavePage();
        this.pages.pop();
        this.enterPage();
    }

    /**
     * The page shown is left: its layers closed, no hover, capture nor focus
     * stays on it.
     */
    leavePage() {
        while (this.layers.length > 0) {
            this.closeLayer(this.layers[this.layers.length - 1]);
        }

        this.setFocus(null);
        this.setHovered(null);
        this.releaseCapture();
        this.page?.attach(null);
    }

    /**
     * The new page shown: attached, laid out at the next frame, its scroll
     * indicators flashed.
     */
    enterPage() {
        const page = this.page;
        if (page === null) {
            return;
        }

        page.attach(this);
        this.layoutNeeded = true;
        this.flashIndicators(page);
    }

    /**
     * Flashes the scroll indicators of 'root' and its descendants (a page
     * shown, a layer opened: what scrolls is seen).
     */
    flashIndicators(root) {
        root.flashIndicator?.();

        for (const child of root.children) {
            this.flashIndicators(child);
        }
    }

    /**
     * A component leaves the tree: what pointed to it is cleared
     * (Component.attach).
     */
    forget(component) {
        if (this.focused === component) {
            this.setFocus(null);
        }

        if (this.hovered === component) {
            this.hovered = null;
        }

        const watching = this.watcher === component;
        if (this.captured === component || watching) {
            this.releaseCapture();
        }
    }

    // ### Layers ################################################################

    /**
     * The layer on top; null.
     */
    get topLayer() {
        return this.layers.length > 0 ? this.layers[this.layers.length - 1] : null;
    }

    /**
     * Opens a layer over the page and the other layers: root (a component),
     * place(windowWidth, windowHeight) -> { x, y, width, height } (where its
     * root goes, asked at each layout), modal (shades and blocks what is
     * under it), dismissable (closes when the mouse presses outside it),
     * focus (the component that gets the keyboard), onClose, onCancel
     * (Escape). Returns the layer, for closeLayer().
     */
    openLayer(options) {
        const layer = {
            root: options.root,
            place: options.place,
            modal: options.modal ?? false,
            dismissable: options.dismissable ?? false,
            onClose: options.onClose ?? null,
            onCancel: options.onCancel ?? null,
            previousFocus: this.focused,
        };

        // on top, laid out at the next frame, with the focus, what scrolls seen
        this.layers.push(layer);
        layer.root.attach(this);
        this.layoutNeeded = true;
        this.setFocus(options.focus ?? null);
        this.flashIndicators(layer.root);
        return layer;
    }

    /**
     * Closes a layer (and the ones over it): the focus goes back to where it
     * was when it opened.
     */
    closeLayer(layer) {
        const index = this.layers.indexOf(layer);
        if (index < 0) {
            return;
        }

        // the ones over it first
        while (this.layers.length > index + 1) {
            this.closeLayer(this.layers[this.layers.length - 1]);
        }

        // out of the tree, the focus back
        this.layers.pop();
        if (this.captured !== null && this.isInside(this.captured, layer.root)) {
            this.releaseCapture();
        }

        layer.root.attach(null);
        const back = layer.previousFocus;
        this.setFocus(back !== null && back.ui === this ? back : null);
        layer.onClose?.();
    }

    /**
     * A context menu at the window point (x, y) (as the program's
     * mousepressed gives it): items [{ text, onClick, enabled }]. Returns its
     * layer.
     */
    popupMenu(x, y, items) {
        return openMenu(this, x / this.pixelRatio, y / this.pixelRatio, items);
    }

    /**
     * A modal dialog: title, content (a component or a text), buttons
     * [{ text, onClick }], onCancel, width. Returns its layer.
     */
    dialog(options) {
        return openDialog(this, { titleFont: this.titleFont, ...options });
    }

    /**
     * A question with two answers: options yes, no (their texts), onYes,
     * onNo, title. Returns its layer.
     */
    confirm(message, options = {}) {
        return openConfirm(this, message, options);
    }

    /**
     * True when 'component' is 'root' or one of its descendants.
     */
    isInside(component, root) {
        for (let at = component; at !== null; at = at.parent) {
            if (at === root) {
                return true;
            }
        }

        return false;
    }

    // ### Drawing ###############################################################

    /**
     * Draws the page shown with 'g', then its layers, then the tooltip
     * (laid out first when the tree or the window changed), in the
     * interface's pixels: the window's over its display scale, drawn scaled
     * by it (the text stays sharp: graphics draws scaled text from its SDF).
     */
    draw(g) {
        const page = this.page;
        if (page === null) {
            return;
        }

        // the display scale, and the window's size in the interface's pixels
        this.pixelRatio = this.fixedPixelRatio ?? g.devicePixelRatio;
        const width = g.width / this.pixelRatio;
        const height = g.height / this.pixelRatio;

        // laid out at that size when needed, the layers where they ask
        const resized = width !== this.laidOutWidth || height !== this.laidOutHeight;
        if (this.layoutNeeded || resized) {
            page.place(0, 0, width, height);
            for (const layer of this.layers) {
                const rect = layer.place(width, height);
                layer.root.place(Math.round(rect.x), Math.round(rect.y), Math.round(rect.width),
                                 Math.round(rect.height));
            }

            this.layoutNeeded = false;
            this.laidOutWidth = width;
            this.laidOutHeight = height;
        }

        // scaled by the display scale: the page, then each layer (a modal one
        // shades what is under it), then the tooltip
        g.push();
        g.scale(this.pixelRatio);
        this.clips = [];
        page.draw(g);

        for (const layer of this.layers) {
            if (layer.modal) {
                setColor(g, MODAL_SHADE);
                g.rectangle(0, 0, width, height);
            }

            layer.root.draw(g);
        }

        g.clip();
        this.drawTooltip(g, width, height);
        g.pop();
        this.showCursor();
    }

    /**
     * The mouse cursor of the style of the component pressed, else of the one
     * under the mouse, else (nothing that takes the mouse there) of the layer
     * on top's root or the page, as CSS takes the element under the mouse
     * (a game's page with cursor "none" hides it); set when it changed.
     */
    showCursor() {
        const background = this.topLayer?.root ?? this.page;
        const shown = this.captured ?? this.hovered ?? background;
        const style = shown !== null ? shown.resolvedStyle() : this.rootStyle;
        const cursor = style.cursor ?? "default";
        if (cursor !== this.cursorShown) {
            setCursor(cursor);
            this.cursorShown = cursor;
        }
    }

    /**
     * The tooltip of the component the mouse rests on, once it rested long
     * enough (none while a press is held), kept in the window ('width' x
     * 'height' of the interface's pixels).
     */
    drawTooltip(g, width, height) {
        const hovered = this.hovered;
        const resting = Date.now() - this.restingSince >= TOOLTIP_DELAY_MS;
        const shows = hovered !== null && hovered.tooltip !== null && resting && this.captured === null;
        if (!shows) {
            return;
        }

        const style = resolveStyle(this.activeTheme, ["Component", "Tooltip"], null, {}, this.rootStyle);
        drawTooltip(g, style, hovered.tooltip, this.mouseX, this.mouseY, width, height);
    }

    /**
     * Limits the drawing to 'rect' within the clip in force (a component
     * that cuts its children or its content); popClip() goes back.
     */
    pushClip(g, rect) {
        // the intersection with the current one
        const current = this.clips.length > 0 ? this.clips[this.clips.length - 1] : null;
        let { x, y, width, height } = rect;
        if (current !== null) {
            const right = Math.min(x + width, current.x + current.width);
            const bottom = Math.min(y + height, current.y + current.height);
            x = Math.max(x, current.x);
            y = Math.max(y, current.y);
            width = Math.max(0, right - x);
            height = Math.max(0, bottom - y);
        }

        const clip = { x, y, width, height };
        this.clips.push(clip);
        this.setWindowClip(g, clip);
    }

    /**
     * g.clip() of 'clip' (the interface's pixels): g.clip takes the window's,
     * the transform not applied.
     */
    setWindowClip(g, clip) {
        const ratio = this.pixelRatio;
        g.clip(clip.x * ratio, clip.y * ratio, clip.width * ratio, clip.height * ratio);
    }

    /**
     * Back to the clip in force before the last pushClip().
     */
    popClip(g) {
        this.clips.pop();
        const current = this.clips.length > 0 ? this.clips[this.clips.length - 1] : null;
        if (current === null) {
            g.clip();
        } else {
            this.setWindowClip(g, current);
        }
    }

    // ### The mouse #############################################################

    /**
     * The component that takes the mouse at the window point (x, y): in the
     * layer on top first (a modal one blocks what is under it; the root of a
     * layer hides what is under it), then the page; the deepest visible and
     * usable one that is interactive or has a tooltip, the last drawn first,
     * inside the clips of its parents; a child out of its parent is found
     * there, as CSS's overflow "visible", unless the parent cuts it. Null.
     */
    componentAt(x, y) {
        const search = component => {
            if (!component.visible) {
                return null;
            }

            // its children first, even out of it (out of their clip: none
            // of them)
            const clip = component.childClip();
            const inClip = clip === null
                || (x >= clip.x && y >= clip.y && x < clip.x + clip.width && y < clip.y + clip.height);
            if (inClip) {
                for (let i = component.children.length - 1; i >= 0; i--) {
                    const found = search(component.children[i]);
                    if (found !== null) {
                        return found;
                    }
                }
            }

            // then itself, within its bounds
            const takesMouse = component.interactive || component.tooltip !== null;
            const isHit = takesMouse && component.usable && component.contains(x, y);
            return isHit ? component : null;
        };

        // the layers, from the top
        for (let i = this.layers.length - 1; i >= 0; i--) {
            const layer = this.layers[i];
            const found = search(layer.root);
            if (found !== null) {
                return found;
            }

            if (layer.modal || layer.root.contains(x, y)) {
                return null;
            }
        }

        return this.page === null ? null : search(this.page);
    }

    /**
     * The component under the mouse becomes 'component' (hover state); the
     * mouse starts resting.
     */
    setHovered(component) {
        if (this.hovered === component) {
            return;
        }

        this.hovered?.setState("hover", false);
        this.hovered = component;
        this.hovered?.setState("hover", true);
        this.restingSince = Date.now();
    }

    /**
     * The mouse moved to the window point (x, y). True when the interface is
     * under the mouse or dragging.
     */
    mousemoved(x, y) {
        return this.movedTo(x / this.pixelRatio, y / this.pixelRatio);
    }

    /**
     * A button went down at the window point (x, y). True when the interface
     * used it.
     */
    mousepressed(x, y, button) {
        return this.pressedAt(x / this.pixelRatio, y / this.pixelRatio, button);
    }

    /**
     * A button went up at the window point (x, y). True when one was pressed.
     */
    mousereleased(x, y, button) {
        return this.releasedAt(x / this.pixelRatio, y / this.pixelRatio, button);
    }

    /**
     * The mouse at (x, y) of the interface's pixels: the component pressed is
     * dragged, the one under the mouse is hovered (onHover).
     */
    movedTo(x, y) {
        this.mouseX = x;
        this.mouseY = y;
        this.restingSince = Date.now();

        if (this.captured !== null) {
            this.takeOverByWatcher(x, y);
            this.captured.onDrag(x, y);
            return true;
        }

        const under = this.componentAt(x, y);
        this.setHovered(under);
        under?.onHover(x, y);
        return under !== null || this.topLayer?.modal === true;
    }

    /**
     * A button went down at (x, y) of the interface's pixels: outside a light
     * layer, the layer closes; else the component under the mouse is pressed
     * (and focused when it takes the keyboard); on nothing the focus is
     * dropped, unless a layer is open (a press on a dialog's shade keeps its
     * focus). True when the interface used it.
     */
    pressedAt(x, y, button) {
        this.mouseX = x;
        this.mouseY = y;
        const top = this.topLayer;
        const target = this.componentAt(x, y);

        // a press outside the light layer on top closes it, and goes no further
        const inTopRoot = top !== null && top.root.contains(x, y);
        const outsideTop = top !== null && (target === null || !this.isInside(target, top.root)) && !inTopRoot;
        if (outsideTop && top.dismissable) {
            this.closeLayer(top);
            return true;
        }

        // the interface takes a press on nothing in a layer, or under a modal one
        const blocked = inTopRoot || top?.modal === true;
        if (button !== MAIN_BUTTON) {
            return target !== null || blocked;
        }

        // nothing there: the focus goes, when no layer is open
        if (target === null) {
            const noLayer = this.layers.length === 0;
            if (noLayer) {
                this.setFocus(null);
            }

            return blocked;
        }

        // a press that stops the glide of the ScrollView around goes to it,
        // not to the child
        const watcher = this.watcherOf(target);
        const stopsGlide = watcher !== null && watcher.gliding;
        const pressed = stopsGlide ? watcher : target;

        // the component pressed, focused (which may scroll to show it), told
        const focusBefore = this.focused;
        this.capture(pressed);
        pressed.onPress(x, y);

        // the ScrollView around it watches the press, from its scroll now
        const watches = watcher !== null && !stopsGlide;
        if (watches) {
            watcher.watchPress(x, y);
            this.watcher = watcher;
            this.focusBeforePress = focusBefore;
        }

        return true;
    }

    /**
     * The press is captured by 'component': "active", focused when it takes
     * the keyboard (else the focus goes).
     */
    capture(component) {
        this.captured = component;
        component.setState("active", true);
        this.setFocus(component.focusable ? component : null);
    }

    /**
     * No press captured nor watched any more (the component captured is
     * not told).
     */
    releaseCapture() {
        this.captured?.setState("active", false);
        this.captured = null;
        this.watcher = null;
        this.focusBeforePress = null;
    }

    /**
     * The ScrollView that watches a press on 'component': the nearest one
     * around it, unless it keeps its drag; null.
     */
    watcherOf(component) {
        if (component.keepsDrag) {
            return null;
        }

        for (let at = component.parent; at !== null; at = at.parent) {
            const watches = at.watchPress !== undefined;
            if (watches) {
                return at;
            }
        }

        return null;
    }

    /**
     * The mouse at (x, y) during a press: once it moved far enough, the
     * ScrollView watching it takes the press from the component, which
     * loses "active" and gets neither onClick nor onRelease (as iOS's
     * canCancelContentTouches); the focus goes back where it was before the
     * press (scrolling changes nothing else, user 2026-12-07).
     */
    takeOverByWatcher(x, y) {
        const watcher = this.watcher;
        const takesOver = watcher !== null && watcher.watchDrag(x, y);
        if (!takesOver) {
            return;
        }

        // the press, to the ScrollView
        this.captured.setState("active", false);
        this.captured = watcher;
        this.watcher = null;
        watcher.setState("active", true);

        // the focus back, unless it left the interface meanwhile; not shown,
        // which would scroll the view under the drag
        const before = this.focusBeforePress;
        const stillHere = before !== null && before.ui === this;
        this.setFocus(stillHere ? before : null, { reveal: false });
        this.focusBeforePress = null;
    }

    /**
     * A button went up at (x, y) of the interface's pixels: the component
     * pressed is clicked when the mouse is still over it, then released.
     * True when one was pressed.
     */
    releasedAt(x, y, button) {
        this.mouseX = x;
        this.mouseY = y;
        const target = this.captured;
        const watcher = this.watcher;
        if (button !== MAIN_BUTTON || target === null) {
            return false;
        }

        // clicked when released over it, then released (the ScrollView that
        // watched it did not drag; the click may have changed the page)
        if (target.contains(x, y) && target.usable) {
            target.onClick(x, y);
        }

        target.onRelease(x, y);
        watcher?.endWatch();
        this.releaseCapture();
        this.setHovered(this.componentAt(x, y));
        return true;
    }

    /**
     * The wheel: to the component under the mouse, else its parents in turn,
     * until one uses it. True when one did (or a modal layer blocks it).
     */
    wheelmoved(dx, dy) {
        let component = this.componentAt(this.mouseX, this.mouseY);

        while (component !== null) {
            if (component.onWheel(dx, dy)) {
                return true;
            }

            component = component.parent;
        }

        return this.topLayer?.modal === true;
    }

    // ### The keyboard ##########################################################

    /**
     * The focus to 'component' (null: none): told onBlur / onFocus; the text
     * input runs while it wants text; the ScrollViews around it show it,
     * unless options.reveal is false.
     */
    setFocus(component, options = {}) {
        const reveals = options.reveal ?? true;
        const previous = this.focused;
        if (previous === component) {
            return;
        }

        // the previous one left
        if (previous !== null) {
            previous.setState("focus", false);
            previous.onBlur();
        }

        this.focused = component;

        // the new one, shown by the views that scroll around it
        if (component !== null) {
            component.setState("focus", true);
            component.onFocus();
        }

        const shows = component !== null && reveals;
        if (shows) {
            for (let at = component.parent; at !== null; at = at.parent) {
                at.revealComponent?.(component);
            }
        }

        // the text input for an editable component (a text field)
        const wasEditable = previous?.editable ?? false;
        const isEditable = component?.editable ?? false;
        if (isEditable && !wasEditable) {
            startTextInput();
        } else if (wasEditable && !isEditable) {
            stopTextInput();
        }
    }

    /**
     * The components that take the keyboard, in the order of the tree: in
     * the layer on top, else on the page (visible and usable ones only).
     */
    focusables() {
        const found = [];
        const walk = component => {
            if (!component.visible) {
                return;
            }

            if (component.focusable && component.usable) {
                found.push(component);
            }

            for (const child of component.children) {
                walk(child);
            }
        };

        const scope = this.topLayer?.root ?? this.page;
        if (scope !== null) {
            walk(scope);
        }

        return found;
    }

    /**
     * The focus to the next component that takes the keyboard (the previous
     * one with 'backwards'), round.
     */
    moveFocus(backwards) {
        const list = this.focusables();
        if (list.length === 0) {
            return;
        }

        const index = list.indexOf(this.focused);
        const step = backwards ? -1 : 1;
        const next = index < 0 ? (backwards ? list.length - 1 : 0) : (index + step + list.length) % list.length;
        this.setFocus(list[next]);
    }

    /**
     * A key went down: Escape closes the layer on top, Tab moves the focus,
     * the other keys go to the focused component. True when the interface
     * used it (every key while a text field has the focus, so that the game
     * does not act on what is typed; every key under a modal layer).
     */
    keypressed(key, scancode, repeat) {
        const top = this.topLayer;
        if (key === "escape" && top !== null) {
            top.onCancel?.();
            this.closeLayer(top);
            return true;
        }

        if (key === "tab") {
            this.moveFocus(isKeyDown("left shift", "right shift"));
            return true;
        }

        const focused = this.focused;
        const used = focused !== null && focused.onKey(key);
        return used || (focused?.editable ?? false) || top?.modal === true;
    }

    /**
     * Text typed: to the focused component when it is editable (onInput).
     */
    textinput(text) {
        const focused = this.focused;
        if (focused === null || !(focused.editable ?? false)) {
            return false;
        }

        return focused.onInput(text);
    }
}
