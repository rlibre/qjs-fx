/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The harness: runs the cases (a variant of a scenario at a size) one after
// the other, frame by frame, and sums up their times. A case:
//   1. made (its data prepared: not measured), in the frame it starts;
//   2. warm-up: run for options.warmupS seconds, nothing kept;
//   3. options.reps repetitions of options.seconds seconds each, every frame
//      kept: the time of the case's update(dt) and draw(g) (performance.now,
//      around the case's code only), and the times the render thread
//      measured (frameTimes(): the interval between two frames drawn, the
//      drawing and its parts, the batches);
//   4. settle: run until the render thread's times of the last frame kept
//      have come (they come one or two frames late), then summed up.
// A case that throws is reported as a failure, and the next one runs.
import { frameTimes } from "qjsfx/graphics";
import { systemInfo } from "sys/info";
import { FORMAT } from "./output.js";
import { newRandom } from "./random.js";
import { countAbove, describe, spread } from "./stats.js";

// The frame times of 60 and 30 frames per second, ms: the frames over them
// are counted.
const FRAME_60_MS = 1000 / 60;
const FRAME_30_MS = 1000 / 30;

// The longest wait for the render thread's times after the last frame kept
// (a minimized window draws nothing: they never come), ms.
const SETTLE_LIMIT_MS = 2000;

// The phases of a case.
const WARMUP = "warmup";
const MEASURE = "measure";
const SETTLE = "settle";

/**
 * The cases the options ask for, in order: { cases: [{ scenario, variant,
 * size }], skipped: [{ scenario, variant, size, reason }] } (a size over the
 * variant's maxSize is skipped, and said). Throws an Error for a scenario or
 * a variant that does not exist.
 */
export function planCases(scenarios, options) {
    // the scenarios asked for; --variants and --sizes need one of them (the
    // variants' names and the sizes' units differ from one to the other)
    const isAll = options.scenario === "all";
    const chosen = isAll ? scenarios : scenarios.filter(scenario => scenario.name === options.scenario);
    if (chosen.length === 0) {
        throw new Error(`no scenario '${options.scenario}' (${scenarios.map(s => s.name).join(", ")}, all)`);
    }

    const narrowed = options.variants !== null || options.sizes !== null;
    if (isAll && narrowed) {
        throw new Error("--variants and --sizes need one scenario (--scenario sprites, js or ui)");
    }

    // each variant asked for, at each size
    const cases = [];
    const skipped = [];

    for (const scenario of chosen) {
        const names = options.variants ?? scenario.variants.map(variant => variant.name);
        const sizes = options.sizes ?? scenario.defaultSizes;

        for (const name of names) {
            const variant = scenario.variants.find(candidate => candidate.name === name);
            if (variant === undefined) {
                const known = scenario.variants.map(candidate => candidate.name).join(", ");
                throw new Error(`scenario ${scenario.name}: no variant '${name}' (${known})`);
            }

            for (const size of sizes) {
                const isTooLarge = variant.maxSize !== undefined && size > variant.maxSize;
                if (isTooLarge) {
                    const reason = `over the variant's limit of ${variant.maxSize} ${scenario.unit}`;
                    skipped.push({ scenario: scenario.name, variant: name, size, reason });
                    continue;
                }

                cases.push({ scenario, variant, size });
            }
        }
    }

    return { cases, skipped };
}

// The render thread's values of a frame summed up, as named by frameTimes():
// the drawing, its parts, its batches.
const RENDER_VALUES = ["renderMs", "acquireMs", "uploadMs", "encodeMs", "presentMs", "batches"];

/**
 * The sums of one repetition from its frames ('records': { frame, updateMs,
 * drawMs }) and the render thread's times ('times': frame number -> what
 * frameTimes() gave); 'size' and 'unit' give the cost of one operation when
 * the unit is "iterations" (the work is in update).
 */
export function summarizeRepetition(rep, records, times, lost, size, unit) {
    const updates = [];
    const draws = [];
    const updateDraws = [];
    const intervals = [];
    const renderValues = Object.fromEntries(RENDER_VALUES.map(name => [name, []]));
    let framesWithoutTimes = 0;

    // the program's times of each frame, and the render thread's when they
    // came (0: the first frame of the program, no interval)
    for (const record of records) {
        updates.push(record.updateMs);
        draws.push(record.drawMs);
        updateDraws.push(record.updateMs + record.drawMs);

        const time = times.get(record.frame);
        const hasTime = time !== undefined && time.intervalMs > 0;
        if (!hasTime) {
            framesWithoutTimes++;
            continue;
        }

        intervals.push(time.intervalMs);

        for (const name of RENDER_VALUES) {
            renderValues[name].push(time[name]);
        }
    }

    // the time the frames with an interval took, and their rate
    let totalMs = 0;

    for (const interval of intervals) {
        totalMs += interval;
    }

    const hasIntervals = intervals.length > 0;
    const updateMs = describe(updates);
    const isIterations = unit === "iterations" && updateMs.median !== null;

    return {
        rep,
        frames: records.length,
        durationS: hasIntervals ? totalMs / 1000 : null,
        fps: hasIntervals ? intervals.length / (totalMs / 1000) : null,
        frameMs: describe(intervals),
        over16ms: countAbove(intervals, FRAME_60_MS),
        over33ms: countAbove(intervals, FRAME_30_MS),
        updateMs,
        drawMs: describe(draws),
        updateDrawMs: describe(updateDraws),
        renderMs: describe(renderValues.renderMs),
        acquireMs: describe(renderValues.acquireMs),
        uploadMs: describe(renderValues.uploadMs),
        encodeMs: describe(renderValues.encodeMs),
        presentMs: describe(renderValues.presentMs),
        batches: describe(renderValues.batches),
        nsPerOp: isIterations ? (updateMs.median * 1e6) / size : null,
        framesWithoutTimes,
        lost,
    };
}

/**
 * How the repetitions of a case vary: the median, min and max of their main
 * values.
 */
export function summarizeCase(repetitions) {
    const pick = read => spread(repetitions.map(read));

    return {
        fps: pick(repetition => repetition.fps),
        frameMedianMs: pick(repetition => repetition.frameMs.median),
        frameP99Ms: pick(repetition => repetition.frameMs.p99),
        updateMedianMs: pick(repetition => repetition.updateMs.median),
        drawMedianMs: pick(repetition => repetition.drawMs.median),
        updateDrawMedianMs: pick(repetition => repetition.updateDrawMs.median),
        renderMedianMs: pick(repetition => repetition.renderMs.median),
        acquireMedianMs: pick(repetition => repetition.acquireMs.median),
        uploadMedianMs: pick(repetition => repetition.uploadMs.median),
        encodeMedianMs: pick(repetition => repetition.encodeMs.median),
        presentMedianMs: pick(repetition => repetition.presentMs.median),
        batchesMedian: pick(repetition => repetition.batches.median),
        nsPerOp: pick(repetition => repetition.nsPerOp),
    };
}

/**
 * A number for the console: 'digits' decimals, "-" for null.
 */
function shown(value, digits) {
    return value === null ? "-" : value.toFixed(digits);
}

/**
 * The line a case prints once summed up.
 */
export function summaryLine(result) {
    const summary = result.summary;
    const name = `${result.scenario}/${result.variant} ${result.size}`;
    const fps = `${shown(summary.fps.median, 1)} fps (${shown(summary.fps.min, 1)}..${shown(summary.fps.max, 1)})`;
    const frame = `frame ${shown(summary.frameMedianMs.median, 2)} ms p99 ${shown(summary.frameP99Ms.median, 2)}`;
    const js = `update ${shown(summary.updateMedianMs.median, 3)} draw ${shown(summary.drawMedianMs.median, 3)}`;
    const parts = `acquire ${shown(summary.acquireMedianMs.median, 3)} upload ${shown(summary.uploadMedianMs.median, 3)}`
                  + ` encode ${shown(summary.encodeMedianMs.median, 3)} present ${shown(summary.presentMedianMs.median, 3)}`;
    const render = `render ${shown(summary.renderMedianMs.median, 3)} (${parts}), ${shown(summary.batchesMedian.median, 0)} batches`;
    const perOp = summary.nsPerOp.median === null ? "" : `, ${shown(summary.nsPerOp.median, 1)} ns/op`;
    return `${name}: ${fps}, ${frame}, ${js}, ${render}${perOp}`;
}

/**
 * Runs the cases of a plan, frame by frame: the program's update(dt) and
 * draw(g) call its update and draw. Once every case is done, onDone(document)
 * is called with the results (format: output.js), once.
 */
export class Harness {
    /**
     * @param options the options (args.js)
     * @param plan what planCases returned
     * @param onDone called with the document of the results
     */
    constructor(options, plan, onDone) {
        this.options = options;
        this.cases = plan.cases;
        this.skipped = plan.skipped;
        this.onDone = onDone;
        this.next = 0;                  // index of the next case to start
        this.current = null;            // the case running; null: none
        this.times = new Map();         // frame number -> the render thread's times, till summed up
        this.pendingUpdateMs = 0;       // the case's update(dt) of this frame, ms
        this.results = [];
        this.failures = [];
        this.window = null;             // the window, as draw(g) saw it
        this.startedAt = new Date();
        this.finished = false;
    }

    /**
     * Each frame, first: the render thread's times kept, the case's
     * update(dt) run and timed.
     */
    update(dt) {
        // the times of the frames drawn since the last frame; the lost ones
        // counted against the repetition measured
        const drawn = frameTimes();

        for (const time of drawn.frames) {
            this.times.set(time.frame, time);
        }

        const current = this.current;
        if (current === null) {
            return;
        }

        current.lost[current.rep] = (current.lost[current.rep] ?? 0) + drawn.lost;

        // the case's update, timed alone
        const begin = performance.now();
        try {
            current.instance.update(dt);
        } catch (error) {
            this.fail(error);
            return;
        }

        this.pendingUpdateMs = performance.now() - begin;
    }

    /**
     * Each frame, then: a case started if none runs, its draw(g) run and
     * timed, the frame kept, the phase moved on.
     */
    draw(g) {
        this.window = { width: g.width, height: g.height, devicePixelRatio: g.devicePixelRatio };

        // all done: an empty frame while the results are written
        if (this.finished) {
            g.clear(0, 0, 0);
            return;
        }

        // a case to start (none left: the end)
        if (this.current === null) {
            this.startNext();
            if (this.current === null) {
                this.finish();
                g.clear(0, 0, 0);
                return;
            }
        }

        // the case's draw, timed alone
        const current = this.current;
        const begin = performance.now();
        try {
            current.instance.draw(g);
        } catch (error) {
            this.fail(error);
            return;
        }

        const drawMs = performance.now() - begin;
        this.advance(g.frameNumber, drawMs, performance.now());
    }

    /**
     * The next case of the plan made (its data prepared, from a generator
     * seeded by options.seed), in its warm-up; a case that cannot be made is
     * a failure, and the one after it is tried.
     */
    startNext() {
        while (this.current === null && this.next < this.cases.length) {
            const planned = this.cases[this.next];
            this.next++;

            const random = newRandom(this.options.seed);
            let instance;
            try {
                instance = planned.variant.create(planned.size, random);
            } catch (error) {
                this.recordFailure(planned, "create", error);
                continue;
            }

            this.current = {
                planned,
                instance,
                phase: WARMUP,
                phaseStart: performance.now(),
                rep: 0,
                records: [],          // per repetition (index rep - 1): { frame, updateMs, drawMs }
                lost: [],             // per repetition (index rep; 0: outside them): frames lost
                lastFrame: 0,         // the last frame kept
            };
            this.pendingUpdateMs = 0;
        }
    }

    /**
     * The frame 'frame' of the case running is done ('drawMs' its draw,
     * 'now' performance.now()): kept when measured, then the phase moved on
     * when its time is up.
     */
    advance(frame, drawMs, now) {
        const current = this.current;
        const elapsedMs = now - current.phaseStart;

        switch (current.phase) {
            case WARMUP: {
                // the warm-up over: the first repetition from the next frame
                if (elapsedMs >= this.options.warmupS * 1000) {
                    current.phase = MEASURE;
                    current.rep = 1;
                    current.records.push([]);
                    current.phaseStart = now;
                }

                break;
            }
            case MEASURE: {
                // the frame kept in its repetition
                const record = { frame, updateMs: this.pendingUpdateMs, drawMs };
                current.records[current.rep - 1].push(record);
                current.lastFrame = frame;

                // its time up: the next repetition, or the wait for the
                // render thread's times of the last frame
                const isRepetitionOver = elapsedMs >= this.options.seconds * 1000;
                const isLast = current.rep === this.options.reps;
                if (isRepetitionOver && !isLast) {
                    current.rep++;
                    current.records.push([]);
                    current.phaseStart = now;
                } else if (isRepetitionOver) {
                    current.phase = SETTLE;
                    current.phaseStart = now;
                }

                break;
            }
            case SETTLE: {
                // the times of the last frame kept have come, or will not
                const hasCome = this.times.has(current.lastFrame);
                if (hasCome || elapsedMs >= SETTLE_LIMIT_MS) {
                    this.finishCase();
                }

                break;
            }
            default: {
                break;
            }
        }
    }

    /**
     * The case running summed up into the results, its line printed; the
     * render thread's times it used dropped.
     */
    finishCase() {
        const current = this.current;
        const planned = current.planned;
        const scenario = planned.scenario;

        // each repetition, then how they vary
        const repetitions = current.records.map((records, index) => {
            const rep = index + 1;
            const lost = current.lost[rep] ?? 0;
            return summarizeRepetition(rep, records, this.times, lost, planned.size, scenario.unit);
        });

        const result = {
            scenario: scenario.name,
            variant: planned.variant.name,
            size: planned.size,
            unit: scenario.unit,
            description: planned.variant.description,
            needsGpu: scenario.needsGpu,
            checksum: current.instance.checksum(),
            repetitions,
            summary: summarizeCase(repetitions),
        };

        // every frame's times, when asked
        if (this.options.raw) {
            result.frames = this.rawFrames(current);
        }

        this.results.push(result);
        console.log(summaryLine(result));

        // the times used dropped (those of frames up to the last kept)
        for (const frame of this.times.keys()) {
            if (frame <= current.lastFrame) {
                this.times.delete(frame);
            }
        }

        this.closeCurrent();
    }

    /**
     * Every frame kept of a case, with the render thread's times (null when
     * they did not come).
     */
    rawFrames(current) {
        const frames = [];

        current.records.forEach((records, index) => {
            for (const record of records) {
                const time = this.times.get(record.frame);
                frames.push({
                    rep: index + 1,
                    frame: record.frame,
                    updateMs: record.updateMs,
                    drawMs: record.drawMs,
                    intervalMs: time?.intervalMs ?? null,
                    jsMs: time?.jsMs ?? null,
                    renderMs: time?.renderMs ?? null,
                    acquireMs: time?.acquireMs ?? null,
                    uploadMs: time?.uploadMs ?? null,
                    encodeMs: time?.encodeMs ?? null,
                    presentMs: time?.presentMs ?? null,
                    batches: time?.batches ?? null,
                });
            }
        });

        return frames;
    }

    /**
     * The case running threw 'error': a failure, the case dropped.
     */
    fail(error) {
        const current = this.current;
        this.recordFailure(current.planned, current.phase, error);
        this.closeCurrent();
    }

    /**
     * A failure of the case 'planned' in 'phase', said on the console.
     */
    recordFailure(planned, phase, error) {
        const failure = {
            scenario: planned.scenario.name,
            variant: planned.variant.name,
            size: planned.size,
            phase,
            message: String(error?.message ?? error),
        };

        this.failures.push(failure);
        console.log(`${failure.scenario}/${failure.variant} ${failure.size}: FAILED (${phase}): ${failure.message}`);
    }

    /**
     * The case running released (its own resources), none running.
     */
    closeCurrent() {
        const instance = this.current.instance;
        this.current = null;
        instance.dispose?.();
    }

    /**
     * Every case done: the document of the results to onDone, once.
     */
    finish() {
        this.finished = true;
        const options = this.options;

        const document = {
            format: FORMAT,
            startedAt: this.startedAt.toISOString(),
            finishedAt: new Date().toISOString(),
            label: options.label,
            parameters: {
                scenario: options.scenario,
                variants: options.variants,
                sizes: options.sizes,
                warmupS: options.warmupS,
                seconds: options.seconds,
                reps: options.reps,
                seed: options.seed,
                raw: options.raw,
            },
            arguments: process.argv.slice(2),
            system: systemInfo(),
            window: this.window,
            versions: process.versions,
            results: this.results,
            skipped: this.skipped,
            failures: this.failures,
        };

        this.onDone(document);
    }
}
