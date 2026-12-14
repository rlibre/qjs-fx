/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The arguments of the benchmarks (after the package on the command line of
// qjsfx-run): see USAGE.

export const USAGE = `usage: qjsfx-run [options] bench.qjspkg [arguments]
  --scenario NAME     sprites, js, ui or all (default all)
  --variants A,B      the variants of the scenario (default: all of them)
  --sizes N,M         the sizes (objects, iterations, components; default: the scenario's)
  --warmup S          seconds run before measuring each case (default 1)
  --seconds S         seconds of each repetition (default 2)
  --reps N            repetitions of each case (default 3)
  --seed N            seed of the random scenes (default 1)
  --out FOLDER        write the results there (JSON and CSV); needs qjsfx-run --allow-write=FOLDER
  --label TEXT        a label kept in the results (the machine, the conditions)
  --raw               keep the times of every frame in the JSON
  --list              print the scenarios, their variants and sizes, and stop
  --self-test         check the harness (the automatic tests), and stop
Without arguments: this text.`;

// The values without arguments.
export const DEFAULTS = {
    scenario: "all",
    variants: null,         // null: every variant of the scenario
    sizes: null,            // null: the scenario's
    warmupS: 1,
    seconds: 2,
    reps: 3,
    seed: 1,
    out: null,              // null: no file, the summary on the console only
    label: null,
    raw: false,
    list: false,
    selfTest: false,
};

/**
 * A number of option 'name' from 'text': finite, at least 'minimum', an
 * integer when 'isInteger'; throws an Error that says what is wrong.
 */
function readNumber(name, text, minimum, isInteger) {
    const value = Number(text);
    const isValid = text !== undefined && text.trim() !== "" && Number.isFinite(value) && value >= minimum;
    const isWhole = !isInteger || Number.isInteger(value);
    if (!isValid || !isWhole) {
        const kind = isInteger ? "an integer" : "a number";
        throw new Error(`${name}: ${kind} of at least ${minimum} expected, got '${text ?? ""}'`);
    }

    return value;
}

/**
 * A list "a,b,c" of option 'name' (empty items refused).
 */
function readList(name, text) {
    const items = (text ?? "").split(",").map(item => item.trim());
    const hasEmpty = items.some(item => item === "");
    if (hasEmpty) {
        throw new Error(`${name}: a list 'a,b,c' expected, got '${text ?? ""}'`);
    }

    return items;
}

/**
 * The options of 'list' (the arguments after the package), over DEFAULTS;
 * throws an Error naming the argument that is wrong.
 */
export function parseArguments(list) {
    const options = { ...DEFAULTS };

    for (let i = 0; i < list.length; i++) {
        const name = list[i];
        const value = list[i + 1];

        switch (name) {
            case "--scenario": {
                options.scenario = value ?? "";
                i++;
                break;
            }
            case "--variants": {
                options.variants = readList(name, value);
                i++;
                break;
            }
            case "--sizes": {
                options.sizes = readList(name, value).map(item => readNumber(name, item, 1, true));
                i++;
                break;
            }
            case "--warmup": {
                options.warmupS = readNumber(name, value, 0, false);
                i++;
                break;
            }
            case "--seconds": {
                options.seconds = readNumber(name, value, 0.05, false);
                i++;
                break;
            }
            case "--reps": {
                options.reps = readNumber(name, value, 1, true);
                i++;
                break;
            }
            case "--seed": {
                options.seed = readNumber(name, value, 0, true);
                i++;
                break;
            }
            case "--out": {
                options.out = value ?? "";
                i++;
                break;
            }
            case "--label": {
                options.label = value ?? "";
                i++;
                break;
            }
            case "--raw": {
                options.raw = true;
                break;
            }
            case "--list": {
                options.list = true;
                break;
            }
            case "--self-test": {
                options.selfTest = true;
                break;
            }
            default: {
                throw new Error(`unknown argument '${name}'`);
            }
        }
    }

    // an option given without its value
    if (options.scenario === "" || options.out === "" || options.label === "") {
        throw new Error("--scenario, --out and --label need a value");
    }

    return options;
}
