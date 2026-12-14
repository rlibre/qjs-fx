# The project

A qjsfx project is a folder with a `qjsfx.json` file at its root. This page describes every setting of that file, how a program imports images, fonts, sounds and 3D models, how libraries are made and used, and what the build leaves out of a package.

## qjsfx.json

`qjsfx.json` is a JSON object; comments (`//`, `/* */`) and trailing commas are allowed, as in `jsconfig.json`. Every setting is optional. A setting the tool does not know, or a value of the wrong type, fails the build with a message that names it.

A complete example of a program project:

```json
{
    "name": "orbs",
    "main": "src/main.js",
    "sources": ["src/**/*.js"],
    "exclude": [],
    "output": "build/packages",
    "keep": 10,
    "debugPort": 9339,
    "icon": "icon.png",
    "window": {
        "title": "Orbs",
        "width": 1280,
        "height": 720,
        "resizable": true,
        "fullscreen": false,
        "vsync": true,
        "msaa": 1,
        "lowLatency": false
    },
    "desktop": {
        "rootFolder": "${userAppDataFolder}",
        "permissions": {
            "read": ["${rootFolder}"],
            "write": ["${rootFolder}"]
        }
    },
    "libraries": ["libs/widgets.qjslib"]
}
```

### Settings of a program

| Key | Type | Default | Meaning |
|---|---|---|---|
| `name` | string | the name of the folder | The name of the program: the name of its packages, the default title of its window, the name of its folder of user data. Letters, digits, `.`, `_` and `-` only. |
| `main` | string | `"src/main.js"` | The main module, run at start; its exported functions are those the runner calls (see [the program](program.md)). It must be among the sources. |
| `sources` | array of strings | `["src/**/*.js"]` | Patterns of the files compiled into the package, relative to the project. |
| `exclude` | array of strings | `[]` | Patterns removed from `sources`. |
| `output` | string | `"build/packages"` | The folder, relative to the project, where packages (and libraries) are written. |
| `keep` | number | `10` | How many packages of the project are kept in `output`: the build removes the oldest ones (it always keeps at least one, and never the one it just made). |
| `debugPort` | number | `9339` | The port of the debugger served by `qjsfx debug` (see [tools](tools.md#debugging-in-vs-code)). |
| `icon` | string | none | The icon of the program: a square PNG of 16 to 256 pixels, relative to the project (see [icon](#icon)). Without it, the icon of qjsfx. |
| `window` | object | see below | The window, when the program starts. |
| `desktop` | object | none | The root folder of the program and what it may reach on the computer (see below). |
| `libraries` | array of strings | `[]` | Paths of the `.qjslib` libraries the program may import, relative to the project, besides the standard library. |
| `plugins` | object | `{}` | The plugins the program imports, each with the version it needs: `{ "opencv": "1.0" }` (see [plugins](plugins.md)). They must also be granted in `desktop.permissions.plugins`. |

A library project uses `version` and `modules` instead of `main` and `sources` (see [libraries](#libraries)).

The modules of the program are named by their path in the project (`"src/main.js"`), and a module imports another one by a relative path with its extension:

```js
import { Game } from "./game.js";
```

### icon

The icon of the program, a PNG file in the project. The build checks it (a square of 16 to 256 pixels a side) and puts it into the package. `qjsfx-run` and the executable give it to the window (its title bar and the taskbar); `qjsfx build --executable` also makes it the icon of the executable file, the one the Explorer shows. Give it at 256 x 256: Windows makes the small sizes from it. Without `icon`, the window and the executable show the icon of qjsfx (a "q" and a spark).

```json
{ "name": "orbs", "icon": "images/icon.png" }
```

### window

The settings of the window, applied before the first frame of the program. When `qjsfx-run` runs one program after another, each one gets its own window settings.

| Key | Type | Default | Meaning |
|---|---|---|---|
| `title` | string | the `name` | The title of the window. |
| `width` | number | `1280` | The width of the inside of the window, an integer from 1 to 16384. |
| `height` | number | `720` | The height of the inside of the window, an integer from 1 to 16384. |
| `resizable` | boolean | `true` | Whether the user may resize the window. |
| `fullscreen` | boolean | `false` | `true`: the whole screen, borderless, at the resolution of the screen (the display mode is not changed). |
| `vsync` | boolean | `true` | Wait for the vertical blank of the screen before showing a frame. |
| `msaa` | number | `1` | Samples per pixel: `1` (none) or `4`. With `4` the edges of turned images are smoothed too (rectangles, discs and lines are smoothed either way); it costs GPU time. |
| `lowLatency` | boolean | `false` | `true`: each frame is built at the last moment, with the newest input: one frame less between a key and the screen, but the JavaScript and the drawing of the previous frame no longer overlap. |

`qjsfx-run --no-vsync` and `--no-msaa` override `vsync` and `msaa` for every program (see [tools](tools.md#qjsfx-run)). The size of the window this frame is in `g.width` and `g.height` (see [graphics](graphics.md)).

### desktop

A program reaches nothing on the computer unless it is granted: no file, no environment variable. The `desktop` section gives it a root folder and permissions. It has two keys, `rootFolder` and `permissions`.

**rootFolder** is the folder of the program: its `process.cwd()`, against which the relative paths of `sys/fs` resolve. A root folder alone, without `permissions`, may be read but not written.

**permissions** has up to six kinds. Each is `true` (everything of that kind), `false`, or, except `camera`, a list of strings:

| Kind | Items of the list |
|---|---|
| `read` | folders the program may read |
| `write` | folders the program may write (create, write, rename, delete) |
| `net` | network hosts, as `"host:port"` (e.g. `"api.example.com:443"`) |
| `env` | names of environment variables the program sees in `process.env` |
| `plugins` | names of the plugins the program may import (see [plugins](plugins.md)) |
| `camera` | no list: `true` lets the program list and open the cameras (see [camera](camera.md)) |

A path of `rootFolder`, `read` or `write` is absolute, or starts with one of these variables, followed by `/` or nothing:

| Variable | Value |
|---|---|
| `${executableFolder}` | the folder of the package file (for a game made into one executable, the folder of the executable; for a package sent by `qjsfx run`, the current folder of `qjsfx-run`) |
| `${userAppDataFolder}` | the folder of the user's data for this program: `%APPDATA%/<name>` on Windows, `~/Library/Application Support/<name>` on macOS, `$XDG_DATA_HOME/<name>` or `~/.local/share/<name>` elsewhere |
| `${currentFolder}` | the current folder of the process |
| `${rootFolder}` | the root folder; only in `permissions`, and only when `rootFolder` is set |

The root folder may be replaced when the program is run, by the option `--qjsfx-root-folder=<folder>` of `qjsfx-run`, or else by the environment variable `QJSFX_ROOT_FOLDER`. A root folder at the root of a file system (`/`, `C:/`) is refused. `qjsfx-run` also has options that grant more to every program it runs (`-A`, `-R`, `-W`, `-N`, `-E`: see [tools](tools.md#qjsfx-run)). A refused access throws an error whose message says how to grant it. Files are described in [system](system.md).

The `window` and `desktop` sections are copied into the manifest of the package, and are part of its build id.

## Importing files

A program imports the files it needs (images, fonts, sounds, data, 3D models, shaders) like modules, with an import attribute. The build copies each imported file into the package; a file that no module imports never goes into it.

### As bytes

```js
import shipFile from "./images/ship.png" with { type: "bytes" };
import fontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boomFile from "./sounds/boom.wav" with { type: "bytes" };
```

The default export is a `Uint8Array` over the bytes of the file, as it lies in the package (nothing is copied). It is read-only: never write into it (the runtime does not stop the write). Give it to:

- `newImage()` of `qjsfx/graphics` for a PNG file;
- `newFont()` of `qjsfx/graphics` for a TTF or OTF file;
- `newSound()` of `qjsfx/audio` for a WAV, OGG, MP3 or FLAC file;
- or read it yourself.

### As text

```js
import { newShader } from "qjsfx/graphics";
import waterCode from "./shaders/water.wgsl" with { type: "text" };

let water;

export function load() {
    water = newShader(waterCode);
}
```

The default export is a string: the text of the file, read as UTF-8. The file goes into the package as it is. Any text file can be imported this way (levels, dialogues, data), but it is meant first for the WGSL of shaders (see [Shaders](graphics.md#shaders)).

### As a 3D model

```js
import { newModel } from "qjsfx/graphics";
import roadFile from "./models/road.gltf" with { type: "model" };

let road;

export function load() {
    road = newModel(roadFile);
}
```

A glTF 2.0 file (`.gltf`, with its `.bin` files next to it, or `.glb`) is converted by the build into the format `newModel()` reads: the meshes of its scene and the colors of their materials. Textures, skins and animations are refused by the build, with the reason. See [3D](3d.md).

### Rules

- `type` is the only import attribute, and its value is `"bytes"`, `"model"` or `"text"`; anything else fails the build.
- The path is relative to the importing module (`"./..."` or `"../..."`) and the file must be inside the project.
- A module cannot import the same file two ways, and a module of the program cannot also be imported as bytes.
- `import()` (dynamic import) is refused: every module and file of a program must be known when it is built.

### Typings of imported files

The typings declare the default export of the common extensions: `*.bin`, `*.png`, `*.ttf`, `*.otf`, `*.wav`, `*.ogg`, `*.mp3`, `*.flac` as bytes, `*.gltf` and `*.glb` as models, `*.wgsl` as text. Any other file can be imported too; for VS Code to know its type, declare its extension the same way in a `.d.ts` file of the project:

```ts
declare module "*.txt" {
    const text: string;
    export default text;
}
```

## Libraries

A library is a `.qjslib` file: compiled JavaScript modules (with their sources) and the files they import as bytes. `qjsfx-run` contains no JavaScript of its own: a program brings in its package the library modules it imports, which the build copies from the libraries.

### The standard library

The standard library, `stdlib.qjslib`, lies next to the tool and is always available. Its modules are imported as `stdlib/<module>`:

```js
import { join } from "stdlib/path";
import { Ui, Page, Button } from "stdlib/ui";
```

### Using a library

List the library in `libraries` and import its modules by `<library name>/<module>`:

```json
{
    "libraries": ["libs/widgets.qjslib"]
}
```

```js
import { Knob } from "widgets/knob";
```

Only the modules the program imports (and those they import) go into the package. Two libraries cannot have the same name, and a library cannot be named `sys` or `qjsfx` (the prefixes of the native modules). A library made by another version of the compiler is not refused: its modules are compiled again from their sources, and the build says so in a note.

### Making a library: qjsfx mklib

A library project has, instead of `main` and `sources`, a `version` and `modules`, an object that maps each module name to its source file:

```json
{
    "name": "widgets",
    "version": "1.0.0",
    "modules": {
        "knob": "src/knob.js",
        "theme": "src/theme.js"
    }
}
```

```sh
qjsfx mklib widgets
```

This writes `widgets/build/packages/widgets.qjslib` (in the `output` folder of the library project), or the file given by `--output <file>`. Module names are made of letters, digits, `.`, `_`, `-`, and `/` between their parts. A module of the library imports its neighbours by their full name (`"widgets/theme"`) or relatively (`"./theme"` from `widgets/knob`). A file it imports as bytes is read next to its source file and stored in the library: `"./knob.png"` imported by the module `widgets/knob` becomes `widgets/knob.png`. A module may import other libraries; the program that uses this library must then list them too. The standard library is itself a library project, in `lib/stdlib` of the repository.

## What the build leaves out

Every function of a module costs memory when the module is loaded, even if it never runs. So the build checks the imports of the package and leaves out the top-level declarations that nothing uses:

- Every name a module imports from another module of the package must be exported by it: otherwise the build fails (`qjsfx-run` would refuse the program when it starts).
- A top-level statement that does something is kept, with every name it uses; a declaration used is kept in turn, with the names it uses; an import keeps the export it names in the other module. The exports of the main module are kept, since the runner calls them.
- What remains of the top-level declarations (functions, classes, variables that nothing reaches) is left out. `import * as ns` keeps every export of the module.
- A module that uses a direct `eval()` keeps everything.

The build prints what it left out, for example `src/util.js: left out, not used: clamp, lerp`. Left-out declarations are replaced by spaces in the compiled text, so every position stays the same: the debugger shows the original source.

A top-level declaration can only be reached by its name written in the code (modules do not put their names on `globalThis`), so leaving out the unused ones never changes what a program does.

## eval and the Function constructor

`qjsfx-run` has no compiler: `eval()` and `new Function()` throw there. The build compiles them anyway and prints a warning for each use, in the form `file:line:column: warning: eval() needs the compiler, which qjsfx-run does not have: it throws there`.
