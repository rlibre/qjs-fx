# User interface: stdlib/ui

`stdlib/ui` is a user interface library for menus, options screens, game
HUDs, dialogs and small applications. It works in retained mode: you build a
tree of components once (pages holding boxes holding buttons, sliders,
lists...), the library lays it out like CSS flex boxes, styles it from a theme
of plain objects, and draws the whole tree at each frame with the `g` of
`qjsfx/graphics`. Your program forwards its mouse and keyboard callbacks to
the interface, one line each, and learns from the return value whether the
interface used the event.

This guide explains and shows. The full reference (every class, option and
property) is in the typings VS Code shows for `stdlib/ui` on hover and in
completion.

## Contents

- [Setting it up](#setting-it-up)
  - [A first interface](#a-first-interface)
  - [Forwarding the events](#forwarding-the-events)
  - [Clearing the window](#clearing-the-window)
- [Pages](#pages)
- [Layout](#layout)
  - [Sizes](#sizes)
  - [Boxes](#boxes)
  - [Grow, justify, align](#grow-justify-align)
  - [Gap, padding and wrap](#gap-padding-and-wrap)
  - [Fixed places](#fixed-places)
  - [Grid](#grid)
  - [Changing the tree](#changing-the-tree)
- [Components](#components)
  - [Label](#label)
  - [Button](#button)
  - [Checkbox and Switch](#checkbox-and-switch)
  - [Slider](#slider)
  - [Knob](#knob)
  - [List](#list)
  - [TextField](#textfield)
  - [Dropdown](#dropdown)
  - [Tabs](#tabs)
  - [ScrollView](#scrollview)
  - [Canvas](#canvas)
  - [ImageView](#imageview)
  - [Gauge](#gauge)
- [Focus and keyboard](#focus-and-keyboard)
- [Layers](#layers)
  - [Context menus](#context-menus)
  - [Dialogs](#dialogs)
  - [Your own layers](#your-own-layers)
- [Tooltips](#tooltips)
- [Styles and themes](#styles-and-themes)
  - [The style option](#the-style-option)
  - [Style properties](#style-properties)
  - [States](#states)
  - [Inheritance](#inheritance)
  - [Gradients](#gradients)
  - [Overflow](#overflow)
  - [The mouse cursor](#the-mouse-cursor)
  - [Themes](#themes)
- [Display scale](#display-scale)
- [A HUD and menus over a game](#a-hud-and-menus-over-a-game)
- [Writing your own component](#writing-your-own-component)

## Setting it up

### A first interface

Create one `Ui` in `load()`, give it a page with `show()`, draw it in
`draw(g)` and forward the input callbacks to it:

```js
import { newFont } from "qjsfx/graphics";
import { Ui, Page, VBox, Label, Slider, Button } from "stdlib/ui";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };

let ui;
let volume = 0.5;

export function load() {
    ui = new Ui({ font: newFont(regularFile, 18), titleFont: newFont(boldFile, 22) });

    const volumeLabel = new Label({ text: "Volume 50 %" });
    ui.show(new Page({
        justify: "center",
        children: [
            new VBox({
                width: 300,
                children: [
                    volumeLabel,
                    new Slider({
                        value: volume,
                        onChange: value => {
                            volume = value;
                            volumeLabel.text = `Volume ${Math.round(value * 100)} %`;
                        },
                    }),
                    new Button({ text: "Play", onClick: () => console.log("play") }),
                ],
            }),
        ],
    }));
}

export function draw(g) {
    const [red, green, blue] = ui.background ?? [0, 0, 0];
    g.clear(red, green, blue);
    ui.draw(g);
}

export function mousepressed(x, y, button) { ui.mousepressed(x, y, button); }
export function mousereleased(x, y, button) { ui.mousereleased(x, y, button); }
export function mousemoved(x, y) { ui.mousemoved(x, y); }
export function wheelmoved(dx, dy) { ui.wheelmoved(dx, dy); }
export function keypressed(key, scancode, repeat) { ui.keypressed(key, scancode, repeat); }
export function textinput(text) { ui.textinput(text); }
```

The options of `new Ui(options)`, all optional:

| Option | Meaning |
| --- | --- |
| `font` | The `Font` of every text, unless a style gives another. `stdlib/ui` has no font of its own: without one, no text is drawn. |
| `titleFont` | The font of the dialogs' titles. Default: `font`. |
| `theme` | The theme. Default: `defaultTheme` (the dark one). |

Fonts come from `newFont(bytes, size)` of `qjsfx/graphics`, the file imported
as bytes (see [graphics.md](graphics.md) and [project.md](project.md)). The
callbacks themselves are described in [program.md](program.md) and
[input.md](input.md).

`ui.draw(g)` lays the page out when needed (the tree changed, or the window's
size did), draws it, then the layers over it (menus, dialogs), then the
tooltip, and sets the mouse cursor. It draws nothing while no page is shown.
Call it last in `draw(g)` so that the interface lies over what the game drew.

### Forwarding the events

Each input method of `Ui` returns `true` when the interface used the event.
Act on an event in the game only when it returns `false`:

```js
export function mousepressed(x, y, button) {
    const used = ui.mousepressed(x, y, button);
    if (!used && button === 2) {
        ui.popupMenu(x, y, [{ text: "Back to the menu", onClick: () => ui.show(menuPage()) }]);
    }
}

export function keypressed(key, scancode, repeat) {
    const used = ui.keypressed(key, scancode, repeat);
    if (!used && key === "escape") {
        ui.show(menuPage());
    }
}
```

| Method | Returns `true` when |
| --- | --- |
| `mousepressed(x, y, button)` | the press is on a component that takes the mouse, inside a layer, or under a modal layer; or it closed a menu or a dropdown's list by pressing outside it |
| `mousereleased(x, y, button)` | the left button is released after it pressed a component |
| `mousemoved(x, y)` | the mouse is over a component that takes the mouse, a component is being dragged, or a modal layer is open |
| `wheelmoved(dx, dy)` | the component under the mouse (or one of its parents) scrolled, or a modal layer is open |
| `keypressed(key, scancode, repeat)` | the key was Escape with a layer open, Tab, a key the focused component used, any key while a text field has the focus, or any key under a modal layer |
| `textinput(text)` | a text field has the focus and took the text |

Only the left button (1) presses components. Another button over a component
does nothing to it, but `mousepressed` still returns `true` so that the game
does not act through the interface. Tab is always used by the interface: it
moves the focus.

The mouse coordinates are the window's, as the program receives them: pass
them unchanged (see [Display scale](#display-scale)).

### Clearing the window

The interface does not paint the window's background, so that a game can
draw its scene under a HUD. The theme gives the background color of the
window, read by `ui.background` (`[red, green, blue, alpha]`, or `null` when
the theme gives none); a program without a scene of its own clears with it,
as in the first example. It follows the theme: switching to the light theme
gives a light background.

## Pages

A `Page` is a column that fills the window. The `Ui` keeps a stack of them:

| Method | Effect |
| --- | --- |
| `ui.show(page)` | Shows `page` alone (the stack is emptied). |
| `ui.push(page)` | Shows `page` over the one shown; `pop()` comes back. |
| `ui.pop()` | Back to the page under the one shown; nothing when it is the last. |
| `ui.page` | The page shown, or `null`. |

Leaving a page (by `show`, `push` or `pop`) closes its layers (menus,
dialogs) and drops its focus. A page is an ordinary component: build it once
and keep it, or build a new one each time it is shown. The demos write a
function per page:

```js
function optionsPage() {
    return new Page({
        justify: "center",
        children: [
            new Label({ text: "Options", style: { font: titleFont } }),
            new Switch({ text: "Music", checked: settings.music, onChange: on => { settings.music = on; } }),
            new Button({ text: "Back", onClick: () => ui.pop() }),
        ],
    });
}

// in the menu
new Button({ text: "Options", onClick: () => ui.push(optionsPage()) });
```

## Layout

### Sizes

Every component wants a size: its `width` and `height` options when given,
else what its content needs (a label its text plus its padding, a button its
text plus its padding, a box the sum of its children...). Some components
have a default size: a `Slider` 160 x 24, a `List` 200 wide and 6 lines
high, a `TextField` and a `Dropdown` one line high (a `TextField` 200 wide,
a `Dropdown` as wide as its widest item), a `ScrollView` 300 x 200, a
`Canvas` 200 x 150, a `Gauge` bar 200 long and a dial 120 x 120.

The box it is in then decides where it goes and may give it more (`grow`,
`align: "stretch"`). After the layout, `component.bounds` holds its place:
`{ x, y, width, height }` in the interface's pixels.

### Boxes

| Class | Places its children |
| --- | --- |
| `VBox` | in a column |
| `HBox` | in a row |
| `Box` | in a row or a column, by its `direction` option (`"row"` or `"column"`, default `"column"`) |
| `Page` | in a column that fills the window, centered across by default |

They take the options of every component plus:

| Option | Values | Default |
| --- | --- | --- |
| `justify` | Along the box: `"start"`, `"center"`, `"end"`, `"between"` | `"start"` |
| `align` | Across the box: `"stretch"`, `"start"`, `"center"`, `"end"` | `"stretch"` (`"center"` for a `Page`) |
| `gap` | Pixels between two children | the style's `gap` |
| `wrap` | `true`: children that do not fit go on a new line | `false` |

### Grow, justify, align

Along the box, each child first gets its wanted size. The space left is then
shared between the children with a `grow` option, in proportion (`grow: 1`
and `grow: 2` take a third and two thirds). When no child grows, `justify`
places them: at the start, in the center, at the end, or spread with the
space between them (`"between"`, none at the ends).

Across the box, `align` places every child; a child's own `alignSelf` option
(`"start"`, `"center"`, `"end"`, `"stretch"`) replaces it for that child.
`"stretch"` gives the child the whole width of a column or height of a row.

```js
// a label, a slider that takes the rest of the row, a button at the end
new HBox({
    align: "center",
    children: [
        new Label({ text: "Volume", width: 120 }),
        new Slider({ value: 0.7, grow: 1 }),
        new Button({ text: "Test" }),
    ],
});

// a column of buttons as wide as the column, its last button on the right
new VBox({
    width: 260,
    children: [
        new Button({ text: "Play" }),
        new Button({ text: "Options" }),
        new Button({ text: "Back", alignSelf: "end" }),
    ],
});
```

An empty box that grows is a spacer: `new VBox({ grow: 1 })` between two
groups of a row pushes the second one to the right end.

A box never shrinks its children along it: children wider than a row go out
of it (see [Overflow](#overflow)). Across, a child is never larger than the
box.

### Gap, padding and wrap

The space between two children is the `gap` option, else the style's `gap`
(the themes give 8 pixels to boxes, 10 to pages). The padding of the box's
style (`paddingX`, `paddingY`) surrounds them; the themes give a page 16
pixels of padding and other boxes none:

```js
new VBox({ gap: 14, style: { paddingX: 16, paddingY: 12 }, children: [/* ... */] });
```

With `wrap: true`, the children that do not fit go on a new line, each line
as high (in a row) as its highest child; `grow` is then ignored.

### Fixed places

A child with an `x` or `y` option is out of the box's flow: it goes at that
place in the box's content area (inside its padding), at its wanted size,
and the other children are laid out as if it were not there.

```js
new Page({
    children: [
        new Label({ text: "v1.2", x: 0, y: 0 }),
        new Button({ text: "Play" }),
    ],
});
```

### Grid

A `Grid` places its children in rows and columns, row by row. Each column is
as wide as its widest child, each row as high as its highest one, and each
child fills the width of its column.

| Option | Meaning | Default |
| --- | --- | --- |
| `columns` | The number of columns | 2 |
| `gap` | Pixels between rows and between columns | the style's `gap` (10 in the themes) |
| `columnGrow` | The share of the width left each column takes, e.g. `[0, 1]` | none |
| `align` | A child's place in its row, top to bottom: `"start"`, `"center"`, `"end"`, `"stretch"` | `"center"` |

A form, its labels on the left and its fields taking the rest of the width:

```js
new Grid({
    columns: 2,
    columnGrow: [0, 1],
    children: [
        new Label({ text: "Name" }), new TextField({ placeholder: "Your name" }),
        new Label({ text: "Country" }), new Dropdown({ items: ["France", "Belgium", "Canada"] }),
        new Label({ text: "" }), new Checkbox({ text: "Receive the news" }),
    ],
});
```

### Changing the tree

The tree can change at any time; the layout is made again before the next
frame:

| Member | Effect |
| --- | --- |
| `add(child, index?)` | Adds a child at the end (or at `index`); returns it. |
| `remove(child)` | Removes a child. |
| `clear()` | Removes every child. |
| `find(id)` | The component with this `id` option among itself and its descendants, or `null`. |
| `visible` | `false`: not drawn and takes no room. |
| `enabled` | `false`: shown disabled and takes no input (nor do its children). |
| `invalidate()` | Asks for a new layout (for a component of your own whose size changed). |

Setting the `text` of a label or a button also lays the page out again. A HUD
that updates its labels at each frame should set a text only when it
changed:

```js
const text = `Score  ${game.score}`;
if (scoreLabel.text !== text) {
    scoreLabel.text = text;
}
```

## Components

Every component takes these options:

| Option | Meaning |
| --- | --- |
| `id` | A name to find it with `find(id)`. |
| `x`, `y` | A fixed place in its parent, out of the box's flow. |
| `width`, `height` | A fixed size in pixels; else its content's. |
| `grow` | In a box: its share of the space left (default 0). |
| `alignSelf` | In a box: its own alignment across, over the box's `align`. |
| `visible` | `false`: not drawn, out of the layout. |
| `enabled` | `false`: shown disabled, takes no input. |
| `style` | Its style, laid over the theme's (see [Styles and themes](#styles-and-themes)). |
| `tooltip` | A text shown near the mouse when it rests on the component. |
| `children` | Its children. |

The callbacks receive the component last, so that one function can serve
several of them. Setting a value from the program (`checked`, `value`,
`selected`, `text`) does not call the component's `onChange` or `onSelect`.

### Label

A line of text: `new Label({ text })`. Its `text` property can be changed at
any time. A label takes no input, unless it has a tooltip.

```js
new Label({ text: "Options", style: { font: titleFont } });
```

### Button

A button with its text centered. `onClick(button)` is called when it is
clicked (pressed and released over it), or when Enter or Space is pressed
while it has the focus.

```js
new Button({ text: "Remove", enabled: false, onClick: () => removeSelected() });
```

### Checkbox and Switch

A box to check, or a switch on or off, each followed by its text. Options:
`text`, `checked`, `onChange(checked, component)`, called when the mouse or
Enter / Space toggles it. The property `checked` reads and sets the state.

```js
new Checkbox({ text: "Full screen", checked: settings.fullscreen,
               onChange: checked => { settings.fullscreen = checked; } });
new Switch({ text: "Music", checked: settings.music,
             onChange: checked => { settings.music = checked; } });
```

### Slider

A value from `min` to `max` (default 0 and 1), dragged with the mouse, or
moved by the arrows while it has the focus (Left / Down and Right / Up by a
`step`, or by a hundredth of the range without step), Home and End. With a
`step`, the value is rounded to the nearest step from `min`. Options:
`min`, `max`, `step`, `value`, `onChange(value, slider)`.

```js
new Slider({ min: 0, max: 10, step: 1, value: settings.level, grow: 1,
             onChange: value => { settings.level = value; } });
```

### Knob

A value from `min` to `max` turned as the knob of an audio device: an arc of
270 degrees open at the bottom, filled up to the value in the accent, a round
body in its middle with a mark that points at the value. Its default size is
48 x 48 (`size`: the side of the dial).

- A vertical drag turns it: up for more, the whole range over 200 pixels.
  With Shift held, ten times slower, for a fine setting (pressing or letting
  go of Shift during the drag goes on from where the value is).
- A notch of the wheel, or an arrow while it has the focus, moves it by a
  `step` (a hundredth of the range without step); Page Up / Page Down by ten
  steps; Home and End to the ends.
- A double click gives back `defaultValue` (default: the `value` it was made
  with).

Options: `min`, `max`, `step`, `value`, `defaultValue`, `size`, `format`
(`(value) => text`: the text written under it; without it, no text),
`onChange(value, knob)`. Its style: `track`, `accent`, `mark` (the mark),
`background` and `borderColor` (the body), `thickness` (the arc's band,
default a twelfth of its size).

```js
new Knob({ min: 60, max: 200, step: 1, value: 120, size: 64,
           format: value => `${value} BPM`,
           onChange: value => { sequencer.tempo = value; } });
```

### List

Lines of text, one of them selected, that scroll. Options: `items` (strings),
`selected` (an index, -1 for none, the default), `onSelect(index, item,
list)`, `onActivate(index, item, list)`.

- A press selects the line under it at once; Enter calls `onActivate`.
- Up, Down, Page Up, Page Down, Home and End move the selection while it has
  the focus.
- The wheel scrolls it, and so does a drag: released while moving, the list
  goes on and slows down; a press stops it.
- Its scroll bar is only an indicator, seen while it scrolls, then faded out;
  it cannot be grabbed.

The properties `items` and `selected` can be set at any time; setting
`selected` scrolls the line into view, and setting fewer `items` keeps the
selection within them.

```js
const tasks = ["Write the menu", "Test with the keyboard"];
const list = new List({ items: tasks, grow: 1, alignSelf: "stretch",
                        onSelect: index => { removeButton.enabled = index >= 0; } });

// later
tasks.push("Add gradients");
list.items = tasks;
list.selected = tasks.length - 1;
```

Its lines are not components, but the theme styles them as such under the
entry `"ListRow"`, by the states `hover` (the line under the mouse),
`selected` and `disabled`.

### TextField

A field of one line of text. While it has the focus, the text typed comes to
it: the interface starts and stops `qjsfx/input`'s text input itself, as
long as you forward `textinput` and `keypressed`.

Options: `text`, `placeholder` (shown dim while it is empty), `maxLength` (in
characters), `onChange(text, field)` (each change made by the user),
`onSubmit(text, field)` (Enter). Members: `text`, `placeholder`,
`selectedText` (read only) and `select(start, end)` (selects characters
`start` to `end`, the caret at `end`).

Editing works as in any text field:

- Backspace and Delete (with Ctrl: a word), Left and Right (with Ctrl: word
  by word), Home and End; with Shift they select.
- The mouse places the caret, a drag selects, Shift+click selects from the
  caret, a double click selects a word.
- Ctrl+A selects everything; Ctrl+C, Ctrl+X and Ctrl+V copy, cut and paste
  with the system's clipboard (line ends pasted as spaces).

```js
const field = new TextField({ id: "name", placeholder: "Your name", maxLength: 14,
                              onSubmit: text => saveScore(text.trim() || "Anonymous") });
```

To give it the focus once its page is shown, as the demos do on their "game
over" page:

```js
ui.show(gameOverPage(score));
ui.setFocus(ui.page.find("name"));
```

While a text field has the focus, `keypressed` returns `true` for every key,
so that the game does not act on what is typed.

### Dropdown

A value chosen among items. It shows the item chosen (or its `placeholder`,
dim, while none is); a click, Enter, Space, or Down while nothing is chosen
opens its list under it (over it when there is no room below, 8 lines at
most before it scrolls). A click or Enter in the list chooses; Escape or a
press elsewhere closes it. While closed, Up and Down choose the previous and
next item.

Options: `items`, `selected` (-1 for none, the default), `placeholder`,
`onSelect(index, item, dropdown)`. Members: `items`, `selected`,
`placeholder`, `open()`, `close()`.

```js
new Dropdown({
    items: ["Slow", "Normal", "Fast"],
    selected: settings.speed,
    onSelect: index => { settings.speed = index; },
});
```

### Tabs

A row of tabs over the content of the one chosen; the contents of the others
are hidden. Options: `tabs` (`[{ title, content }]`, `content` a component),
`selected` (default 0), `gap`, `onChange(index, tabs)`. The property
`selected` reads and sets the tab shown. The left and right arrows on a tab
choose the one beside it.

```js
new Tabs({
    grow: 1,
    tabs: [
        { title: "Form", content: formTab() },
        { title: "Scrolling", content: scrollTab() },
    ],
    onChange: index => console.log(`tab ${index}`),
});
```

The content of each tab grows to fill the space under the tabs.

### ScrollView

One child larger than its place, scrolled. Give it with the `content` option
(or as its only child). The content is laid out at its wanted size, at least
the view's.

- The wheel scrolls it; it scrolls across with a wheel that turns sideways
  (`dx`), or with an up-and-down wheel while Shift is held.
- A drag scrolls it, with inertia, even when it starts on a button in it: once
  the mouse has moved more than 4 pixels, the view takes the press from the
  button, which then gets no click, and the focus goes back where it was. A
  slider, a text field, a list, a nested view, or a canvas with `onDrag` keep
  their drag.
- When a component in it gets the keyboard focus, the view scrolls to show
  it.
- Its scroll bars are indicators only, as on a phone: seen while the content
  moves (and briefly when the page is shown), then faded out.

Members: `content`, `scrollX` and `scrollY` (read only), and `scrollTo(x,
y)`, which keeps the scroll within the content and returns `true` when it
moved.

```js
const lines = Array.from({ length: 30 }, (_, i) => new HBox({
    align: "center",
    children: [
        new Label({ text: `Line ${i + 1}`, grow: 1 }),
        new Button({ text: "Action", onClick: () => console.log(`Action ${i + 1}`) }),
    ],
}));
new ScrollView({ grow: 1, content: new VBox({ style: { paddingX: 16, paddingY: 12 }, children: lines }) });
```

### Canvas

A place the program draws itself: a chart, an oscilloscope, a preview. At
each frame, `onDraw(g, width, height, canvas)` draws with `g`, its origin at
the canvas's top left (inside its padding), and what it draws is cut to the
canvas. The mouse comes in the same coordinates:

| Option | Called |
| --- | --- |
| `onDraw(g, width, height, canvas)` | at each frame |
| `onPress(x, y, canvas)` | when the left button goes down on it |
| `onDrag(x, y, canvas)` | when the mouse moves while it is pressed |
| `onRelease(x, y, canvas)` | when the button goes up |
| `onHover(x, y, canvas)` | when the mouse moves over it |
| `onWheel(dx, dy, canvas)` | on the wheel; return `true` when used |
| `onKey(key, canvas)` | on a key while it has the focus; return `true` when used |
| `focusable` | `true`: it takes the keyboard (Tab stops on it). Default `false`. |

A canvas takes the mouse only when it has one of the mouse callbacks (or is
focusable). 3D drawing (`g.model`) does not go in a canvas.

```js
import { Canvas } from "stdlib/ui";

let frequency = 2;

const wave = new Canvas({
    grow: 1,
    alignSelf: "stretch",
    onDraw: (g, width, height) => {
        g.color(0.3, 0.8, 0.5);
        let previousY = height / 2;
        for (let x = 1; x < width; x++) {
            const y = height / 2 - Math.sin(x / width * frequency * 2 * Math.PI) * height / 3;
            g.line(x - 1, previousY, x, y, 2);
            previousY = y;
        }
    },
    onWheel: (dx, dy) => {
        frequency = Math.max(1, frequency + Math.sign(dy));
        return true;
    },
});
```

### ImageView

An image of `qjsfx/graphics`: `new ImageView({ image })`. It wants the size
of the image; given another size, it scales the image to fit without
distortion, centered. Its `image` property can be changed.

```js
import { newImage } from "qjsfx/graphics";
import { ImageView } from "stdlib/ui";
import logoFile from "./images/logo.png" with { type: "bytes" };

const logo = new ImageView({ image: newImage(logoFile), height: 96 });
```

### Gauge

A value shown, never set by the user, like HTML's `<meter>`: a bar
(horizontal or vertical, filled from its start: the left, or the bottom) or a
dial (an arc of 270 degrees open at the bottom, filled clockwise).

| Option | Meaning | Default |
| --- | --- | --- |
| `kind` | `"bar"` or `"dial"` | `"bar"` |
| `orientation` | A bar's: `"horizontal"` or `"vertical"` | `"horizontal"` |
| `min`, `max` | The range | 0 and 1 |
| `value` | The value shown, kept within the range | `min` |
| `low`, `high` | The top of the low region, the bottom of the high one | `min`, `max` |
| `optimum` | The best value: says which region is good | the middle |
| `text` | Written in its middle (`""`: none) | `""` |

Another `kind` or `orientation` throws a `TypeError`. The bounds are kept
within each other as HTML does (`max` at least `min`, `high` at least `low`,
all within the range). `value` and `text` can be set at any time; `kind`,
`orientation`, `min`, `max`, `low`, `high` and `optimum` are read only.

Its fill takes the color of the region the value is in, by HTML's rules: the
style's `accent` (green in the themes) in the optimum region, `warning`
(yellow) in a region next to it, `danger` (red) in the far one. With the
style property `fill: "gradient"`, the fill is instead a gradient of those
colors spread over the whole track, so the part filled shows the colors up
to the value.

```js
// a life gauge: high is good, low is bad
const life = new Gauge({ kind: "dial", value: 0.4, low: 0.25, high: 0.6, optimum: 1, text: "Life",
                         style: { fill: "gradient" } });

// a combo bar of a HUD, thicker than the theme's
const combo = new Gauge({ max: 12, low: 3, high: 7, optimum: 12, width: 200, text: "Combo",
                          style: { fill: "gradient", thickness: 22 } });

// at each frame
life.value = player.life;
```

The style properties of a gauge: `track` (the empty part), `accent`,
`warning`, `danger`, `fill`, `thickness` (of the bar or the arc), `radius` (a
bar's corners). A bar with a text is at least as thick as the text.

## Focus and keyboard

One component at a time has the keyboard focus. The components that take it
are the buttons, checkboxes, switches, sliders, lists, text fields,
dropdowns, tabs, menu items, and the canvases made `focusable`.

- Tab and Shift+Tab move the focus to the next or previous one, in the order
  of the tree, skipping the hidden and disabled ones, and going round. With a
  layer open, the focus stays within the layer on top.
- A press on a component that takes the keyboard gives it the focus; a press
  on nothing drops the focus (unless a layer is open).
- The theme shows the focused component with an outline (the `focus` state).
- The keys go to the focused component: Enter (`"return"` or `"keypad
  enter"`) or Space presses a button or toggles a box, the arrows move a
  slider, a list or the tabs, a text field takes the text typed.
- Escape closes the layer on top (a menu, a dialog, a dropdown's list). With
  no layer open, the interface leaves Escape to the game, unless a text field
  has the focus (it takes every key).

From the program:

| Member | Effect |
| --- | --- |
| `ui.focused` | The component with the focus, or `null`. |
| `ui.setFocus(component)` | Gives it the focus (`null`: none); the views that scroll around it show it. |
| `ui.moveFocus(backwards)` | To the next component that takes the keyboard (the previous one with `true`). |

A game that uses keys of its own reads them before the interface while it
plays, and gives the others to the interface (from `demos/rebond`):

```js
export function keypressed(key, scancode, repeat) {
    // in a game: Space launches, Escape pauses
    if (mode === "playing" && key === "space") {
        game.launch();
        return;
    }

    if (mode === "playing" && key === "escape") {
        pause();
        return;
    }

    // else the interface; Escape on a page of the menu goes back to it
    const used = ui.keypressed(key, scancode, repeat);
    if (!used && key === "escape" && mode === "menu") {
        ui.show(menuPage());
    }
}
```

## Layers

Layers lie over the page: a dropdown's list, a context menu, a dialog. The
one on top gets the mouse and the keys first.

- A light layer (a menu, a dropdown's list) closes when the mouse presses
  outside it; that press goes no further.
- A modal layer (a dialog) shades the page and blocks it: the page gets
  neither the mouse nor the keys until the dialog closes.
- Escape closes the layer on top.
- When a layer closes, the focus goes back where it was when it opened.

### Context menus

`ui.popupMenu(x, y, items)` opens a menu at the window point (x, y), as
`mousepressed` receives it, moved to stay in the window. Each item is `{
text, onClick, enabled }`; a click on an item (or Enter on it) closes the
menu, then calls its `onClick`. Up and Down move between the items; a
disabled item is shown dim and skipped. It returns the menu's layer.

```js
export function mousepressed(x, y, button) {
    const used = ui.mousepressed(x, y, button);
    if (!used && button === 2) {
        ui.popupMenu(x, y, [
            { text: "Menu", onClick: () => ui.show(menu) },
            { text: "Disabled", enabled: false },
            { text: "Quit", onClick: askToQuit },
        ]);
    }
}
```

### Dialogs

`ui.dialog(options)` opens a modal dialog centered in the window: its title
(in the `titleFont` of the `Ui`), its content, its buttons on the right. The
focus goes to the last button.

| Option | Meaning |
| --- | --- |
| `title` | Its title. |
| `content` | A text, or any component (a form...). |
| `buttons` | `[{ text, onClick }]`; default: one "OK" button. A click calls `onClick`, then closes the dialog unless `onClick` returns `false`. |
| `onCancel` | Called when Escape closes it. |
| `width` | A fixed width; else its content's. Either way, at least the style's `minWidth` (320 in the themes) and at most the window's less a margin. |

```js
ui.dialog({
    title: "Pause",
    content: "The game is waiting.",
    buttons: [
        { text: "Menu", onClick: backToMenu },
        { text: "Resume", onClick: resume },
    ],
    onCancel: resume,
});
```

A button whose `onClick` returns `false` keeps the dialog open, to check what
was entered:

```js
const name = new TextField({ placeholder: "Name" });
ui.dialog({
    title: "New player",
    content: name,
    buttons: [
        { text: "Cancel" },
        { text: "Create", onClick: () => {
            if (name.text.trim() === "") {
                return false;
            }
            createPlayer(name.text.trim());
        } },
    ],
});
```

`ui.confirm(message, options)` asks a question with two answers. Options:
`title`, `yes` and `no` (the buttons' texts, default `"Oui"` and `"Non"`:
give your own), `onYes`, `onNo`. Escape answers no.

```js
ui.confirm("Quit the game?", { title: "Quit", yes: "Yes", no: "No", onYes: () => quit() });
```

`dialog`, `confirm` and `popupMenu` return their layer; `ui.closeLayer(layer)`
closes it from the program.

### Your own layers

`ui.openLayer(options)` puts any component over the page:

| Option | Meaning |
| --- | --- |
| `root` | The component shown. |
| `place(width, height)` | Returns `{ x, y, width, height }`, where the root goes, from the window's size in the interface's pixels; asked again at each layout. |
| `modal` | `true`: shades and blocks what is under it. |
| `dismissable` | `true`: closes when the mouse presses outside it. |
| `focus` | The component that gets the keyboard. |
| `onClose` | Called when it closes, whatever closed it. |
| `onCancel` | Called when Escape closes it. |

It returns the layer (`{ root, modal }`); `ui.closeLayer(layer)` closes it and
the layers over it.

```js
const closeButton = new Button({ text: "Close", alignSelf: "end", onClick: () => ui.closeLayer(layer) });
const panel = new VBox({
    style: { background: [0.1, 0.1, 0.14, 0.95], radius: 8, paddingX: 16, paddingY: 12 },
    children: [
        new Label({ text: "Notifications" }),
        new Label({ text: "Nothing new." }),
        closeButton,
    ],
});

const layer = ui.openLayer({
    root: panel,
    dismissable: true,
    focus: closeButton,
    place: (width, height) => ({ x: width - 260, y: 20, width: 240, height: 140 }),
});
```

## Tooltips

The `tooltip` option of any component is a text shown near the mouse once it
has rested 600 ms on the component (not while a button is held, nor on a
disabled component). It is kept in the window and styled by the theme's
entry `"Tooltip"`.

```js
new Button({ text: "Play", onClick: startGame, tooltip: "Mouse or arrows; click or Space to launch" });
```

A component with a tooltip takes the mouse, even a label: the hover state
applies to it, and `mousepressed` returns `true` over it.

## Styles and themes

### The style option

A component's look comes from the theme, then from its own `style` option
laid over it. A style is a plain object of properties, plus objects by state:

```js
new Button({
    text: "Danger",
    style: {
        background: [0.8, 0.2, 0.2, 1],
        radius: 0,
        hover: { background: [0.9, 0.3, 0.3, 1] },
        active: { background: [0.6, 0.15, 0.15, 1] },
    },
});
```

Colors are arrays `[red, green, blue]` or `[red, green, blue, alpha]`, each
0 to 1. The theme's states lie over your plain properties: a button given only
`background` takes the theme's hover color under the mouse. To keep a color
in a state, give it in that state too, as above.

`component.resolvedStyle()` returns the style in force: the theme's, the own
style, the states and the inherited properties resolved into one plain
object.

### Style properties

| Property | Meaning |
| --- | --- |
| `background` | The background: a color, a [gradient](#gradients), or `null` (none). |
| `borderColor` | The border: a color, a gradient, or `null`. |
| `borderWidth` | Its width in pixels. Keep it the same in every state: the content is inside it. |
| `outlineColor` | A ring just outside the component (the focus, as CSS's `outline`): it changes nothing of its size. `null`: none. |
| `outlineWidth` | The width of the outline in pixels. |
| `radius` | The radius of the corners in pixels. |
| `paddingX`, `paddingY` | The space inside, left and right, top and bottom, in pixels. |
| `textColor` | The color of the text. Inherited. |
| `font` | The `Font` of the text. Inherited. |
| `cursor` | The mouse cursor over it: `"default"`, `"pointer"`, `"text"`, `"none"`. Inherited. |
| `accent` | What shows a value: a slider's fill, a checked box, a switch on, the bar under the chosen tab, a text field's selection and caret, a gauge in its optimum region. |
| `track` | The rail of a slider or a switch, a gauge's empty part, the scroll indicator of a list or a view, the placeholder of a text field or a dropdown. |
| `thumb` | The knob of a slider or a switch (the web's "thumb"). A slider's `borderColor` is a ring around it. |
| `mark` | The mark of a `Knob`, that points at its value. |
| `gap` | Between the children of a box or a grid; between the mark and the text of a checkbox or a switch. |
| `warning`, `danger` | A gauge's colors next to and far from its optimum region. |
| `thickness` | A gauge's bar or arc, a knob's arc, in pixels. |
| `fill` | A gauge's fill: `"zone"` (default) or `"gradient"`. |
| `overflow` | `"visible"` (default) or `"hidden"`: see [Overflow](#overflow). |
| `minWidth` | The least width of a dialog, in pixels. |

### States

A style object may hold one object per state. `base` always applies, then
each state the component is in, in this order, each over the previous one:

| State | When |
| --- | --- |
| `hover` | The mouse is over it. |
| `active` | It is pressed. |
| `checked` | A checkbox or a switch that is on; the tab shown. |
| `selected` | A line of a list that is selected. |
| `focus` | It has the keyboard focus. |
| `disabled` | It is not enabled. |

The plain properties of a component's own style act as its `base`.

### Inheritance

As in CSS, `font`, `textColor` and `cursor` are inherited: a component whose
theme entry and own style do not set them takes its parent's. No other
property is inherited. The root of every page and layer is the theme's entry
`"Ui"`, with the `font` given to `new Ui()` over its font.

```js
// the labels of this box are orange
new VBox({
    style: { textColor: [1, 0.5, 0, 1] },
    children: [new Label({ text: "Warning" }), new Label({ text: "Low battery" })],
});
```

The components that paint their own background set their own text color in
the theme (buttons, text fields, lists, dropdowns, menus, dialogs, tooltips),
as a browser does for its form fields; labels, checkboxes, switches and boxes
inherit. To make one follow its parent anyway, give it the value
`"inherit"`, accepted by `font`, `textColor` and `cursor` only (another
property set to `"inherit"` throws a `TypeError`):

```js
new Button({ text: "Follows", style: { textColor: "inherit" } });
```

### Gradients

`background` and `borderColor` also take a gradient, spread over what they
paint:

```js
new Button({
    text: "Gradient",
    style: {
        background: { gradient: "vertical", stops: [[0, [0.35, 0.6, 1]], [1, [0.15, 0.3, 0.7]]] },
    },
});
```

`gradient` is `"horizontal"` (left to right, the default) or `"vertical"`
(top to bottom); `stops` is a list of `[offset, color]`, offsets from 0 to 1.
Where there is no rectangle to spread it over (a text, the mark of a
checkbox), the color of its first stop is used.

### Overflow

By default (`overflow: "visible"`), what a component draws may go out of it,
and its children may stick out of it and are still clicked there. With
`overflow: "hidden"`, its content, its text and its children are cut to its
bounds less its border, as in CSS. The property is not inherited. A text
field, a list, a scroll view, a canvas and a dropdown's value always cut
their content.

```js
// a fixed-width box whose long text is cut
new HBox({
    width: 180,
    style: { overflow: "hidden", paddingX: 6 },
    children: [new Label({ text: "A text far too long for its box" })],
});
```

### The mouse cursor

The `cursor` property sets the mouse cursor, with CSS's names: `"default"`
(the arrow), `"pointer"` (the hand), `"text"` (the I-beam), `"none"`
(hidden). The themes give the hand to what is clicked, the I-beam to text
fields, and the arrow to disabled components. The cursor shown is the one of
the component pressed, else of the component under the mouse, else of the
page (or the layer on top) when the mouse is over nothing that takes it.

A game's HUD page hides the mouse over the game, while its buttons and
dialogs still show it:

```js
new Page({ align: "stretch", style: { paddingX: 20, paddingY: 14, cursor: "none" }, children: [hudRow] });
```

### Themes

`stdlib/ui` exports two themes with the same shapes and sizes: `darkTheme`
and `lightTheme`. `defaultTheme` is the dark one. Both are painted with one
family of blues, from #021024 (the darkest) through #052659, #5483B3 and
#7DA0CA to #C1E8FF (the lightest): the dark theme lays the light ones over
the dark ones, the light theme the other way round. The buttons, a list's
line selected and a menu item hovered take #3E6C9C, a little darker than
the accent #5483B3, so that their white text reads well. Give a theme to `new Ui({
theme })`, or change it at any time: every style is resolved again from the
next frame.

```js
import { darkTheme, lightTheme } from "stdlib/ui";

new Switch({
    text: "Light theme",
    checked: ui.theme === lightTheme,
    onChange: checked => { ui.theme = checked ? lightTheme : darkTheme; },
});
```

Styles that read the theme's colors themselves (a panel whose background is
made from `ui.background`) must be built again after a change: the demos show
their options page again.

A theme is a plain object: one entry per kind of component, each a style by
state. Make yours from an existing one:

```js
import { defaultTheme } from "stdlib/ui";

const squareTheme = {
    ...defaultTheme,
    Button: {
        ...defaultTheme.Button,
        base: { ...defaultTheme.Button.base, radius: 0, paddingX: 24 },
    },
};

ui.theme = squareTheme;
```

Spreading `defaultTheme.Button` keeps its states (`hover`, `active`,
`focus`, `disabled`): an entry replaced whole loses them.

A component takes the entries of its kinds, the most general first: every
component `"Component"`, then for instance `"Box"` then `"VBox"`. The entries
the themes fill:

| Entry | Styles |
| --- | --- |
| `Ui` | The root: the default `textColor` and `cursor`, and the window's `background` (`ui.background`). |
| `Component` | Every component. |
| `Box`, `Page` | The boxes, the pages (`VBox` and `HBox` may be added). |
| `Label`, `Button`, `Checkbox`, `Switch`, `Slider`, `Knob`, `TextField`, `ImageView`, `Canvas`, `Gauge` | Those components. |
| `List`, `ListRow` | A list, and its lines (states `hover`, `selected`, `disabled`). |
| `Dropdown`, `PopupList`, `PopupListRow` | A dropdown, its open list, and the lines of that list (over `ListRow`). |
| `Menu`, `MenuItem` | A context menu and its items. |
| `Dialog` | A dialog's box. |
| `Tooltip` | The tooltips. |
| `Tabs`, `Tab` | A `Tabs` and each of its tabs. |
| `ScrollView` | A scroll view (its `track`: the indicators' color). |
| `Grid` | A grid. |

## Display scale

The interface works in its own pixels: the window's over the screen's display
scale, `g.devicePixelRatio` (1.5 on a screen set to 150 %), read at each
frame. It draws scaled by that ratio, so its components keep the same size on
every screen and their text stays sharp. A window of 900 x 620 pixels on a
screen at 150 % holds an interface of 600 x 413.

- Sizes, `bounds`, styles, layouts and a canvas's drawing are in the
  interface's pixels.
- The mouse methods (`mousepressed`, `mousereleased`, `mousemoved`) and
  `popupMenu` take the window's points, as the program receives them.
- `ui.mouseX` and `ui.mouseY` give the mouse in the interface's pixels (the
  last event's), to compare with `bounds`. A program comparing its own window
  coordinates with `bounds` divides them by `g.devicePixelRatio`.

There is no option to set another scale.

## A HUD and menus over a game

The demos (`demos/rebond`, `demos/usine`, `demos/flipper`, `demos/empilo`,
`demos/prisme`, `demos/surface`, `demos/cadence`) show the interface over a
game that keeps running:

- `draw(g)` draws the game, then `ui.draw(g)`: a `Page` has no background, so
  the game shows around the components.
- A menu is a page holding one panel, a `VBox` with a translucent
  background made from `ui.background`.
- The HUD is a page with labels and gauges along the top, its cursor
  `"none"`; it is updated from the game, each text set only when it changed.
- The game acts on the mouse only when the interface did not use it.

Simplified from `demos/rebond/src/main.js`:

```js
function panelPage(width, children) {
    const [red, green, blue] = ui.background ?? [0.1, 0.1, 0.12];
    const panel = { background: [red, green, blue, 0.86], radius: 18, paddingX: 36, paddingY: 28 };
    return new Page({
        justify: "center",
        children: [new VBox({ width, gap: 14, align: "stretch", style: panel, children })],
    });
}

export function draw(g) {
    drawBackground(g);
    game.draw(g);
    ui.draw(g);
}

export function mousemoved(x, y) {
    // the interface first; else the paddle follows the mouse
    const used = ui.mousemoved(x, y);
    if (!used && mode === "playing") {
        game.movePaddleTo(x);
    }
}
```

## Writing your own component

A component of your own extends `Component` and overrides what it needs:

| Member | Role |
| --- | --- |
| `measure()` | Returns `{ width, height }`, the size its content wants, padding included. Used when no fixed size is given. |
| `drawContent(g)` | Draws what it shows, over the background and border its style already drew, within `this.bounds`. |
| `get interactive()` | Returns `true` to take the mouse (else the mouse goes to what is under it). |
| `get focusable()` | Returns `true` to take the keyboard (Tab stops on it). |
| `onPress(x, y)`, `onDrag(x, y)`, `onRelease(x, y)` | The left button goes down on it, the mouse moves while it is pressed, the button goes up. |
| `onClick(x, y)` | Pressed and released over it. |
| `onHover(x, y)` | The mouse moves over it. |
| `onWheel(dx, dy)` | The wheel over it; return `true` when used (else its parent gets it). |
| `onKey(key)` | A key while it has the focus; return `true` when used. |
| `get editable()`, `onInput(text)` | Returns `true` to be editable (as the web's `contentEditable`): the text typed while it has the focus goes to `onInput` (return `true` when used). |
| `get keepsDrag()` | Returns `true` to keep a press that moves (else a ScrollView around it takes the press over after a few pixels). |
| `onFocus()`, `onBlur()` | It gets or loses the focus. |

The coordinates are the interface's pixels, as `bounds`. All of them are
declared on `Component` in the typings, with their defaults (the getters
`false`, the methods doing nothing).

Its background, border and outline come from its style, as for any
component; `resolvedStyle()` gives the style in force, by state, with the
inherited font and text color. `stdlib/ui` exports the helpers its own
components draw with:

| Function | Draws |
| --- | --- |
| `setColor(g, color, rect?)` | Sets `g`'s color from a style's color, or its gradient spread over `rect`. |
| `drawText(g, style, text, left, top, height)` | A line of text in the style's font and color, centered in `height` from `top`. |
| `textSize(style, text)` | Returns the `{ width, height }` of a line of text in the style's font. |
| `drawOutline(g, style, x, y, width, height, radius)` | The style's outline around a rectangle, to draw under the shape it surrounds. |

A color swatch to click, with a text under it:

```js
import { Component, setColor, drawText, textSize } from "stdlib/ui";

const SWATCH_SIZE = 40;

class Swatch extends Component {
    constructor(options = {}) {
        super(options);
        this.color = options.color ?? [1, 1, 1, 1];
        this.name = options.name ?? "";
        this.onPick = options.onPick ?? null;
    }

    // it takes the mouse and the keyboard
    get interactive() {
        return true;
    }

    get focusable() {
        return true;
    }

    measure() {
        const style = this.resolvedStyle();
        const label = textSize(style, this.name);
        const paddingX = style.paddingX ?? 0;
        const paddingY = style.paddingY ?? 0;
        const width = Math.max(SWATCH_SIZE, label.width) + 2 * paddingX;
        const height = SWATCH_SIZE + label.height + 2 * paddingY;
        return { width, height };
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const { x, y, width } = this.bounds;
        const top = y + (style.paddingY ?? 0);
        const label = textSize(style, this.name);

        // the color, then its name under it
        setColor(g, this.color);
        g.rectangle(x + (width - SWATCH_SIZE) / 2, top, SWATCH_SIZE, SWATCH_SIZE, 6);
        drawText(g, style, this.name, x + (width - label.width) / 2, top + SWATCH_SIZE, label.height);
    }

    onClick() {
        this.onPick?.(this.color);
    }

    onKey(key) {
        const picks = key === "return" || key === "space";
        if (picks) {
            this.onPick?.(this.color);
        }

        return picks;
    }
}

const red = new Swatch({
    name: "Red",
    color: [0.9, 0.25, 0.2, 1],
    onPick: color => console.log(color),
    style: {
        paddingX: 8,
        paddingY: 8,
        radius: 8,
        cursor: "pointer",
        hover: { background: [0.5, 0.5, 0.5, 0.2] },
        focus: { outlineColor: [0.55, 0.75, 1, 1], outlineWidth: 2 },
    },
});
```

A component of your own takes the theme's `"Component"` entry, so its look
comes from its `style` option, by state as above. When something changes its
size, call `invalidate()` so that the page is laid out again.
