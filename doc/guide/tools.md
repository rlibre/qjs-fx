# Tools

qjsfx comes with two command-line programs: `qjsfx`, the tool that builds projects and drives the runner, and `qjsfx-run`, the runner that shows programs in a window. This page describes their commands and options, the frame rate panel of the runner, debugging in VS Code and the typings the build writes into a project.

## The qjsfx tool

```
qjsfx <command> [arguments]
```

| Command | What it does |
|---|---|
| `build [directory] [--executable]` | compiles the project into a `.qjspkg` package; with `--executable`, makes the game into one executable file instead (no package, no debug information nor sources) |
| `mklib [directory] [--output <file>]` | compiles a library project into a `.qjslib` library |
| `run [directory] [--agent-port <port>]` | builds the project, sends it to a running `qjsfx-run` and runs it there, showing its output until it ends |
| `debug [directory] [--agent-port <port>] [--port <port>] [--restart]` | like `run`, then serves the debugger to VS Code |
| `help` (or `--help`, or nothing) | prints the help |
| `--version` | prints the versions of qjsfx and QuickJS |

`directory` is the folder of the project, the one that holds `qjsfx.json`; it defaults to the current folder.

Status messages and warnings go to the error output, prefixed with `qjsfx:`; results go to the standard output. A command that fails prints the reason and exits with code 1. Warnings (uses of `eval()` or of the `Function` constructor) do not make the build fail; they are printed like a compiler's, as `file:line:column: warning: ...`. A syntax error is printed with its file, line and column.

### qjsfx build

```sh
qjsfx build mygame
```

1. Writes the typings of the API into the project (see [typings](#typings-written-by-the-build)), even if the build then fails.
2. Compiles every source of the project, adds the library modules it imports and the files it imports, checks the imports and leaves out what nothing uses (see [the project](project.md#what-the-build-leaves-out)).
3. Writes the package `<output>/<name>-<build>.qjspkg`, `<build>` being the first 12 hex digits of its build id, and removes the oldest packages beyond `keep`.

It prints the notes of the build (what was left out, a library compiled again), then:

```
built mygame/build/packages/mygame-1a2b3c4d5e6f.qjspkg
  3 module(s), 52814 bytes, build 1a2b3c4d5e6f
```

The build id covers everything that changes the program: the compiled modules, the main module, the imported files, the `window` and `desktop` settings. The same sources give the same build id.

### qjsfx build --executable

```sh
qjsfx build mygame --executable
```

Makes the game into **one executable file** instead of a package: `build/<name>` in the project (`build/<name>.exe` on Windows). It is a copy of the player (`qjsfx-player`, next to the tool) with the package of the game appended; it needs no other file. That package holds only what the player runs (bytecode, the names of the engine, the imported files): no debug information and no sources, so the JavaScript of the game cannot be read back from the executable. No `.qjspkg` is written; build without `--executable` to run or debug the game with `qjsfx-run`.

The executable runs its program once and ends with its exit code; closing the window ends it. It has no options: every argument of its command line goes to the program (`process.argv` is the path of the executable, then the arguments). The `desktop` section of `qjsfx.json` applies, `${executableFolder}` being the folder of the executable. It has no frame rate panel and does not listen for the tool.

The executable file, its window and the taskbar show the icon of the game (`icon` of `qjsfx.json`, see [the project](project.md#icon)), else the icon of qjsfx (a "q" and a spark).

On Windows the executable is a windowed application: started by a double-click, it opens only the window of the game. Started from a terminal, its output shows in that terminal, but the shell does not wait for it to end; to wait (and see its exit code), use `start /wait` in cmd or append `| Out-Host` in PowerShell. Output redirected to a file or a pipe is kept.

### qjsfx mklib

```sh
qjsfx mklib widgets
qjsfx mklib widgets --output libs/widgets.qjslib
```

Compiles a library project (a `qjsfx.json` with `version` and `modules`) into `<output>/<name>.qjslib`, or into the file given by `--output`. It prints the file and `library <name> <version>, <n> module(s), <size> bytes`. See [libraries](project.md#libraries).

### qjsfx run

```sh
qjsfx run mygame
```

Builds the project (as `qjsfx build`), connects to `qjsfx-run` on `127.0.0.1` at port 5555 (or `--agent-port <port>`), sends it the package and runs it. `qjsfx-run` must already be started, by hand, on the same computer. The package is kept in the memory of `qjsfx-run`: nothing is written on its side.

The output of the program shows in the terminal of `qjsfx run`, each stream to the same stream (standard output or error output). `qjsfx run` prints `program started (build ...)`, then `program ended (code N)` when the program ends, and exits with that code (with 1 if `qjsfx-run` closes the connection). Ctrl+C ends `qjsfx run`.

If `qjsfx-run` comes from another version of qjsfx, `qjsfx run` says so in a warning and goes on.

### qjsfx exec

```sh
qjsfx exec <script.js> [arguments]
```

Runs a script of the repository's tools: an ES module that exports `main(args)`, given by its path. The tool imports it (and the modules it imports beside it), calls `main` with the arguments after the script, and ends with the number it returns (0 when it returns nothing). The script has everything the tool's own commands have: every file, the network, no permission to give. It is how the bindings of the plugin `opencv` are generated (`tools/opencv/generate.js`).

### qjsfx debug

```sh
qjsfx debug mygame
```

Builds the project, sends it to `qjsfx-run` and runs it as `qjsfx run` does, then serves the debugger for VS Code on `127.0.0.1`, at the port `debugPort` of `qjsfx.json` (9339 by default) or `--port <port>`. It runs until `qjsfx-run` goes away, or Ctrl+C. See [debugging in VS Code](#debugging-in-vs-code).

| Option | Meaning |
|---|---|
| `--agent-port <port>` | the port of `qjsfx-run` (default 5555) |
| `--port <port>` | the port of the debugger (default: `debugPort` of `qjsfx.json`, 9339) |
| `--restart` | the program is not started at once: it starts when VS Code attaches, after its breakpoints are set, so its start can be debugged; the Restart button of VS Code starts it again |

## qjsfx-run

```
qjsfx-run [options] [package.qjspkg [arguments of the program...]]
```

`qjsfx-run` opens a window and runs the package given on its command line, if any. Whether or not it has one, it listens for the tool (`qjsfx run`, `qjsfx debug`) on `127.0.0.1`, one tool at a time, and runs the programs it sends. The window stays open from one program to the next. Closing the window ends `qjsfx-run`, as does a program that calls `process.exit()`; a program stopped by the tool or ended by an error leaves the window open, with an empty frame.

The options come before the package; everything after the package goes to the program, in `process.argv` (the path of `qjsfx-run`, the package, then its arguments).

| Option | Meaning |
|---|---|
| `--port N` | the port the tool connects to, on `127.0.0.1` (default 5555) |
| `--no-vsync` | show the frames without waiting for the vertical blank, whatever the program asks |
| `--no-msaa` | draw with 1 sample per pixel, whatever the program asks |
| `--fps` | show the frame rate panel from the start |
| `--exit` | end when the program of the command line ends, with its exit code (for automatic tests) |
| `--capture F` | write a frame shown to the BMP file `F`: the 60th, or the one of `--capture-at` |
| `--capture-at N` | the frame `--capture` writes |
| `--seconds N` | close the window after `N` seconds |

The options of permissions grant every program run by this `qjsfx-run` more than the `desktop` section of its `qjsfx.json` (see [the project](project.md#desktop)):

| Option | Grants |
|---|---|
| `-A`, `--allow-all` | everything |
| `-R`, `--allow-read[=folder,...]` | reading files: in the folders listed, or everywhere without a list |
| `-W`, `--allow-write[=folder,...]` | writing files: in the folders listed, or everywhere |
| `-N`, `--allow-net[=host[:port],...]` | the network: the hosts listed, or all |
| `-E`, `--allow-env[=NAME,...]` | the environment variables listed, or all |
| `--allow-plugins[=name,...]` | the plugins listed, or all (see [plugins](plugins.md)) |
| `--allow-camera` | the cameras (see [camera](camera.md)) |
| `--qjsfx-root-folder=<folder>` | the root folder of the program (its `process.cwd()`), instead of the environment variable `QJSFX_ROOT_FOLDER` or the `rootFolder` of its `qjsfx.json` |

For example, to let a program read and write in `saves`:

```sh
qjsfx-run --allow-read=saves --allow-write=saves mygame/build/packages/mygame-1a2b3c4d5e6f.qjspkg
```

A wrong command line prints the usage and ends with code 2. Otherwise `qjsfx-run` ends with the exit code of the last program it ran.

The environment variable `WGPU_BACKEND` chooses the back end WebGPU draws with, in `qjsfx-run` and in an executable made by the build: `vulkan` or `dx12`. Without it, wgpu chooses (Vulkan where it works, else Direct3D 12). The back end chosen is printed at start (`back end: ...`). It is meant for trying a back end, not for players.

### The frame rate panel

`qjsfx-run --fps`, or Ctrl+Shift+F at any time, shows or hides a panel in the top right corner of the window. The key is not given to the program. The panel shows:

- the frames per second, averaged over half a second;
- the average time of a frame and the average time of the program's JavaScript (`update` plus `draw`), in milliseconds;
- the last 120 frames as bars, their height the time of the frame (green up to 16.7 ms, orange up to 33.3 ms, red beyond), the part of the JavaScript in another color at the bottom.

The panel is drawn over the program's frame, untouched by its transform, clip or font. It exists in `qjsfx-run` only, never in a game made into an executable. Its drawing counts in the frame: leave it hidden while measuring. A program reads the same times per frame with `frameTimes()` (see [graphics.md](graphics.md#frame-times)).

## Debugging in VS Code

`qjsfx debug` serves the debugger the way a Node.js inspector does: VS Code attaches to it with its built-in JavaScript debugger, `"type": "node"`, `"request": "attach"`. Put this configuration in `.vscode/launch.json` of the project (the port is `debugPort` of `qjsfx.json`):

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "qjsfx debug",
            "type": "node",
            "request": "attach",
            "address": "127.0.0.1",
            "port": 9339,
            "autoAttachChildProcesses": false,
            "attachExistingChildren": false,
            "skipFiles": [],
            "sourceMaps": false,
            "enableContentValidation": false
        }
    ]
}
```

Then:

1. Start `qjsfx-run`.
2. Run `qjsfx debug` in the project (add `--restart` to debug the start of the program: `load()` and the top-level code).
3. When the tool prints `debugger on 127.0.0.1:9339`, start the "qjsfx debug" configuration in VS Code.

VS Code then sets breakpoints in the sources of the project, pauses on them and on exceptions, steps through the code, shows the call stack and the variables, and evaluates expressions in the debug console. The output of the program goes to the debug console while VS Code is attached, and to the terminal of `qjsfx debug` otherwise. While the program is paused, only its JavaScript stops: the window keeps answering.

Notes:

- One VS Code at a time: a new client replaces the previous one. When VS Code detaches, its breakpoints are removed and a paused program resumes.
- The session survives the end of the program: with `--restart`, the Restart button of VS Code starts the program again in the same session.
- The debugger reads the debug information and the sources of the package; it writes the sources of the library modules (which are not files of the project) into `<output>/debug-src`, for VS Code to open.
- `qjsfx debug` ends when `qjsfx-run` closes the connection, for example when its window is closed or the program calls `process.exit()`.

## Typings written by the build

`qjsfx build`, `qjsfx run` and `qjsfx debug` first write the TypeScript declarations of the whole API into the project, for VS Code: the globals, `qjsfx/graphics`, `qjsfx/input`, `qjsfx/audio`, `qjsfx/math3d`, `sys/fs`, `sys/crypto`, the modules of the standard library, and the types of imported files. They do so even when the build fails after.

- The declarations go to `.qjsfx/types/index.d.ts` in the project (rewritten only when they change). Do not edit this file.
- When the project has neither `jsconfig.json` nor `tsconfig.json`, the tool writes a `jsconfig.json`: modern ECMAScript only (no DOM names such as `window` or `fetch`, which qjsfx does not have), `"types": ["./.qjsfx/types"]`, and `.qjsfx` and the output folder excluded. It does not turn on `checkJs`: VS Code gives completion and documentation; a project that wants type checking turns it on itself. The content of this file is shown in [getting started](getting-started.md#typings-for-vs-code).
- An existing `jsconfig.json` or `tsconfig.json` is never changed. If its `compilerOptions.types` does not name the folder `./.qjsfx/types`, VS Code will not see the typings: the tool prints a warning in a frame of stars, with the line to add. For a configuration without `types`:

```
qjsfx: *******************************************************
qjsfx: * warning: VS Code will not see the typings of qjsfx: *
qjsfx: * add to compilerOptions in mygame/tsconfig.json:     *
qjsfx: *     "types": ["./.qjsfx/types"]                     *
qjsfx: *******************************************************
```

For a configuration whose `types` lacks the folder, the line to add to `compilerOptions.types` is `"./.qjsfx/types"`. A configuration that cannot be read, or typings that cannot be written, also give a framed warning, never a failed build.

The typings are the full reference of the API: every function, its arguments, what it throws, with examples. VS Code shows them in the completion and on hover.

## Measuring the engine

The benchmarks (`examples/bench`, `tools/bench/run-bench.sh`) measure frame
times, JavaScript and drawing under fixed scenarios and write JSON and CSV:
see [benchmarks.md](benchmarks.md).

Two measure builds count what the interpreter executes (`--opcode-stats`) and
sample where the JS thread spends its time in the native code
(`--native-profiler`, Windows). They are built in folders of their own and do
not change the usual executables; [tools/profile](../../tools/profile/README.md)
says how to build them and read what they give.
