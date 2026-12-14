/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The statistics of the benchmarks (doc/guide/benchmarks.md, "Metrics"):
//   - median: the middle value of the sorted values (the mean of the two
//     middle ones for an even count);
//   - p95, p99: the nearest rank: the value at rank ceil(p / 100 * n) of the
//     sorted values (1-based), a value really measured, never interpolated;
//   - an empty list gives null everywhere (nothing measured: never 0).

/**
 * A sorted copy of 'values' (numbers), ascending.
 */
export function sortedCopy(values) {
    // a Float64Array sorts by number (an Array would sort as text)
    return Float64Array.from(values).sort();
}

/**
 * The value at the nearest rank of percentile 'p' (0 < p <= 100) of
 * 'sorted' (ascending); null when empty.
 */
export function percentile(sorted, p) {
    if (sorted.length === 0) {
        return null;
    }

    const rank = Math.ceil((p / 100) * sorted.length);
    const index = Math.min(Math.max(rank, 1), sorted.length) - 1;
    return sorted[index];
}

/**
 * The median of 'sorted' (ascending); null when empty.
 */
export function median(sorted) {
    const count = sorted.length;
    if (count === 0) {
        return null;
    }

    const middle = Math.floor(count / 2);
    const isOdd = count % 2 === 1;
    return isOdd ? sorted[middle] : (sorted[middle - 1] + sorted[middle]) / 2;
}

/**
 * The mean of 'values'; null when empty.
 */
export function mean(values) {
    if (values.length === 0) {
        return null;
    }

    let sum = 0;

    for (const value of values) {
        sum += value;
    }

    return sum / values.length;
}

/**
 * How many of 'values' are above 'limit' (strictly).
 */
export function countAbove(values, limit) {
    let count = 0;

    for (const value of values) {
        if (value > limit) {
            count++;
        }
    }

    return count;
}

/**
 * The summary of a list of times (ms): { count, mean, median, p95, p99, min,
 * max } (null each when the list is empty, count 0).
 */
export function describe(values) {
    const sorted = sortedCopy(values);
    const count = sorted.length;
    const hasValues = count > 0;

    return {
        count,
        mean: mean(sorted),
        median: median(sorted),
        p95: percentile(sorted, 95),
        p99: percentile(sorted, 99),
        min: hasValues ? sorted[0] : null,
        max: hasValues ? sorted[count - 1] : null,
    };
}

/**
 * How a value varies from one repetition to the next: { median, min, max } of
 * 'values', the nulls left out (null each when none is left).
 */
export function spread(values) {
    const known = values.filter(value => value !== null);
    const sorted = sortedCopy(known);
    const hasValues = sorted.length > 0;

    return {
        median: median(sorted),
        min: hasValues ? sorted[0] : null,
        max: hasValues ? sorted[sorted.length - 1] : null,
    };
}
