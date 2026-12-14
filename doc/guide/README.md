# qjsfx guide

qjsfx is an engine for 2D and 3D games and graphics programs written in JavaScript. A program is a set of ES modules whose main module exports functions such as `load()`, `update(dt)` and `draw(g)`; the runtime calls them, in the manner of LÖVE, and the program draws each frame from nothing (immediate mode).

## How it works

qjsfx has two executables:

- **`qjsfx`, the tool.** It compiles a project (a folder with a `qjsfx.json` file and its sources) into a **package**, a `.qjspkg` file that holds the bytecode of every module and the files the program imports. It also makes libraries (`.qjslib`), sends a program to a running `qjsfx-run`, serves the debugger to VS Code, and can turn a game into one executable file.
- **`qjsfx-run`, the runner.** It opens a window and runs packages. It has no compiler: it runs the bytecode of the package. It always listens for the tool, so a program can be rebuilt and sent to the same window again and again.

The engine is built on QuickJS (the JavaScript engine), WebGPU through wgpu-native (the drawing) and SDL3 (the window, the input and the sound).

## What a program can use

Besides the standard ECMAScript objects and a few globals (`console`, timers, `performance`, `TextEncoder` / `TextDecoder`, `crypto`, `process`), a program imports what it needs from modules:

| Module | What it gives |
|---|---|
| `qjsfx/graphics` | images, fonts, gradients, shaders in WGSL, 3D models, and `g`, the drawing object of `draw(g)` |
| `qjsfx/input` | the state of the keyboard and the mouse, text input, the cursor, the clipboard |
| `qjsfx/audio` | sounds (WAV, OGG, MP3, FLAC), the master volume, the clock of the mix for sounds in time |
| `qjsfx/math3d` | 4 x 4 matrices for the camera and the placement of 3D models |
| `qjsfx/ndarray` | `NDArray`, arrays of numbers of any dimensions: images, matrices, points |
| `qjsfx/camera` | the cameras of the computer: listing, opening, reading their frames |
| `plugin/opencv` | OpenCV 4 (`core`, `imgproc`), with the API of its module for Python; a plugin |
| `sys/fs`, `sys/crypto` | files (within the permissions of the program), hashes and random bytes |
| `sys/info` | what the machine is: system, processor, memory, GPU and its back end, present mode, build |
| `stdlib/path` | paths, from the standard library |
| `stdlib/ui` | a user interface in retained mode: pages, boxes, buttons, sliders, knobs, lists, text fields, gauges, a dark and a light theme |

Images, fonts, sounds and 3D models are imported like modules, with `with { type: "bytes" }` or `with { type: "model" }`, and text files (a shader in WGSL) with `with { type: "text" }`; they go into the package.

## Who it is for

qjsfx is for people who want to write small games, demos, tools with a graphical interface or visual experiments in plain JavaScript, with a short loop between editing and seeing the result, and debug them from VS Code. The documentation of every function is in the typings the build writes into the project: VS Code shows it in the completion and on hover.

## Contents

- [Getting started](getting-started.md): building qjsfx, creating a first project, building and running it.
- [The project](project.md): the `qjsfx.json` file in full, importing files, libraries, what the build leaves out.
- [The program](program.md): the functions the runner calls, their order in a frame, ending a program, errors.
- [Graphics](graphics.md): drawing in 2D with `g`: shapes, colors, blend modes, triangles, transforms, images, text, gradients, clipping, shaders.
- [Input](input.md): the keyboard, the mouse, the wheel, text input, the cursor and the clipboard.
- [Audio](audio.md): loading sounds, playing them, voices, volume, pan and pitch, sounds at exact times.
- [3D](3d.md): models imported from glTF, the camera, the light, the matrices of `qjsfx/math3d`.
- [User interface](ui.md): `stdlib/ui`, the component library: pages, layout, controls, themes, events.
- [System](system.md): the globals, `process`, `performance`, files with `sys/fs`, `sys/crypto`, `sys/info`, `stdlib/path`, permissions.
- [NDArray](ndarray.md): arrays of numbers of any dimensions, views on regions and channels, images drawn from them.
- [Camera](camera.md): listing and opening the cameras, reading the latest frame, the state of a camera, its measures.
- [OpenCV](opencv.md): the plugin `opencv`, its API taken from OpenCV for Python, arrays in and out, colors, errors.
- [Plugins](plugins.md): native modules outside the engine (`plugin/...`): declaring and granting them, versions, the folder `plugins/`, executables.
- [Tools](tools.md): the `qjsfx` command line, the options of `qjsfx-run`, the frame rate panel, debugging in VS Code, the typings.
- [Benchmarks](benchmarks.md): the scenarios of `examples/bench`, running a campaign, the metrics, the limits of the measures.

## Examples in the repository

- `examples/hello`: a small program that bounces balls, uses the transform stack, follows the mouse and prints text.
- `demos/rebond`: a full game (a brick breaker) with sounds, music and a menu made with `stdlib/ui`.
