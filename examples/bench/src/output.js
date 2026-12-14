/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The results written: a JSON document (everything) and a CSV file (one line
// per repetition, the machine repeated on each line so that any line stands
// alone). A value not known is null in the JSON and an empty field in the
// CSV, never a guess. Format: doc/guide/benchmarks.md.
import { mkdirSync, writeFileSync } from "sys/fs";

// The version of the format of the files (the "format" of the JSON). 2
// (2026-12-14): the parts of the drawing and the batches added, columns of
// the CSV after render_p95_ms.
export const FORMAT = "qjsfx-bench/2";

// The columns of the CSV: their names, and how each is read from a line
// { result, repetition, document }.
const COLUMNS = [
    ["scenario", line => line.result.scenario],
    ["variant", line => line.result.variant],
    ["size", line => line.result.size],
    ["unit", line => line.result.unit],
    ["rep", line => line.repetition.rep],
    ["reps", line => line.document.parameters.reps],
    ["seed", line => line.document.parameters.seed],
    ["warmup_s", line => line.document.parameters.warmupS],
    ["seconds_s", line => line.document.parameters.seconds],
    ["duration_s", line => line.repetition.durationS],
    ["frames", line => line.repetition.frames],
    ["fps", line => line.repetition.fps],
    ["frame_mean_ms", line => line.repetition.frameMs.mean],
    ["frame_median_ms", line => line.repetition.frameMs.median],
    ["frame_p95_ms", line => line.repetition.frameMs.p95],
    ["frame_p99_ms", line => line.repetition.frameMs.p99],
    ["frame_max_ms", line => line.repetition.frameMs.max],
    ["frames_over_16_67_ms", line => line.repetition.over16ms],
    ["frames_over_33_33_ms", line => line.repetition.over33ms],
    ["update_median_ms", line => line.repetition.updateMs.median],
    ["update_p95_ms", line => line.repetition.updateMs.p95],
    ["update_p99_ms", line => line.repetition.updateMs.p99],
    ["draw_median_ms", line => line.repetition.drawMs.median],
    ["draw_p95_ms", line => line.repetition.drawMs.p95],
    ["draw_p99_ms", line => line.repetition.drawMs.p99],
    ["update_draw_median_ms", line => line.repetition.updateDrawMs.median],
    ["update_draw_p95_ms", line => line.repetition.updateDrawMs.p95],
    ["update_draw_p99_ms", line => line.repetition.updateDrawMs.p99],
    ["render_median_ms", line => line.repetition.renderMs.median],
    ["render_p95_ms", line => line.repetition.renderMs.p95],
    ["acquire_median_ms", line => line.repetition.acquireMs.median],
    ["acquire_p95_ms", line => line.repetition.acquireMs.p95],
    ["upload_median_ms", line => line.repetition.uploadMs.median],
    ["encode_median_ms", line => line.repetition.encodeMs.median],
    ["encode_p95_ms", line => line.repetition.encodeMs.p95],
    ["present_median_ms", line => line.repetition.presentMs.median],
    ["present_p95_ms", line => line.repetition.presentMs.p95],
    ["batches_median", line => line.repetition.batches.median],
    ["ns_per_op", line => line.repetition.nsPerOp],
    ["frames_without_times", line => line.repetition.framesWithoutTimes],
    ["frames_lost", line => line.repetition.lost],
    ["checksum", line => line.result.checksum],
    ["present_mode", line => line.document.system.display.presentMode],
    ["refresh_hz", line => line.document.system.display.refreshRate],
    ["window", line => `${line.document.window.width}x${line.document.window.height}@${line.document.window.devicePixelRatio}`],
    ["gpu", line => line.document.system.gpu?.device ?? null],
    ["gpu_driver", line => line.document.system.gpu?.driver ?? null],
    ["backend", line => line.document.system.gpu?.backend ?? null],
    ["cpu", line => line.document.system.cpu.name],
    ["cpu_threads", line => line.document.system.cpu.logicalCores],
    ["memory_mb", line => line.document.system.memory.totalMB],
    ["os", line => line.document.system.os.name],
    ["os_version", line => line.document.system.os.version],
    ["build_config", line => line.document.system.build.config],
    ["qjsfx", line => line.document.system.build.qjsfx],
    ["label", line => line.document.label],
    ["started_at", line => line.document.startedAt],
];

/**
 * A field of the CSV (RFC 4180): empty for null or undefined; quoted, its
 * quotes doubled, when it holds a comma, a quote or a line break.
 */
export function csvField(value) {
    if (value === null || value === undefined) {
        return "";
    }

    const text = String(value);
    const needsQuotes = /[",\r\n]/.test(text);
    return needsQuotes ? `"${text.replace(/"/g, '""')}"` : text;
}

/**
 * The CSV of a document: a line of names, then a line per repetition of each
 * result ("\r\n" between lines, as RFC 4180).
 */
export function toCsv(document) {
    const lines = [COLUMNS.map(column => column[0]).join(",")];

    for (const result of document.results) {
        for (const repetition of result.repetitions) {
            const line = { result, repetition, document };
            const fields = COLUMNS.map(column => csvField(column[1](line)));
            lines.push(fields.join(","));
        }
    }

    return lines.join("\r\n") + "\r\n";
}

/**
 * "20261214-094512": the local date and time of 'date', for a file name.
 */
export function timestampName(date) {
    const pad = number => String(number).padStart(2, "0");
    const day = `${date.getFullYear()}${pad(date.getMonth() + 1)}${pad(date.getDate())}`;
    const time = `${pad(date.getHours())}${pad(date.getMinutes())}${pad(date.getSeconds())}`;
    return `${day}-${time}`;
}

/**
 * Writes 'document' into the folder 'out' (made when missing) as
 * bench-<time>-<scenario>.json and .csv; returns their paths. Throws the
 * error of sys/fs (a refused access says how to grant it).
 */
export function writeResults(out, document, date) {
    const base = `${out}/bench-${timestampName(date)}-${document.parameters.scenario}`;
    const jsonPath = `${base}.json`;
    const csvPath = `${base}.csv`;

    mkdirSync(out, { recursive: true });
    writeFileSync(jsonPath, JSON.stringify(document, null, 2) + "\n");
    writeFileSync(csvPath, toCsv(document));
    return [jsonPath, csvPath];
}
