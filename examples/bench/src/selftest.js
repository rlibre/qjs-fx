/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The check of the harness (--self-test, run by tests/run-tests.sh): the
// statistics, the generator, the arguments and the CSV on known values,
// then a short real run of a case of each scenario (and one twice, for the
// checksum of a seed), whose results are checked for their shape and their
// joins (every frame kept has the render thread's times). It checks the
// harness, not the speed of qjsfx: no time is compared with a bound. Prints
// "bench: p/t passed" and ends with 0, or the failures and 1.
import { DEFAULTS, parseArguments } from "./args.js";
import { Harness, planCases, summarizeRepetition } from "./harness.js";
import { csvField, toCsv } from "./output.js";
import { newRandom } from "./random.js";
import { countAbove, describe, median, percentile, sortedCopy, spread } from "./stats.js";

// The checks counted, and the failures.
let total = 0;
let passed = 0;

/**
 * A check: 'label' passes when 'condition' holds; else 'why' is printed.
 */
function check(label, condition, why = "") {
    total++;
    if (condition) {
        passed++;
        return;
    }

    console.log(`FAIL bench: ${label}${why === "" ? "" : `: ${why}`}`);
}

/**
 * A check that 'actual' is 'expected' (=== for numbers and texts, the same
 * JSON else).
 */
function equal(label, actual, expected) {
    const isSame = actual === expected || JSON.stringify(actual) === JSON.stringify(expected);
    check(label, isSame, `${JSON.stringify(actual)} instead of ${JSON.stringify(expected)}`);
}

/**
 * A check that 'action' throws an Error whose message holds 'part'.
 */
function throws(label, action, part) {
    let message = null;
    try {
        action();
    } catch (error) {
        message = String(error.message);
    }

    check(label, message !== null && message.includes(part), `message: ${message}`);
}

/**
 * The statistics on known lists.
 */
function checkStatistics() {
    const hundred = sortedCopy(Array.from({ length: 100 }, (_, i) => 100 - i));
    equal("sorted by number", Array.from(sortedCopy([10, 9, 100])), [9, 10, 100]);
    equal("p95 of 1..100", percentile(hundred, 95), 95);
    equal("p99 of 1..100", percentile(hundred, 99), 99);
    equal("p100 of 1..100", percentile(hundred, 100), 100);
    equal("p95 of 3 values: the largest", percentile(sortedCopy([1, 2, 3]), 95), 3);
    equal("median of an odd count", median(sortedCopy([3, 1, 2])), 2);
    equal("median of an even count", median(sortedCopy([4, 1, 3, 2])), 2.5);
    equal("nothing measured: null, not 0", percentile(sortedCopy([]), 95), null);

    const described = describe([4, 1, 3, 2]);
    equal("describe", described, { count: 4, mean: 2.5, median: 2.5, p95: 4, p99: 4, min: 1, max: 4 });
    equal("describe nothing", describe([]).median, null);
    equal("countAbove is strict", countAbove([16, 17, 1000 / 60], 1000 / 60), 1);
    equal("spread leaves the nulls out", spread([3, null, 1, 2]), { median: 2, min: 1, max: 3 });
}

/**
 * The generator: the same sequence for the same seed, in [0, 1).
 */
function checkRandom() {
    const first = newRandom(42);
    const second = newRandom(42);
    const other = newRandom(43);
    const values = Array.from({ length: 1000 }, () => first());
    const again = Array.from({ length: 1000 }, () => second());
    const others = Array.from({ length: 1000 }, () => other());

    equal("same seed, same sequence", again, values);
    check("another seed, another sequence", JSON.stringify(others) !== JSON.stringify(values));
    check("in [0, 1)", values.every(value => value >= 0 && value < 1));
    check("spread over [0, 1)", Math.min(...values) < 0.01 && Math.max(...values) > 0.99);
}

/**
 * The arguments: defaults, every option, the refusals.
 */
function checkArguments() {
    equal("no argument: the defaults", parseArguments([]), DEFAULTS);

    const options = parseArguments(["--scenario", "js", "--variants", "loop,math", "--sizes", "10,20",
                                     "--warmup", "0.5", "--seconds", "3", "--reps", "5", "--seed", "9",
                                     "--out", "results", "--label", "a, b", "--raw"]);
    equal("scenario", options.scenario, "js");
    equal("variants", options.variants, ["loop", "math"]);
    equal("sizes", options.sizes, [10, 20]);
    equal("times", [options.warmupS, options.seconds, options.reps, options.seed], [0.5, 3, 5, 9]);
    equal("out, label, raw", [options.out, options.label, options.raw], ["results", "a, b", true]);

    throws("reps 0 refused", () => parseArguments(["--reps", "0"]), "--reps");
    throws("reps 1.5 refused", () => parseArguments(["--reps", "1.5"]), "integer");
    throws("seconds not a number", () => parseArguments(["--seconds", "x"]), "--seconds");
    throws("an empty size", () => parseArguments(["--sizes", "10,,20"]), "--sizes");
    throws("unknown argument", () => parseArguments(["--fast"]), "unknown argument '--fast'");
    throws("an option without its value", () => parseArguments(["--out"]), "need a value");
}

/**
 * The CSV fields (RFC 4180).
 */
function checkCsv() {
    equal("plain field", csvField("abc"), "abc");
    equal("null: empty", csvField(null), "");
    equal("comma: quoted", csvField("a,b"), "\"a,b\"");
    equal("quote: doubled", csvField("say \"hi\""), "\"say \"\"hi\"\"\"");
    equal("number", csvField(1.5), "1.5");
}

/**
 * The sums of a repetition on frames made up.
 */
function checkSummary() {
    // frames 1..5; the render thread's times of 1..4 only (5: not come)
    const records = [1, 2, 3, 4, 5].map(frame => ({ frame, updateMs: 1, drawMs: 2 }));
    const times = new Map();
    [10, 20, 30, 40].forEach((intervalMs, index) => {
        const parts = { acquireMs: 1, uploadMs: 0.5, encodeMs: 2, presentMs: 1 };
        times.set(index + 1, { frame: index + 1, intervalMs, jsMs: 3, renderMs: 5, ...parts, batches: index + 1 });
    });

    const summary = summarizeRepetition(1, records, times, 0, 1000, "iterations");
    equal("frames", summary.frames, 5);
    equal("frames without the render thread's times", summary.framesWithoutTimes, 1);
    equal("duration: the intervals", summary.durationS, 0.1);
    equal("fps: frames over their intervals", summary.fps, 40);
    equal("frame median", summary.frameMs.median, 25);
    equal("frames over 16.67 ms", summary.over16ms, 3);
    equal("frames over 33.33 ms", summary.over33ms, 1);
    equal("update + draw", summary.updateDrawMs.median, 3);
    equal("render parts", [summary.acquireMs.median, summary.uploadMs.median, summary.encodeMs.median,
                           summary.presentMs.median], [1, 0.5, 2, 1]);
    equal("batches", summary.batches.median, 2.5);
    equal("ns per operation: 1 ms over 1000", summary.nsPerOp, 1000);
    equal("not iterations: no ns per operation", summarizeRepetition(1, records, times, 0, 1000, "sprites").nsPerOp,
          null);
}

/**
 * The plans: names refused, sizes over a limit skipped.
 */
function checkPlans(scenarios) {
    const options = { ...DEFAULTS };
    throws("unknown scenario", () => planCases(scenarios, { ...options, scenario: "gpu" }), "no scenario 'gpu'");
    throws("unknown variant", () => planCases(scenarios, { ...options, scenario: "js", variants: ["x"] }),
           "no variant 'x'");
    throws("variants with all", () => planCases(scenarios, { ...options, variants: ["loop"] }), "need one scenario");

    const plan = planCases(scenarios, { ...options, scenario: "sprites", variants: ["large"], sizes: [10, 30000] });
    equal("a size over the limit: skipped", plan.cases.length, 1);
    equal("and said", plan.skipped.map(skipped => skipped.size), [30000]);
}

/**
 * The real run's document: its shape, the joins, the checksums.
 */
function checkDocument(document) {
    equal("results: one per case", document.results.length, 4);
    equal("no failure", document.failures, []);
    check("the system", document.system.build.config !== null && document.system.os.name !== null);
    check("the window", document.window !== null && document.window.width > 0);
    check("the present mode", document.system.display.presentMode !== null);

    for (const result of document.results) {
        const name = `${result.scenario}/${result.variant}`;
        equal(`${name}: repetitions`, result.repetitions.length, 2);

        for (const repetition of result.repetitions) {
            check(`${name}: frames measured`, repetition.frames > 0);
            equal(`${name}: every frame with the render thread's times`, repetition.framesWithoutTimes, 0);
            equal(`${name}: none lost`, repetition.lost, 0);
            equal(`${name}: render times joined`, repetition.renderMs.count, repetition.frames);
            equal(`${name}: render parts joined`, repetition.encodeMs.count, repetition.frames);
            check(`${name}: a frame rate`, repetition.fps > 0);

            // the parts within the drawing (its clock read around them: a
            // little more), at least one batch (the clear has none: the
            // sprites and the interface have)
            const parts = repetition.acquireMs.median + repetition.uploadMs.median + repetition.encodeMs.median
                          + repetition.presentMs.median;
            check(`${name}: parts within the drawing`, parts <= repetition.renderMs.max + 0.01,
                  `${parts} > ${repetition.renderMs.max}`);
            const hasBatches = result.scenario === "js" || repetition.batches.min >= 1;
            check(`${name}: batches`, hasBatches, `${repetition.batches.min}`);
        }
    }

    // one image, still sprites: every sprite in one batch
    equal("sprites/static 100: one batch", document.results[1].repetitions[0].batches.median, 1);

    // js/loop at 1000: 0 + 1 + ... + 999; the same scene twice for one seed
    equal("js/loop checksum", document.results[0].checksum, 499500);
    equal("same seed, same scene", document.results[2].checksum, document.results[1].checksum);

    // the CSV: a line of names, then a line per repetition, as many fields
    const lines = toCsv(document).trimEnd().split("\r\n");
    equal("CSV lines", lines.length, 1 + 4 * 2);
    const fieldCount = lines[0].split(",").length;
    check("CSV fields", lines.every(line => line.split(",").length === fieldCount));
}

/**
 * The checks on known values now; the harness for the short run, which
 * checks its document and ends the program.
 */
export function newSelfTest(scenarios) {
    checkStatistics();
    checkRandom();
    checkArguments();
    checkCsv();
    checkSummary();
    checkPlans(scenarios);

    // a case of each scenario, the sprites twice (the same seed)
    const find = (scenarioName, variantName) => {
        const scenario = scenarios.find(candidate => candidate.name === scenarioName);
        const variant = scenario.variants.find(candidate => candidate.name === variantName);
        return { scenario, variant };
    };

    const cases = [
        { ...find("js", "loop"), size: 1000 },
        { ...find("sprites", "static"), size: 100 },
        { ...find("sprites", "static"), size: 100 },
        { ...find("ui", "static"), size: 10 },
    ];

    const options = { ...DEFAULTS, warmupS: 0.2, seconds: 0.3, reps: 2, seed: 7 };
    return new Harness(options, { cases, skipped: [] }, document => {
        checkDocument(document);
        console.log(`bench: ${passed}/${total} passed`);
        process.exit(passed === total ? 0 : 1);
    });
}
