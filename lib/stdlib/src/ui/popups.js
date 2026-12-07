/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// What stdlib/ui shows over the page, in a LAYER of the Ui (ui.js
// openLayer): the list of a Dropdown, a context menu (Ui.popupMenu), a
// dialog (Ui.dialog, Ui.confirm). A light layer (a list, a menu) closes when
// the mouse presses outside it; a modal one (a dialog) blocks the page
// under it. Escape closes the layer on top.
import { Component, setColor, drawText, textSize } from "stdlib/ui/component";
import { VBox, HBox } from "stdlib/ui/box";
import { Label, Button } from "stdlib/ui/controls";
import { List } from "stdlib/ui/list";

// The lines a dropdown's list shows at most before it scrolls.
const DROPDOWN_LINES = 8;

// The arrow of a dropdown: its width, and the room it takes on the right.
const ARROW_WIDTH = 10;
const ARROW_ROOM = 24;

// Pixels between a dropdown and its list, between a dialog and the window's
// edges.
const POPUP_GAP = 2;
const DIALOG_MARGIN = 40;

// ### Dropdown ##################################################################

/**
 * The list of an open Dropdown: a click (without dragging) or Enter chooses.
 */
class PopupList extends List {
    constructor(options, onChoose) {
        super(options);
        this.onChoose = onChoose;
    }

    styleKinds() {
        return ["Component", "List", "PopupList"];
    }

    rowKinds() {
        return ["ListRow", "PopupListRow"];
    }

    onRelease(x, y) {
        // a click that neither dragged nor stopped a glide chooses
        const chooses = !this.drag.dragging && !this.drag.stoppedGlide && this.lineAt(y) >= 0;
        super.onRelease(x, y);
        if (chooses) {
            this.onChoose(this.selected);
        }
    }

    onKey(key) {
        if (key === "return" || key === "keypad enter" || key === "space") {
            if (this.selected >= 0) {
                this.onChoose(this.selected);
            }
            return true;
        }

        return super.onKey(key);
    }
}

/**
 * A value chosen among items: shows it, opens its list under it (over it
 * when there is no room below) on a click, Enter, Space or Down; Up / Down
 * while closed choose the previous / next one.
 */
export class Dropdown extends Component {
    /**
     * Component's options, items (strings), selected (an index, -1: none),
     * placeholder (shown dim while none), onSelect(index, item).
     */
    constructor(options = {}) {
        super(options);
        this.dropdownItems = (options.items ?? []).map(String);
        this.selectedIndex = options.selected ?? -1;
        this.placeholder = options.placeholder ?? "";
        this.onSelectHandler = options.onSelect ?? null;
        this.layer = null;
    }

    styleKinds() {
        return ["Component", "Dropdown"];
    }

    get focusable() {
        return true;
    }

    get interactive() {
        return true;
    }

    get items() {
        return this.dropdownItems;
    }

    set items(value) {
        this.dropdownItems = value.map(String);
        this.selectedIndex = Math.min(this.selectedIndex, this.dropdownItems.length - 1);
        this.invalidate();
    }

    get selected() {
        return this.selectedIndex;
    }

    set selected(index) {
        this.selectedIndex = Math.min(this.dropdownItems.length - 1, Math.max(-1, index));
    }

    /**
     * Chooses item 'index' (onSelect told when it changed).
     */
    choose(index) {
        const bounded = Math.min(this.dropdownItems.length - 1, Math.max(0, index));
        if (bounded === this.selectedIndex || this.dropdownItems.length === 0) {
            return;
        }

        this.selectedIndex = bounded;
        this.onSelectHandler?.(bounded, this.dropdownItems[bounded], this);
    }

    measure() {
        // as wide as its widest item (at least the placeholder), its arrow
        const style = this.resolvedStyle();
        const texts = [this.placeholder, ...this.dropdownItems];
        const widest = Math.max(...texts.map(text => textSize(style, text).width));
        const line = textSize(style, "Ag").height;
        return { width: widest + 2 * (style.paddingX ?? 0) + ARROW_ROOM, height: line + 2 * (style.paddingY ?? 0) };
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const area = this.contentArea();
        const { x, y, width, height } = this.bounds;

        // the item chosen, else the placeholder (dim)
        const chosen = this.selectedIndex >= 0 ? this.dropdownItems[this.selectedIndex] : null;
        this.ui.pushClip(g, { x: area.x, y: area.y, width: area.width - ARROW_ROOM, height: area.height });
        if (chosen !== null) {
            drawText(g, style, chosen, area.x, area.y, area.height);
        } else {
            drawText(g, { ...style, textColor: style.track ?? style.textColor }, this.placeholder, area.x, area.y,
                     area.height);
        }
        this.ui.popClip(g);

        // the arrow: down, up while open
        const middleX = x + width - ARROW_ROOM / 2;
        const middleY = y + height / 2;
        const half = ARROW_WIDTH / 2;
        const tip = this.layer !== null ? -half / 2 : half / 2;
        setColor(g, style.textColor ?? [1, 1, 1, 1]);
        g.line(middleX - half, middleY - tip, middleX, middleY + tip, 2);
        g.line(middleX, middleY + tip, middleX + half, middleY - tip, 2);
    }

    /**
     * Opens its list in a light layer, under it (over it without room).
     */
    open() {
        if (this.layer !== null || this.ui === null || this.dropdownItems.length === 0) {
            return;
        }

        const list = new PopupList({ items: this.dropdownItems, selected: this.selectedIndex }, index => {
            this.choose(index);
            this.close();
        });

        this.layer = this.ui.openLayer({
            root: list,
            dismissable: true,
            focus: list,
            place: (windowWidth, windowHeight) => {
                const lines = Math.min(DROPDOWN_LINES, this.dropdownItems.length);
                const border = list.resolvedStyle().borderWidth ?? 0;
                const height = lines * list.lineHeight() + 2 * border;
                const below = this.bounds.y + this.bounds.height + POPUP_GAP;
                const fitsBelow = below + height <= windowHeight;
                const top = fitsBelow ? below : Math.max(0, this.bounds.y - POPUP_GAP - height);
                return { x: this.bounds.x, y: top, width: this.bounds.width, height };
            },
            onClose: () => {
                this.layer = null;
            },
        });
        list.reveal(this.selectedIndex);
    }

    /**
     * Closes its list.
     */
    close() {
        if (this.layer !== null) {
            this.ui.closeLayer(this.layer);
        }
    }

    onClick() {
        // at the click, not the press: a ScrollView around it may take the
        // press over (user, 2026-12-07)
        if (this.layer === null) {
            this.open();
        } else {
            this.close();
        }
    }

    onKey(key) {
        const opens = key === "return" || key === "keypad enter" || key === "space";
        if (opens || (key === "down" && this.selectedIndex < 0)) {
            this.open();
            return true;
        }

        if (key === "down" || key === "up") {
            this.choose(this.selectedIndex + (key === "down" ? 1 : -1));
            return true;
        }

        return false;
    }
}

// ### Menus #####################################################################

/**
 * A context menu: a column of its items.
 */
class Menu extends VBox {
    styleKinds() {
        return ["Component", "Box", "Menu"];
    }
}

/**
 * An item of a menu: a flat button, its text on the left; Up / Down move
 * to the item beside it.
 */
class MenuItem extends Button {
    styleKinds() {
        return ["Component", "MenuItem"];
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const area = this.contentArea();
        drawText(g, style, this.text, area.x, this.bounds.y, this.bounds.height);
    }

    onKey(key) {
        if (key === "up" || key === "down") {
            this.ui.moveFocus(key === "up");
            return true;
        }

        return super.onKey(key);
    }
}

/**
 * Opens a context menu at the window point (x, y) (moved to stay in the
 * window): its items [{ text, onClick, enabled }]; a click on one closes the
 * menu, then calls its onClick. Returns the layer (Ui.closeLayer).
 */
export function openMenu(ui, x, y, items) {
    let layer = null;
    const menu = new Menu({
        gap: 0,
        align: "stretch",
        children: items.map(item => new MenuItem({
            text: item.text,
            enabled: item.enabled ?? true,
            onClick: () => {
                ui.closeLayer(layer);
                item.onClick?.();
            },
        })),
    });

    const firstUsable = menu.children.find(child => child.enabled) ?? null;
    layer = ui.openLayer({
        root: menu,
        dismissable: true,
        focus: firstUsable,
        place: (windowWidth, windowHeight) => {
            const size = menu.wantedSize();
            return {
                x: Math.max(0, Math.min(x, windowWidth - size.width)),
                y: Math.max(0, Math.min(y, windowHeight - size.height)),
                width: size.width,
                height: size.height,
            };
        },
    });
    return layer;
}

// ### Dialogs ###################################################################

/**
 * A dialog: a column with its title, its content and its buttons.
 */
class DialogBox extends VBox {
    styleKinds() {
        return ["Component", "Box", "Dialog"];
    }
}

/**
 * Opens a modal dialog centered in the window: title, content (a component
 * or a text), buttons [{ text, onClick }] (a click calls onClick then closes
 * the dialog, unless onClick returns false), onCancel (Escape), width.
 * Returns the layer (Ui.closeLayer).
 */
export function openDialog(ui, options) {
    let layer = null;

    // its buttons, on the right
    const buttons = (options.buttons ?? [{ text: "OK" }]).map(spec => new Button({
        text: spec.text,
        onClick: () => {
            const keep = spec.onClick?.() === false;
            if (!keep) {
                ui.closeLayer(layer);
            }
        },
    }));

    // the title, the content, the buttons
    const children = [];
    if (options.title !== undefined) {
        const titleStyle = options.titleFont !== undefined && options.titleFont !== null
            ? { font: options.titleFont } : null;
        children.push(new Label({ text: options.title, style: titleStyle }));
    }

    const content = typeof options.content === "string" ? new Label({ text: options.content }) : options.content;
    if (content !== undefined && content !== null) {
        children.push(content);
    }

    children.push(new HBox({ justify: "end", children: buttons }));
    const box = new DialogBox({ width: options.width, align: "stretch", children });

    layer = ui.openLayer({
        root: box,
        modal: true,
        focus: buttons[buttons.length - 1] ?? null,
        place: (windowWidth, windowHeight) => {
            // its size: the one its content wants, at least the theme's
            // minWidth, at most the window's
            const size = box.wantedSize();
            const leastWidth = box.resolvedStyle().minWidth ?? 0;
            const width = Math.min(Math.max(size.width, leastWidth), windowWidth - DIALOG_MARGIN);
            const height = Math.min(size.height, windowHeight - DIALOG_MARGIN);
            return { x: (windowWidth - width) / 2, y: (windowHeight - height) / 2, width, height };
        },
        onCancel: options.onCancel ?? null,
    });
    return layer;
}

/**
 * A question with two answers: 'message', the buttons `no` and `yes`
 * (default "Non" and "Oui"), onYes / onNo (Escape: onNo), title.
 */
export function openConfirm(ui, message, options = {}) {
    return ui.dialog({
        title: options.title,
        content: message,
        buttons: [
            { text: options.no ?? "Non", onClick: () => options.onNo?.() },
            { text: options.yes ?? "Oui", onClick: () => options.onYes?.() },
        ],
        onCancel: () => options.onNo?.(),
    });
}

// ### Tooltips ##################################################################

/**
 * Draws the tooltip 'text' near the window point (x, y), in the style
 * 'style' (the theme's "Tooltip"), kept in the window.
 */
export function drawTooltip(g, style, text, x, y, windowWidth, windowHeight) {
    const size = textSize(style, text);
    const width = size.width + 2 * (style.paddingX ?? 0);
    const height = size.height + 2 * (style.paddingY ?? 0);
    const left = Math.max(0, Math.min(x + 14, windowWidth - width));
    const top = y + 22 + height <= windowHeight ? y + 22 : Math.max(0, y - 8 - height);

    if (style.borderColor !== undefined && style.borderColor !== null) {
        setColor(g, style.borderColor);
        g.rectangle(left - 1, top - 1, width + 2, height + 2, (style.radius ?? 0) + 1);
    }

    setColor(g, style.background ?? [0, 0, 0, 0.9]);
    g.rectangle(left, top, width, height, style.radius ?? 0);
    drawText(g, style, text, left + (style.paddingX ?? 0), top, height);
}
