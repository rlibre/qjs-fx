# Benchmarks

`examples/bench` measures qjsfx under fixed scenarios: sprites drawn, pure
JavaScript, the components of `stdlib/ui`. Each case is warmed up, measured
over several repetitions with a seeded scene, and summed up into a JSON file
and a CSV file that say on which machine, with which build and in which
conditions it was measured.

The page gives no figures: they depend on the machine. Run the campaign and
read your own files.

## Running

From the root of the repository, after a Release build
(`make -j8 -C build config=release`):

```sh
tools/bench/run-bench.sh                       # every scenario, default settings
tools/bench/run-bench.sh -- --scenario js --reps 5
tools/bench/run-bench.sh --out results/laptop -- --scenario sprites --sizes 1000,10000 --seconds 5
```

The script builds `examples/bench`, runs it in `bin/Release/qjsfx-run`
without vsync (`--no-vsync`), allowed to write into the results folder only,
and keeps the console of the run (it holds the GPU and the back end
`qjsfx-run` printed) beside the files the bench writes. Its options, before
`--`:

| Option | Default | Meaning |
|---|---|---|
| `--config C` | `Release` | the executables of `bin/C` |
| `--out FOLDER` | `bench-results` | where the results go (made when missing) |
| `--vsync` | off | keep the vsync (to measure a program as players see it) |
| `--port N` | `5652` | the port of `qjsfx-run` (not 5555: a `qjsfx-run` left open) |

After `--` come the arguments of the bench (default `--scenario all`):

| Argument | Default | Meaning |
|---|---|---|
| `--scenario NAME` | `all` | `sprites`, `js`, `ui` or `all` |
| `--variants A,B` | all of them | variants of the scenario (needs one scenario) |
| `--sizes N,M` | the scenario's | sizes, in the scenario's unit (needs one scenario) |
| `--warmup S` | `1` | seconds each case runs before it is measured |
| `--seconds S` | `2` | seconds of each repetition |
| `--reps N` | `3` | repetitions of each case |
| `--seed N` | `1` | seed of the scenes |
| `--label TEXT` | none | kept in the results: the conditions, said by you |
| `--raw` | off | keep the times of every frame in the JSON |
| `--list` | | print the scenarios, their variants and sizes, and stop |
| `--self-test` | | check the harness, and stop (see [Checks](#checks)) |

Without the script:

```sh
bin/Release/qjsfx build examples/bench
bin/Release/qjsfx-run --no-vsync --exit --allow-write=results \
    examples/bench/build/packages/bench-<build>.qjspkg --scenario ui --out results
```

Without `--out` the summary is printed and nothing is written. Without any
argument the bench prints its usage.

The default campaign is long (every variant at every size: count about ten
seconds a case); narrow it with `--scenario`, `--variants` and `--sizes`.

## Scenarios

`bench --list` prints them. Every case draws into a window of 1280 x 720 that
cannot be resized (`examples/bench/qjsfx.json`).

### sprites: 2D drawing

The size is a count of sprites: 100, 500, 1000, 5000, 10000, 20000, 50000,
100000. qjsfx draws in immediate mode: each sprite is a call of `g.draw` at
each frame, even one that does not move. The places, phases and speeds come
from the seeded generator.

| Variant | What changes |
|---|---|
| `static` | still sprites, one white image of 32 px, alpha blending |
| `animated` | sprites going round and turning (position and rotation) |
| `colors` | still sprites, a `g.color` for each, changing with the time |
| `blend-add`, `blend-multiply` | as `animated`, with `g.blend("add")` / `"multiply"` |
| `textures-sorted` | still sprites, 8 images, drawn grouped by image |
| `textures-mixed` | still sprites, 8 images, drawn in random order of image |
| `small` | as `static`, drawn at 8 px |
| `large` | as `static`, drawn at 128 px (the GPU's fill rate); up to 20000 sprites, larger sizes are skipped and said |

### js: the JavaScript engine alone

The size is a count of iterations: 1000, 10000, 100000. Each frame, `update`
runs a batch of that many operations, and `draw` only clears the window. The
result is `ns_per_op`: the median time of `update` over the size. Each batch
returns a number kept as the checksum, so that the work is used.

| Variant | One operation |
|---|---|
| `loop` | an integer addition in a `for` loop |
| `math` | `Math.sin`, `Math.cos`, `Math.sqrt` on doubles |
| `alloc` | an object `{ x, y, z }` made (kept in a ring of 1024, then garbage) and one read |
| `array` | a `push` into a new Array, then a read by `for...of` |
| `typed-array` | a read of a `Float64Array`, a write into another, an addition |
| `map`, `set` | a `set` then a `get` of a new Map; an `add` then a `has` of a new Set |
| `object` | a named property set on a new object, then visited by `for...in` |
| `calls` | a call of a small function |
| `vector-array` | a 3D vector of a `Float64Array` normalized, its dot product added |
| `vector-object` | a `Vector3` object normalized into a new one (an allocation), its dot product added |

### ui: stdlib/ui

The size is a count of components (of lines for `list`): 10, 100, 1000. The
components are those of `stdlib/ui`, used through its public API. A tree is a
page holding a `ScrollView`, holding a `VBox` of `HBox` rows of 10
components (a `Label`, a `Button`, a `Checkbox` in turn): most of it is out
of the window, as in a long form.

| Variant | Each frame |
|---|---|
| `static` | nothing changes: `ui.draw` paints the tree |
| `grid` | as `static`, with labels in a `Grid` of 10 columns |
| `build` | the tree made again and shown (`update`: the making; `draw`: layout and painting) |
| `text-update` | every label of the tree gets a new text |
| `relayout` | one component calls `invalidate()` (stdlib/ui then lays the whole page out again) |
| `events` | `ui.mousemoved` over a button and `ui.keypressed("tab")` |
| `list` | a `List` of N lines scrolled by `ui.wheelmoved` |

`stdlib/ui` lays out and paints in the same call (`ui.draw`): the layout is
in the `draw` time, not apart. The events are sent by calling the `Ui`
methods, not through the window: the time of SDL and of the render thread to
bring a real event is not in them.

### Not measured yet

Shapes, transforms, text, images made at run time, the 3D and the sound have
no scenario yet. Nothing here measures the latency of the sound or of the
input.

## How a case runs

1. **made**: its data prepared (the scene from the seed, the tree): not
   measured. The images and the font are made once at start; their textures
   reach the GPU at their first frame, in a warm-up;
2. **warm-up**: run for `--warmup` seconds, nothing kept;
3. **repetitions**: `--reps` times `--seconds` seconds, one after the other
   without a pause; each frame is kept;
4. **settle**: run until the render thread's times of the last frame kept
   have come (one or two frames later; two seconds at most), then summed up
   and printed.

A case that throws is a failure: said on the console and in the results
(`failures`), and the next case runs. The bench then ends with code 2.

## Metrics

Two threads measure, on the same monotonic clock (nanoseconds):

- **the thread of the program** times the case's `update(dt)` and `draw(g)`
  apart, with `performance.now()`, around the case's code only;
- **the render thread** times each frame it draws, read with `frameTimes()`
  of `qjsfx/graphics` (see [graphics.md](graphics.md#frame-times)): the
  interval since the previous frame began to be drawn, and its drawing.

For each repetition:

| Field (JSON) | CSV | Meaning |
|---|---|---|
| `frames` | `frames` | frames kept |
| `durationS` | `duration_s` | the sum of their intervals |
| `fps` | `fps` | frames over that duration |
| `frameMs` | `frame_*_ms` | the intervals: the frame time as the screen sees it |
| `over16ms`, `over33ms` | `frames_over_16_67_ms`, `frames_over_33_33_ms` | frames longer than 1/60 s and 1/30 s |
| `updateMs` | `update_*_ms` | the case's `update(dt)` |
| `drawMs` | `draw_*_ms` | the case's `draw(g)`: the JavaScript that records the drawing, not the drawing itself |
| `updateDrawMs` | `update_draw_*_ms` | the two, frame by frame |
| `renderMs` | `render_*_ms` | the render thread's drawing of the frame (see the limits) |
| `acquireMs` | `acquire_*_ms` | its part waiting for the window's next image: the vsync, or the GPU still drawing the previous frame |
| `uploadMs` | `upload_median_ms` | its part writing the textures, vertices and indices for the GPU |
| `encodeMs` | `encode_*_ms` | its part recording the draw calls and submitting them: their CPU cost |
| `presentMs` | `present_*_ms` | its part presenting the image |
| `batches` | `batches_median` | draw calls of the frame (a batch ends when the image, clip, blend or shader changes) |
| `nsPerOp` | `ns_per_op` | scenario `js` only: `updateMs.median` over the size, in ns |
| `framesWithoutTimes` | `frames_without_times` | frames kept whose render thread's times did not come (0 in a valid run) |
| `lost` | `frames_lost` | times overwritten before the bench read them (0 in a valid run) |

Each time is summed up as `count`, `mean`, `median`, `p95`, `p99`, `min`,
`max`:

- the median is the middle value (the mean of the two middle ones for an
  even count);
- p95 and p99 are the nearest rank: the value at rank ceil(p / 100 x n) of
  the sorted values, a value really measured, never interpolated;
- nothing measured gives `null` (an empty CSV field), never 0.

Each case also has a `summary`: the median, minimum and maximum over its
repetitions of the frame rate, the median and p99 frame time, and the median
times of `update`, `draw`, both, the drawing and `ns_per_op`.

## Files

`bench-<date>-<time>-<scenario>.json` holds everything:

- `format` (`"qjsfx-bench/2"`; version 1 had no parts of the drawing
  and no batches, and fewer CSV columns), `startedAt`, `finishedAt`,
  `label`;
- `parameters` (scenario, variants, sizes, warm-up, seconds, repetitions,
  seed) and `arguments` (the command line of the bench);
- `system`: what `sys/info` tells (see [system.md](system.md#the-machine-sysinfo)):
  the system and its version, the processor, the memory, the GPU, its
  driver as the back end gives it, the back end, the present mode really
  used and the refresh rate, the build's configuration and compiler;
- `window`: the size drawn and the display scale;
- `results`: per case, its parameters, its `checksum` (the same seed gives
  the same scene: the same number), its repetitions and its summary
  (`frames` too with `--raw`);
- `skipped`, `failures`.

The `.csv` beside it has one line per repetition, the machine repeated on
each line so that any line stands alone. The script adds the console of the
run (`.log`).

What the system does not tell is `null`, never a guess. The commit of the
repository is not recorded; note it in `--label` if it matters.

## Limits of the measures

- **The threads overlap.** The render thread draws a frame while the program
  builds the next one: a frame takes about the longer of the two, not their
  sum. `update` + `draw` near the frame time: the JavaScript limits; the
  drawing near it: the render thread or the GPU limits.
- **`renderMs` is not the GPU's time.** It is the wall time of the drawing on
  the render thread: the commands made and sent, the image presented, and
  every wait for the GPU or the vertical blank. With vsync it holds the wait
  for the screen (about 16.7 ms at 60 Hz, in `acquireMs`). Without vsync,
  `acquireMs` is the time the GPU still needed for the previous frame beyond
  the render thread's own work: it shows that the GPU limits, not the GPU's
  whole time. qjsfx does not measure the time of the GPU itself (no
  timestamp queries).
- **`draw` is not the drawing.** It times the JavaScript of the case, which
  records commands; the triangles are made and sent on the render thread.
- **The vsync.** With it (`--vsync`, present mode `fifo`), the frame rate
  stops at the refresh rate of the screen and says nothing of the margin.
  Without it, the system shows frames as fast as they come (`immediate` or
  `mailbox`, as the driver offers): the frame rate tells the cost, not what
  a player sees. The results say which mode was used.
- **The system and the driver.** The window is composed by the system: a
  window in front of it, a minimized window (its frames are not drawn: see
  `frames_without_times`), another program working, the power plan, a laptop
  on battery or hot (its processor slows down) all change the times. The
  scheduler can delay a thread at any time: the p99 and the max show it.
- **The garbage collector** runs when the allocations call for it: in the
  variants that allocate it lands in some frames, in the p95, p99 and max.
- **Fixed costs.** At small sizes, the time of a frame is mostly what any
  frame costs (presenting, the threads meeting); `performance.now()` itself
  costs a little, counted in the times of the case. Compare small sizes with
  care.
- **The display scale.** At 150 %, the window has 1920 x 1080 pixels: more to
  fill. The results give it (`window`).
- **The harness's own work** (reading `frameTimes()`, keeping the frames) is
  outside the times of the case, but in the frame.
- **No measure without a window.** Every case, the `js` ones too, runs in
  `qjsfx-run`, which needs a window and a WebGPU adapter. The `js` scenario
  does not depend on the GPU (its `draw` only clears), the others do
  (`needsGpu` in the results).

## Comparing results

Two results compare when they share:

- the machine (`system`): the same processor, memory, GPU, driver, back end,
  system version;
- the build: `config` `Release` (a Debug build is not optimized) and the
  same version of qjsfx;
- the parameters: scenario, variant, size, seconds, repetitions, seed;
- the conditions: the present mode, the window and its display scale, the
  power state, nothing else running, the window in front.

Compare the medians, and look at their spread over the repetitions (the
`summary`'s min and max): a difference smaller than that spread is not a
difference. Repeat a campaign to see how much it varies from one run to the
next. Results from two machines are not a comparison of qjsfx: if you show
them side by side, say what differs.

## Reading the results

- **Who limits a frame**: compare `update_draw_median_ms` and
  `render_median_ms` with `frame_median_ms`; in the drawing, a long
  `acquire` (without vsync) is the GPU, a long `encode` the CPU's draw
  calls, a long `upload` the data sent.
- **Sprites**: `draw` is the cost of the calls of `g.draw` in JavaScript;
  `encode` and `upload` the CPU's cost of drawing them; `acquire` the GPU.
  `textures-mixed` against `textures-sorted` shows what changing images
  between sprites costs (see `batches`); `large` against `static` and
  `small` shows the GPU's filling.
- **JavaScript**: `ns_per_op` from one variant to another shows where the
  engine is slow (calls, allocations, dictionaries...); from one size to
  another it shows the fixed costs and the garbage collector.
- **Interface**: `relayout` against `static` shows the cost of laying out the
  whole page for one change; `build` the cost of making components.
- **The frames over 16.67 ms and 33.33 ms** count the frames a player at 60
  or 30 frames per second would see late.

## Checks

`tests/run-tests.sh` runs `bench --self-test`: the statistics, the
generator, the arguments and the CSV on known values, then a short real run
of a case of each scenario whose results are checked for their shape and
their joins (every frame kept has the render thread's times, none lost, the
same checksum for the same seed). It checks the harness, never the speed of
qjsfx: no time is compared with a bound.
