# qjsfx

![qjsfx: program and debug QuickJS desktop games](doc/images/banner.png)

2D and 3D games and graphics programs in JavaScript.

A program is a set of ES modules whose main module exports `load()`, `update(dt)` and `draw(g)`; the runner calls them each frame. qjsfx is built on QuickJS (the JavaScript engine), WebGPU through wgpu-native (the drawing) and SDL3 (the window, the input and the sound).

```js
import { isKeyDown } from "qjsfx/input";

let x = 100;

export function update(dt) {
    if (isKeyDown("right")) {
        x += 300 * dt;
    }
}

export function draw(g) {
    g.clear(0.08, 0.09, 0.12);
    g.color(1, 0.6, 0.2);
    g.circle(x, 200, 40);
}
```

- **`qjsfx`**, the tool: compiles a project into a package (`.qjspkg`), makes libraries, sends a program to a running window, serves the debugger to VS Code, and turns a game into one executable file.
- **`qjsfx-run`**, the runner: opens a window and runs packages. It keeps listening for the tool, so a program can be rebuilt and sent to the same window again and again.
- **`stdlib/ui`**: a user interface library (pages, layout, buttons, sliders, knobs, lists, text fields, gauges, a dark and a light theme in one family of blues).

## What a program can use

- **Graphics**: shapes, images, text, gradients, clipping and the transform stack; blend modes (alpha, add, multiply); triangles with a color at each vertex; the pixels of an image replaced while the program runs; shaders of its own in WGSL (an `effect` function in the manner of LÖVE, with parameters and up to three images), written in a string or imported from a `.wgsl` file as text; 3D models.
- **Audio**: sounds from WAV, OGG, MP3 or FLAC files, 64 voices at once, a limiter on the mix; the clock of the mix, to start sounds at exact times (a sequencer, a drum machine).
- **Input**: the keyboard by layout and by position, the mouse and its wheel, text input, the cursor, the clipboard.
- **One executable**: `qjsfx build --executable` turns a game into one file, without debug information nor sources.

## Building

On Windows with MinGW-w64 gcc, premake5, GNU make and CMake. The third-party libraries are in `3rdparty/`.

The player (a game as one executable) links SDL3 statically, built once from its sources, without the parts qjsfx does not use (its 2D renderer, its GPU API, OpenGL and Vulkan, camera, sensors, power, dialogs, tray: about 1 MB less in each executable; the gamepads stay):

```sh
cd 3rdparty/SDL3-src
cmake -S SDL3-3.4.22 -B build-static -G "Unix Makefiles" \
    -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release \
    -DSDL_STATIC=ON -DSDL_SHARED=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF     -DSDL_GPU=OFF -DSDL_RENDER=OFF -DSDL_CAMERA=OFF -DSDL_SENSOR=OFF -DSDL_POWER=OFF     -DSDL_DIALOG=OFF -DSDL_TRAY=OFF -DSDL_OPENGL=OFF -DSDL_OPENGLES=OFF -DSDL_VULKAN=OFF
make -C build-static -j8
cd ../..
```

wgpu-native comes built in `3rdparty/wgpu-native-29.0.1.1/lib`, from its sources in `3rdparty/wgpu-native-src` with only what qjsfx uses (Vulkan and Direct3D 12, shaders in WGSL, optimized for size: about 7 MB less in each executable). There is no need to build it again; `tools/build-wgpu.sh` says how. `WGPU_BACKEND=vulkan` or `dx12` chooses the back end at run time.

Then qjsfx itself, from the root of the repository:

```sh
premake5 gmake --cc=gcc --shell=posix
make -j8 -C build config=release
```

The executables are written to `bin/Release` (`config=debug`: `bin/Debug`). Build and run an example:

```sh
bin/Release/qjsfx build examples/hello
bin/Release/qjsfx-run examples/hello/build/packages/hello-<build>.qjspkg
```

The tests: `bash tests/run-tests.sh` (Release and Debug).

## Documentation

The user guide is in [doc/guide](doc/guide/README.md): getting started, the project file, the program, graphics, input, audio, 3D, the user interface, the system modules and the tools. The build also writes the typings of the whole API into each project, for the completion and the documentation in VS Code.

The changes made to QuickJS are in [doc/engine-changes.md](doc/engine-changes.md).

## Examples and demos

| Folder | What it is |
|---|---|
| `examples/hello` | balls that bounce, the transform stack, the mouse, text |
| `examples/orbes` | a small game: a ship gathers orbs and avoids mines, particles, parallax |
| `examples/circuit` | 3D: a marble on a circuit of road tiles, three cameras |
| `examples/ui` | the components of `stdlib/ui`: menus, forms, lists, tabs, gauges, the light and dark themes |
| `examples/bench` | a measure of the frame time with thousands of sprites |
| `demos/rebond` | a brick breaker, with sounds, music and menus |
| `demos/usine` | a platformer: a robot in a factory |
| `demos/flipper` | a pinball, with nudge and tilt |
| `demos/empilo` | falling blocks of 3 to 5 cells, a reserve, a demo played by an AI |
| `demos/prisme` | a gallery of shaders in WGSL: caustics, ray tracing, a lava lamp, an aurora, a kaleidoscope, synthwave on an old screen |
| `demos/surface` | a formula plotter: surfaces z = f(x, y) in 3D as MATLAB's surf, curves y = f(x), implicit equations, animated by t |
| `demos/cadence` | a drum machine: 16 steps by 8 instruments of a TR-808, each step at its exact time; tempo, swing, volume and tuning on knobs, mute and solo, rhythms ready made (house, hip-hop, bossa nova...) |

## Layout

| Folder | What it holds |
|---|---|
| `engine/qjsx` | QuickJS, split into files and modified |
| `common` | the C++ / JS binding, the runtime (event loop, files, packages, modules) and the debugger agent |
| `graphics` | the WebGPU renderer, fonts, images, models |
| `app` | `qjsfx-run`: the window, the render loop, the native modules |
| `player` | `qjsfx-player`, a game as one executable |
| `tool` | the `qjsfx` tool and its commands |
| `lib/stdlib` | the standard library (`stdlib/path`, `stdlib/ui`) |
| `tests` | the automatic tests |
| `3rdparty` | SDL3, SDL3_mixer, wgpu-native, FreeType, lodepng, Open Sans |

## License

MIT (see [LICENSE](LICENSE)). The third-party libraries keep their own licences, in their folders under `3rdparty/`.
