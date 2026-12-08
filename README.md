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
- **`stdlib/ui`**: a user interface library (pages, layout, buttons, lists, text fields, gauges, themes).

## Building

On Windows with MinGW-w64 gcc, premake5, GNU make and CMake. The third-party libraries are in `3rdparty/`.

The player (a game as one executable) links SDL3 statically, built once from its sources:

```sh
cd 3rdparty/SDL3-src
cmake -S SDL3-3.4.22 -B build-static -G "Unix Makefiles" \
    -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release \
    -DSDL_STATIC=ON -DSDL_SHARED=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF
make -C build-static -j8
cd ../..
```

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
| `examples/ui` | the components of `stdlib/ui`: menus, forms, lists, tabs, gauges, the light theme |
| `examples/bench` | a measure of the frame time with thousands of sprites |
| `demos/rebond` | a brick breaker, with sounds, music and menus |
| `demos/usine` | a platformer: a robot in a factory |
| `demos/flipper` | a pinball, with nudge and tilt |
| `demos/empilo` | falling blocks of 3 to 5 cells, a reserve, a demo played by an AI |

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
