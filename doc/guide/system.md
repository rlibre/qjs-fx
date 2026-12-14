# System

Besides drawing, sound and input, a program has a few globals (`console`, the
timers, `performance`, `TextEncoder` / `TextDecoder`, `crypto`, `process`)
and four modules to reach the system: `sys/fs` for files, `sys/crypto` for
hashes and random bytes, `sys/info` for what the machine is, `stdlib/path`
for paths. What a program may reach on the disk and in
the environment is limited by permissions, granted by the `desktop` section
of `qjsfx.json` or by options of `qjsfx-run`.

The full reference is in the typings VS Code shows for the globals and for
each module.

## Globals

Besides the standard ECMAScript objects, these are all a program finds in
`globalThis`: there is no browser or Node API. Everything else comes from
modules: `qjsfx/...` and `sys/...` (native) and `stdlib/...` (the standard
library).

### console

`console.log`, `console.info` and `console.debug` write one line to the
standard output; `console.warn` and `console.error` write one line to the
standard error output. The values are separated by a space; a string is
written as it is. There is no format string: `%s`, `%d`... are written as they
are.

While the qjsfx tool runs or debugs the program (`qjsfx run`, `qjsfx debug`:
see [tools.md](tools.md)), this output goes to the tool; otherwise it goes to
the standard streams (the terminal that started the program).

### Timers

`setTimeout(callback, delay, ...args)` calls `callback(...args)` once after
`delay` milliseconds; `setInterval(callback, delay, ...args)` calls it every
`delay` milliseconds. Both return a number, the id of the timer, for
`clearTimeout(id)` or `clearInterval(id)` (they share one id space).

- The delay is taken in whole milliseconds; it defaults to 0. A delay that is
  NaN, negative or above 2^31-1 ms becomes 1 ms.
- `callback` must be a function (a string of code is a `TypeError`).
- An exception thrown by the callback is an uncaught exception: it ends the
  program.

```js
let message = "";

export function keypressed(key) {
    if (key === "space") {
        message = "Ready";
        // the message goes away after two seconds
        setTimeout(() => { message = ""; }, 2000);
    }
}
```

In a game, movement belongs in `update(dt)`; timers suit things that happen
later or now and then.

### performance

`performance.now()` gives the milliseconds since the program started, with a
fraction below the millisecond: the clock counts nanoseconds. It is
monotonic (it never goes back) and is the clock of the `dt` of `update`. Use
it to time a piece of code: `Date.now()` follows the wall clock (it can jump
when the system sets its time) and counts whole milliseconds. Only `now()`
exists (no `timeOrigin`, `mark` or `measure`).

```js
const begin = performance.now();
rebuildLevel();
console.log(`level: ${(performance.now() - begin).toFixed(3)} ms`);
```

### TextEncoder and TextDecoder

UTF-8 only. `new TextEncoder().encode(text)` gives the bytes of `text` in a
new `Uint8Array`; `new TextDecoder().decode(bytes)` gives the text back.
Invalid sequences become U+FFFD. Unlike the Web, a byte order mark at the
start is kept, the `fatal` and `ignoreBOM` options are ignored, there is no
streaming and no `encodeInto()`.

```js
const bytes = new TextEncoder().encode("héllo");   // 6 bytes
const text = new TextDecoder().decode(bytes);       // "héllo"
```

### crypto

Two functions of the Web Crypto API, from the system's random source:

- `crypto.getRandomValues(array)` fills an integer typed array with random
  bytes and returns it (65536 bytes at most).
- `crypto.randomUUID()` gives a random UUID of version 4.

```js
const seed = crypto.getRandomValues(new Uint32Array(1))[0];
const id = crypto.randomUUID();
```

### process

A subset of Node's `process`, as a global:

- `process.platform`: `"win32"`, `"darwin"` or `"linux"`.
- `process.versions`: `qjsfx`, `quickjs`, and `build` (the build id of the
  program's package).
- `process.argv`: the command line, read once at start.
  - `qjsfx-run game.qjspkg a b` gives `["<path of qjsfx-run>", "game.qjspkg",
    "a", "b"]` (the options of `qjsfx-run`, before the package, are left
    out);
  - a game made into one executable gives `["<path of the executable>",
    arguments...]`;
  - a program sent by `qjsfx run` or `qjsfx debug` gives
    `["<path of qjsfx-run>"]`.

  On Windows the paths use `/`.
- `process.env`: the environment variables the program was granted (see
  [Permissions](#permissions)), read once at start; `{}` without a grant.
  Changing it does not change the real environment.
- `process.cwd()`: the program's current folder, with `/` separators: its
  root folder when it has one (see [Permissions](#permissions)), else the
  system's current folder. There is no `chdir()`.
- `process.stdout.write(text)`, `process.stderr.write(text)`: write `text` as
  it is, without a newline. Only strings are accepted.
- `process.exit(code)`: ends the program at once with `code` (default 0),
  after flushing what was written. No `catch` or `finally` runs, and no timer,
  callback or promise job runs any more. `qjsfx-run` closes its window and
  ends with that code, even when the qjsfx tool sent the program. Only
  `process.exit` closes the window: a program stopped by the tool or ended by
  an error leaves it open.

```js
export function keypressed(key) {
    if (key === "escape") {
        process.exit(0);
    }
}
```

### import.meta

In a module, `import.meta.url` is the module's path in the project (for
example `"src/main.js"`), and `import.meta.main` is `true` for the main module
of the program and `false` for the modules it imports.

## Files: sys/fs

Synchronous functions, named and behaving like their Node counterparts (a
subset):

| Function | Does |
| --- | --- |
| `readFileSync(path, "utf8")` | reads a whole file as text |
| `readFileSync(path)` | reads a whole file as bytes (a new `Uint8Array`) |
| `writeFileSync(path, data)` | creates or replaces a file: a string as UTF-8, or bytes |
| `existsSync(path)` | `true` if something exists at the path |
| `statSync(path)` | `size`, `mtimeMs`, `isFile()`, `isDirectory()` |
| `readdirSync(path)` | the names in a directory (not sorted) |
| `mkdirSync(path, { recursive })` | creates a directory (and its missing parents with `recursive`) |
| `rmSync(path, { recursive, force })` | deletes a file, or a directory and its content with `recursive` |
| `renameSync(from, to)` | renames or moves, replacing `to` |
| `unlinkSync(path)` | deletes a file |

Paths are strings. A relative path resolves against `process.cwd()`. Every
access needs a permission (see [Permissions](#permissions)): reading needs
`read`; creating, writing, renaming and deleting need `write`.

Errors are `Error` objects with Node-like properties `code` (`"ENOENT"`,
`"EACCES"`, `"EEXIST"`, `"EISDIR"`...) and `errno`, and a message that names
the path. A refused access throws with code `"EACCES"` and a message that
says how to grant it. Unlike Node, `existsSync` throws too when the program
may not read the path.

Saving and loading the settings of a game, in its root folder:

```js
import { existsSync, readFileSync, writeFileSync } from "sys/fs";

const SETTINGS_FILE = "settings.json";

let settings = { volume: 0.8, music: true };

export function load() {
    if (existsSync(SETTINGS_FILE)) {
        settings = JSON.parse(readFileSync(SETTINGS_FILE, "utf8"));
    }
}

function saveSettings() {
    writeFileSync(SETTINGS_FILE, JSON.stringify(settings));
}
```

`writeFileSync` fails with `"ENOENT"` when the folder of the file does not
exist: create it first with `mkdirSync(folder, { recursive: true })`.

## Hashes and random bytes: sys/crypto

Plain functions, not Node's `crypto`:

- `sha256(data)`: the SHA-256 digest, a new 32-byte `Uint8Array`.
- `sha1(data)`: the SHA-1 digest (20 bytes). SHA-1 is broken: use it only
  where a protocol requires it.
- `randomBytes(size)`: a new `Uint8Array` of random bytes, from the same
  source as `crypto.getRandomValues()`.

`data` is a string (hashed as its UTF-8 bytes), a typed array or an
`ArrayBuffer`. For hexadecimal or Base64, the engine has the standard
`Uint8Array.prototype.toHex()`, `toBase64()` and `Uint8Array.fromBase64()`.

```js
import { sha256 } from "sys/crypto";

const hex = sha256("hello").toHex();
```

Import the functions by name: `import * as crypto from "sys/crypto"` would
hide the global `crypto` in that module.

## Paths: stdlib/path

The functions of Node's `path` (POSIX flavour): `join`, `resolve`,
`normalize`, `isAbsolute`, `dirname`, `basename`, `extname`, `relative`, and
the constants `sep` (always `"/"`) and `delimiter`. The separator is `/`
everywhere; on Windows a `\` is taken as a `/`, and a drive (`C:/`) starts an
absolute path. A path that is not a string is a `TypeError`.

```js
import { join, basename } from "stdlib/path";

join("saves", "slot1", "..", "slot2.json");   // "saves/slot2.json"
basename("saves/slot2.json", ".json");        // "slot2"
```

The module also has a default export holding every function and constant:
`import path from "stdlib/path"`.

## The machine: sys/info

`systemInfo()` tells what the program runs on, for measures that must say
where they were made (the [benchmarks](benchmarks.md)). It needs no
permission. What the system does not tell is `null`, never a guess.

| Part | What it holds |
|---|---|
| `os` | `name` (as SDL names it: `"Windows"`...), `version` (Windows: `"10.0.26100"`; elsewhere the kernel's release) |
| `cpu` | `name` (as the processor gives it; x86 only), `logicalCores` |
| `memory` | `totalMB` |
| `gpu` | the adapter WebGPU chose: `device`, `vendor`, `architecture`, `driver` (what the back end says of it; often `null` on Direct3D 12), `vendorId`, `deviceId`, `adapterType`, `backend` (`"vulkan"`, `"d3d12"`...); `null` without a GPU |
| `display` | `presentMode` (`"fifo"`: waits for the vertical blank; `"immediate"` or `"mailbox"`: does not), `refreshRate` (Hz) |
| `build` | `config` (`"Release"`, `"Debug"`, `"Profile"`), `compiler`, `architecture`, `qjsfx`, `quickjs` |

`display` is the program's once its first frame is drawn: read it from
`update` or `draw`, not in `load()`.

```js
import { systemInfo } from "sys/info";

export function update() {
    const info = systemInfo();
    console.log(`${info.gpu?.device} (${info.gpu?.backend}), ${info.display.presentMode}`);
}
```

## Permissions

A program run by `qjsfx-run` reaches nothing unless it was granted: no file
can be read or written, and `process.env` is empty. The grants come from the
`desktop` section of `qjsfx.json` (see [project.md](project.md)), which
`qjsfx build` checks and copies into the package, and from options of
`qjsfx-run`.

### The desktop section

```json
{
    "name": "orbs",
    "desktop": {
        "rootFolder": "${userAppDataFolder}",
        "permissions": {
            "read": ["${rootFolder}", "${executableFolder}/config"],
            "write": ["${rootFolder}"],
            "env": ["HOME"]
        }
    }
}
```

- `rootFolder`: the program's root folder, which becomes `process.cwd()`:
  relative paths of `sys/fs` resolve there. It cannot be the root of a file
  system (`/`, `C:/`).
- `permissions`: an object of kinds. Each kind is `true` (everything),
  `false` (nothing) or a list:
  - `read`, `write`: folders the program may read, or write;
  - `env`: names of environment variables the program sees in `process.env`;
  - `net`: network hosts (`"api.example.com:443"`); programs have no
    network module today.

Only `rootFolder` and `permissions` are accepted in `desktop`, and only these
four kinds in `permissions`.

The paths of `rootFolder`, `read` and `write` are absolute, or start with one
of these variables, followed by `/` or nothing:

| Variable | Folder |
| --- | --- |
| `${executableFolder}` | the folder of the package file (for a package sent by `qjsfx run` or `qjsfx debug`, the current folder of `qjsfx-run`) |
| `${userAppDataFolder}` | the folder of the system for the data of the program, named after the project's `name`: `%APPDATA%/<name>` on Windows, `~/Library/Application Support/<name>` on macOS, `$XDG_DATA_HOME/<name>` or `~/.local/share/<name>` elsewhere |
| `${currentFolder}` | the system's current folder when the program starts |
| `${rootFolder}` | the root folder; only when `rootFolder` is given |

A root folder without `permissions` may be read, not written. When
`permissions` is given, it says everything: list `${rootFolder}` in `read`
and `write` if the program reads and writes there.

### Options of qjsfx-run

Options given before the package add grants to those of the package:

| Option | Grants |
| --- | --- |
| `-A`, `--allow-all` | everything |
| `-R`, `--allow-read[=folder,...]` | reading (everywhere without a list) |
| `-W`, `--allow-write[=folder,...]` | writing |
| `-N`, `--allow-net[=host[:port],...]` | network |
| `-E`, `--allow-env[=NAME,...]` | environment variables |
| `--qjsfx-root-folder=<folder>` | sets the root folder |

The root folder comes from `--qjsfx-root-folder=`, else from the environment
variable `QJSFX_ROOT_FOLDER`, else from `rootFolder` of the package.

```sh
qjsfx-run -R=C:/levels -E=HOME game.qjspkg
```

### A refused access

A file access that was not granted throws an `Error` with code `"EACCES"`,
whose message says how to grant it (in `desktop.permissions` of `qjsfx.json`,
or with an option of `qjsfx-run`). An environment variable that was not
granted is simply absent from `process.env`.
