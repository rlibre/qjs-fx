/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The benchmarks of qjsfx (doc/guide/benchmarks.md): scenarios (sprites,
// pure JavaScript, stdlib/ui) run by a harness that warms each case up,
// measures it over repetitions and writes the results (JSON, CSV). From the
// root of the repository:
//   bin/Release/qjsfx build examples/bench
//   bin/Release/qjsfx-run --no-vsync --exit --allow-write=results \
//       examples/bench/build/packages/bench-<build>.qjspkg --scenario all --out results
// or the whole campaign: tools/bench/run-bench.sh. Without arguments: the
// usage.
import { parseArguments, USAGE } from "./args.js";
import { Harness, planCases } from "./harness.js";
import { writeResults } from "./output.js";
import { jsScenario } from "./scenarios/js.js";
import { spritesScenario } from "./scenarios/sprites.js";
import { uiScenario } from "./scenarios/ui.js";
import { newSelfTest } from "./selftest.js";

// Every scenario, in the order "all" runs them.
const SCENARIOS = [jsScenario, spritesScenario, uiScenario];

// The harness that runs the frames.
let runner = null;

/**
 * The scenarios, their variants and default sizes, on the console.
 */
function printList() {
    for (const scenario of SCENARIOS) {
        const gpu = scenario.needsGpu ? "draws: depends on the GPU" : "JavaScript only";
        console.log(`${scenario.name} (${gpu}; sizes in ${scenario.unit}: ${scenario.defaultSizes.join(", ")})`);

        for (const variant of scenario.variants) {
            const limit = variant.maxSize === undefined ? "" : ` (up to ${variant.maxSize})`;
            console.log(`  ${variant.name}: ${variant.description}${limit}`);
        }
    }
}

/**
 * The end of a campaign: the results written when asked ('options.out'),
 * then the program ended: 0, 2 when a case failed, 1 when the files could
 * not be written.
 */
function finishCampaign(options, document) {
    // the skipped and failed cases said again, at the end
    for (const skipped of document.skipped) {
        console.log(`skipped ${skipped.scenario}/${skipped.variant} ${skipped.size}: ${skipped.reason}`);
    }

    for (const failure of document.failures) {
        console.log(`failed ${failure.scenario}/${failure.variant} ${failure.size} (${failure.phase}): ${failure.message}`);
    }

    // the files
    if (options.out !== null) {
        try {
            const paths = writeResults(options.out, document, new Date());
            console.log(`written ${paths.join(", ")}`);
        } catch (error) {
            console.error(`bench: cannot write the results: ${error.message}`);
            process.exit(1);
        }
    }

    process.exit(document.failures.length > 0 ? 2 : 0);
}

/**
 * The arguments read: the usage, the list, the self-test or a campaign; the
 * images and the font of the scenarios made.
 */
export function load() {
    const list = process.argv.slice(2);

    // no argument: the usage
    if (list.length === 0) {
        console.log(USAGE);
        process.exit(0);
    }

    // the options; wrong ones: the usage
    let options;
    try {
        options = parseArguments(list);
    } catch (error) {
        console.error(`bench: ${error.message}\n${USAGE}`);
        process.exit(1);
    }

    if (options.list) {
        printList();
        process.exit(0);
    }

    // what the scenarios draw with
    for (const scenario of SCENARIOS) {
        scenario.prepare?.();
    }

    // the self-test, or the cases asked for
    if (options.selfTest) {
        runner = newSelfTest(SCENARIOS);
        return;
    }

    let plan;
    try {
        plan = planCases(SCENARIOS, options);
    } catch (error) {
        console.error(`bench: ${error.message}`);
        process.exit(1);
    }

    runner = new Harness(options, plan, document => finishCampaign(options, document));
}

/**
 * The frame's work: the runner's.
 */
export function update(dt) {
    runner.update(dt);
}

/**
 * The frame's drawing: the runner's.
 */
export function draw(g) {
    runner.draw(g);
}
