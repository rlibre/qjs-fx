# Input

A program learns about the keyboard and the mouse in two ways: the functions
its main module exports (`keypressed`, `mousepressed`...) are called when
something happens, and the module `qjsfx/input` tells what is true right now
(which keys are held, where the mouse is). The same module starts and stops
text input, sets the mouse cursor, keeps the mouse in the window, and reads
and writes the clipboard.

The full reference is in the typings VS Code shows for `qjsfx/input` (and for
the type `Game` of `qjsfx/graphics`, which lists the callbacks).

## Events and state

The callbacks are optional functions exported by the main module, as
`load`, `update` and `draw` are (see [program.md](program.md)):

| Callback | Called when |
| --- | --- |
| `keypressed(key, scancode, repeat)` | a key goes down, or repeats while it is held (`repeat` is `true`) |
| `keyreleased(key, scancode)` | a key goes up |
| `mousepressed(x, y, button)` | a mouse button goes down |
| `mousereleased(x, y, button)` | a mouse button goes up |
| `mousemoved(x, y)` | the mouse moves |
| `wheelmoved(dx, dy)` | the wheel turns |
| `textinput(text)` | text is typed, between `startTextInput()` and `stopTextInput()` |

- `x` and `y` are in pixels from the top left of the window.
- `button` is 1 for the left button, 2 for the right one, 3 for the middle
  one.
- `dy` counts notches away from the user (positive) or towards the user
  (negative), `dx` to the right; a touchpad gives fractions.

Use the callbacks for things that happen once (a jump, a menu choice, a
click) and `qjsfx/input` for things that last (moving while a key is held).

The state that `qjsfx/input` reads is updated just before each callback is
called: inside `keypressed`, `isKeyDown()` of that key is already `true`;
inside `keyreleased` it is already `false`; inside `mousepressed`,
`isMouseDown()` of that button is already `true`.

```js
import { isKeyDown } from "qjsfx/input";

const player = { x: 400, y: 300, jumping: false };

export function update(dt) {
    // held: moves as long as the key is down
    if (isKeyDown("left")) {
        player.x -= 200 * dt;
    }

    if (isKeyDown("right")) {
        player.x += 200 * dt;
    }
}

export function keypressed(key, scancode, repeat) {
    // once per press: the automatic repeat is ignored
    if (key === "space" && !repeat) {
        player.jumping = true;
    }
}
```

## Keys by layout and by position

Each key has two names:

- `key`: its name in the keyboard's layout. On a French (AZERTY) keyboard,
  the key marked A is `"a"`.
- `scancode`: its name by position, as on a QWERTY keyboard. On a French
  keyboard, the key marked A is `"q"`, the key marked Z is `"w"`.

`isKeyDown(...names)` checks by layout, `isScancodeDown(...names)` by
position. Both take one or more names and return `true` if any of them is
down. A name that is not a string is a `TypeError`.

Use `isScancodeDown` for controls that must sit in the same place on every
keyboard (W A S D):

```js
import { isScancodeDown } from "qjsfx/input";

const player = { x: 400, y: 300 };

export function update(dt) {
    // Z Q S D on a French keyboard, W A S D on a QWERTY one
    if (isScancodeDown("w", "up")) {
        player.y -= 100 * dt;
    }

    if (isScancodeDown("s", "down")) {
        player.y += 100 * dt;
    }

    if (isScancodeDown("a", "left")) {
        player.x -= 100 * dt;
    }

    if (isScancodeDown("d", "right")) {
        player.x += 100 * dt;
    }
}
```

The demos take the other road: they check by layout and accept the keys of
both layouts, for example `isKeyDown("left", "a", "q")`.

### Key names

The names are SDL's key names in lower case. Names used in the demos and the
standard library:

- letters and digits: `"a"`, `"z"`, `"1"`... On a French keyboard the number
  row keeps the digit names: the key of `é` is `"2"`.
- `"space"`, `"return"`, `"escape"`, `"tab"`, `"backspace"`, `"delete"`
- `"left"`, `"right"`, `"up"`, `"down"`, `"home"`, `"end"`
- `"left shift"`, `"right shift"`, `"left ctrl"`, `"right ctrl"`
- `"keypad enter"`

To find the name of another key, print what `keypressed` receives:

```js
export function keypressed(key, scancode) {
    console.log(key, scancode);
}
```

`isKeyDown` and `isScancodeDown` follow up to 16 keys held at once.

## The mouse

- `isMouseDown(button)`: `true` while the button is down (1 left, 2 right,
  3 middle).
- `mouseX()`, `mouseY()`: where the mouse is, in pixels from the left and
  from the top of the window.

```js
import { isMouseDown, mouseX, mouseY } from "qjsfx/input";

const trail = [];

export function update(dt) {
    // draws a trail while the left button is held
    if (isMouseDown(1)) {
        trail.push({ x: mouseX(), y: mouseY() });
    }
}
```

### The cursor

`setCursor(name)` sets the mouse cursor shown over the window, by its CSS
name:

| Name | Cursor |
| --- | --- |
| `"default"` | the arrow |
| `"pointer"` | the hand of a link |
| `"text"` | the I-beam |
| `"none"` | hidden (a game that draws its own pointer) |

Any other name is a `TypeError`. The cursor goes back to the default when the
program ends. The user interface of `stdlib/ui` calls `setCursor` itself,
from the `cursor` style of the component under the mouse (see
[ui.md](ui.md)): a program that uses `stdlib/ui` sets the cursor through the
styles rather than by hand.

### Keeping the mouse in the window

`setMouseConfined(true)` keeps the mouse inside the window: it stops at the
edges and its position stays the window's. `setMouseConfined(false)` frees
it. The mouse is let go while the window loses the focus (another window,
Alt+Tab) and kept again when the focus comes back; it is free again when the
program ends.

With `setCursor("none")`, this gives a game a hidden mouse that does not get
lost out of the window. The demo `rebond` confines the mouse while the game
plays and frees it in the menus and the pause:

```js
import { setCursor, setMouseConfined } from "qjsfx/input";

function startPlaying() {
    setCursor("none");
    setMouseConfined(true);
}

function pause() {
    setCursor("default");
    setMouseConfined(false);
}
```

## Text input

Key names are for controls, not for typing text: they are in lower case and
do not give accented letters (the key of `é` on a French keyboard is `"2"`).
To read text, start text input:

- `startTextInput()`: from now, the text typed comes to the exported function
  `textinput(text)`, accents and dead keys resolved (an input method may show
  its window).
- `stopTextInput()`: no more `textinput`.

`keypressed` is still called during text input: use it for the editing keys
(`"backspace"`, `"return"`...), and `textinput` for the characters.

```js
import { startTextInput, stopTextInput } from "qjsfx/input";

let name = "";

export function load() {
    startTextInput();
}

export function textinput(text) {
    name += text;
}

export function keypressed(key) {
    if (key === "backspace") {
        name = name.slice(0, -1);
    }

    if (key === "return") {
        stopTextInput();
        console.log(`Hello, ${name}`);
    }
}
```

The text field of `stdlib/ui` does all this itself (see [ui.md](ui.md)).

## The clipboard

- `getClipboard()`: the text of the system's clipboard, `""` when it is
  empty or holds no text. It returns at once: qjsfx keeps a copy up to date
  when the clipboard changes or the window comes back to the front.
- `setClipboard(text)`: puts `text` in the clipboard; `getClipboard()` gives
  it back at once.

```js
import { isKeyDown, getClipboard, setClipboard } from "qjsfx/input";

let note = "";

export function keypressed(key) {
    const control = isKeyDown("left ctrl", "right ctrl");

    if (control && key === "c") {
        setClipboard(note);
    }

    if (control && key === "v") {
        note += getClipboard();
    }
}
```
