/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A field of one line of text. While it has the focus the text typed comes
// to it (the Ui starts qjsfx/input's text input), with a caret that blinks.
//
// The selection runs from the ANCHOR to the CARET (both indexes in the
// string's code points: an accent typed with a dead key, an emoji, one
// each); anchor === caret: none. It is made with:
//   - Shift + the arrows / Home / End (Ctrl: word by word);
//   - a drag of the mouse, Shift + click (from the caret), a double click
//     (the word), Ctrl+A (everything).
// Typing, Backspace, Delete and a paste replace it. Ctrl+C copies it, Ctrl+X
// cuts it, Ctrl+V pastes the clipboard (its line ends as spaces: one line).
// Enter calls onSubmit(text). A text wider than the field scrolls so that
// the caret stays seen.
import { isKeyDown, getClipboard, setClipboard } from "qjsfx/input";
import { Component, setColor, drawText, textSize } from "stdlib/ui/component";

// Its width when none is given.
const DEFAULT_WIDTH = 200;

// The caret: its width, its blink period (ms).
const CARET_WIDTH = 2;
const BLINK_MS = 1000;

// Two presses closer than this (ms and pixels) make a double click.
const DOUBLE_CLICK_MS = 400;
const DOUBLE_CLICK_DISTANCE = 4;

// The opacity of the selection's background (the accent color).
const SELECTION_ALPHA = 0.45;

/**
 * True for a character of a word (a letter, a digit, '_').
 */
function isWordCharacter(character) {
    return /[\p{L}\p{N}_]/u.test(character);
}

export class TextField extends Component {
    /**
     * Component's options, text, placeholder (shown dim while empty),
     * maxLength (characters), onChange(text), onSubmit(text).
     */
    constructor(options = {}) {
        super(options);
        this.characters = [...(options.text ?? "")];
        this.placeholder = options.placeholder ?? "";
        this.maxLength = options.maxLength ?? Infinity;
        this.onChangeHandler = options.onChange ?? null;
        this.onSubmitHandler = options.onSubmit ?? null;
        this.caret = this.characters.length;
        this.anchor = this.caret;
        this.offset = 0;              // pixels of the text scrolled out on the left
        this.blinkStart = Date.now();
        this.lastPress = { time: 0, x: 0, y: 0 };
        this.dragging = false;
    }

    styleKinds() {
        return ["Component", "TextField"];
    }

    get focusable() {
        return true;
    }

    get interactive() {
        return true;
    }

    /**
     * A drag selects its text: a ScrollView around it never takes its press over.
     */
    get keepsDrag() {
        return true;
    }

    get editable() {
        return true;
    }

    get text() {
        return this.characters.join("");
    }

    set text(value) {
        this.characters = [...String(value)].slice(0, this.maxLength);
        this.caret = Math.min(this.caret, this.characters.length);
        this.anchor = this.caret;
    }

    /**
     * The text selected; "" when none.
     */
    get selectedText() {
        const { start, end } = this.selection();
        return this.characters.slice(start, end).join("");
    }

    /**
     * Selects from 'start' to 'end' (code points; the caret at 'end').
     */
    select(start, end) {
        this.anchor = this.bound(start);
        this.caret = this.bound(end);
        this.blinkStart = Date.now();
    }

    /**
     * The selection, in order: { start, end } (start === end: none).
     */
    selection() {
        return { start: Math.min(this.anchor, this.caret), end: Math.max(this.anchor, this.caret) };
    }

    /**
     * 'index' within the text.
     */
    bound(index) {
        return Math.min(this.characters.length, Math.max(0, index));
    }

    measure() {
        const style = this.resolvedStyle();
        const line = textSize(style, "Ag").height;
        return { width: DEFAULT_WIDTH, height: line + 2 * (style.paddingY ?? 0) };
    }

    /**
     * The width of the text before character 'index'.
     */
    widthBefore(index) {
        return textSize(this.resolvedStyle(), this.characters.slice(0, index).join("")).width;
    }

    /**
     * The character boundary nearest the window x.
     */
    indexAt(x) {
        const area = this.contentArea();
        const target = x - area.x + this.offset;
        let best = 0;
        let bestDistance = Infinity;

        for (let i = 0; i <= this.characters.length; i++) {
            const distance = Math.abs(this.widthBefore(i) - target);
            if (distance < bestDistance) {
                best = i;
                bestDistance = distance;
            }
        }

        return best;
    }

    /**
     * The start of the word before 'index' (spaces skipped), or the end of the
     * word after it ('forwards').
     */
    wordEdge(index, forwards) {
        const chars = this.characters;
        let at = index;

        if (forwards) {
            while (at < chars.length && !isWordCharacter(chars[at])) {
                at++;
            }
            while (at < chars.length && isWordCharacter(chars[at])) {
                at++;
            }
        } else {
            while (at > 0 && !isWordCharacter(chars[at - 1])) {
                at--;
            }
            while (at > 0 && isWordCharacter(chars[at - 1])) {
                at--;
            }
        }

        return at;
    }

    /**
     * Scrolls so that the caret is seen.
     */
    revealCaret(area) {
        const caretX = this.widthBefore(this.caret);
        if (caretX - this.offset > area.width - CARET_WIDTH) {
            this.offset = caretX - area.width + CARET_WIDTH;
        } else if (caretX < this.offset) {
            this.offset = caretX;
        }
    }

    /**
     * Replaces the selection (or nothing, at the caret) by 'inserted' (an
     * array of characters, cut to what fits); onChange told when the text
     * changed.
     */
    replaceSelection(inserted) {
        const { start, end } = this.selection();
        const room = this.maxLength - (this.characters.length - (end - start));
        const fitting = inserted.slice(0, Math.max(0, room));
        const changes = end > start || fitting.length > 0;

        this.characters.splice(start, end - start, ...fitting);
        this.caret = start + fitting.length;
        this.anchor = this.caret;
        this.blinkStart = Date.now();
        if (changes) {
            this.onChangeHandler?.(this.text, this);
        }
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const area = this.contentArea();
        this.revealCaret(area);
        this.ui.pushClip(g, area);

        // the selection's background, while it has the focus
        const { start, end } = this.selection();
        if (this.states.focus && end > start) {
            const from = area.x + this.widthBefore(start) - this.offset;
            const to = area.x + this.widthBefore(end) - this.offset;
            const accent = style.accent ?? [0.3, 0.5, 1, 1];
            g.color(accent[0], accent[1], accent[2], SELECTION_ALPHA);
            g.rectangle(from, area.y, to - from, area.height);
        }

        // the text (or the placeholder, dim)
        const empty = this.characters.length === 0;
        if (empty && this.placeholder !== "") {
            drawText(g, { ...style, textColor: style.track ?? style.textColor }, this.placeholder, area.x, area.y,
                     area.height);
        } else {
            drawText(g, style, this.text, area.x - this.offset, area.y, area.height);
        }

        // the caret, blinking, while it has the focus
        const shown = this.states.focus && (Date.now() - this.blinkStart) % BLINK_MS < BLINK_MS / 2;
        if (shown) {
            const x = area.x + this.widthBefore(this.caret) - this.offset;
            setColor(g, style.accent ?? style.textColor);
            g.rectangle(x, area.y, CARET_WIDTH, area.height);
        }

        this.ui.popClip(g);
    }

    onPress(x, y) {
        // a double click: the word under it
        const now = Date.now();
        const last = this.lastPress;
        const isDouble = now - last.time < DOUBLE_CLICK_MS
            && Math.abs(x - last.x) <= DOUBLE_CLICK_DISTANCE && Math.abs(y - last.y) <= DOUBLE_CLICK_DISTANCE;
        this.lastPress = { time: isDouble ? 0 : now, x, y };

        const index = this.indexAt(x);
        if (isDouble) {
            this.select(this.wordEdge(index, false), this.wordEdge(index, true));
            this.dragging = false;
            return;
        }

        // else the caret there; with Shift the selection goes from the caret
        const extend = isKeyDown("left shift", "right shift");
        this.select(extend ? this.anchor : index, index);
        this.dragging = true;
    }

    onDrag(x) {
        if (this.dragging) {
            this.caret = this.indexAt(x);
            this.blinkStart = Date.now();
        }
    }

    onRelease() {
        this.dragging = false;
    }

    onInput(text) {
        this.replaceSelection([...text]);
        return true;
    }

    /**
     * Moves the caret to 'index'; the selection grows with Shift, else it
     * is dropped.
     */
    moveCaret(index) {
        const extend = isKeyDown("left shift", "right shift");
        this.caret = this.bound(index);
        if (!extend) {
            this.anchor = this.caret;
        }

        this.blinkStart = Date.now();
    }

    onKey(key) {
        const control = isKeyDown("left ctrl", "right ctrl");
        const { start, end } = this.selection();
        const hasSelection = end > start;

        // the clipboard and "everything"
        if (control) {
            switch (key) {
                case "a": {
                    this.select(0, this.characters.length);
                    return true;
                }
                case "c": {
                    if (hasSelection) {
                        setClipboard(this.selectedText);
                    }
                    return true;
                }
                case "x": {
                    if (hasSelection) {
                        setClipboard(this.selectedText);
                        this.replaceSelection([]);
                    }
                    return true;
                }
                case "v": {
                    const pasted = getClipboard().replace(/\r?\n|\r/g, " ");
                    this.replaceSelection([...pasted]);
                    return true;
                }
                default: {
                    break;
                }
            }
        }

        switch (key) {
            case "backspace": {
                // the selection, else the character (Ctrl: the word) before
                if (!hasSelection) {
                    this.anchor = control ? this.wordEdge(this.caret, false) : this.bound(this.caret - 1);
                }
                this.replaceSelection([]);
                return true;
            }
            case "delete": {
                if (!hasSelection) {
                    this.anchor = control ? this.wordEdge(this.caret, true) : this.bound(this.caret + 1);
                }
                this.replaceSelection([]);
                return true;
            }
            case "left": {
                // without Shift, a selection collapses to its start
                const collapse = hasSelection && !isKeyDown("left shift", "right shift") && !control;
                this.moveCaret(collapse ? start : control ? this.wordEdge(this.caret, false) : this.caret - 1);
                return true;
            }
            case "right": {
                const collapse = hasSelection && !isKeyDown("left shift", "right shift") && !control;
                this.moveCaret(collapse ? end : control ? this.wordEdge(this.caret, true) : this.caret + 1);
                return true;
            }
            case "home": {
                this.moveCaret(0);
                return true;
            }
            case "end": {
                this.moveCaret(this.characters.length);
                return true;
            }
            case "return":
            case "keypad enter": {
                this.onSubmitHandler?.(this.text, this);
                return true;
            }
            default: {
                return false;
            }
        }
    }

    onFocus() {
        this.blinkStart = Date.now();
    }
}
