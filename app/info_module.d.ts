/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * The machine the program runs on, for measures that must say where they
 * were made (the benchmarks). What the system does not tell is `null`,
 * never a guess. In qjsfx-run and the player (not in the qjsfx tool).
 *
 * @example
 * import { systemInfo } from "sys/info";
 * const info = systemInfo();
 * console.log(info.gpu?.device, info.gpu?.backend, info.display.presentMode);
 *
 * @module sys/info
 */
declare module "sys/info" {
    /**
     * What `systemInfo` tells.
     */
    interface SystemInfo {
        os: {
            /** As SDL names it: "Windows", "Linux", "macOS"... */
            name: string | null;
            /**
             * Windows: "major.minor.build" ("10.0.26100"); elsewhere the
             * kernel's release (uname).
             */
            version: string | null;
        };
        cpu: {
            /** As the processor gives it (x86 only), e.g. "AMD Ryzen 7 5800X 8-Core Processor". */
            name: string | null;
            /** Logical cores (threads of the hardware). */
            logicalCores: number | null;
        };
        memory: {
            /** The RAM of the machine, MiB. */
            totalMB: number | null;
        };
        /** The GPU WebGPU chose, as its adapter tells it; null: none. */
        gpu: {
            device: string | null;
            vendor: string | null;
            architecture: string | null;
            /**
             * What the back end says of its driver (wgpu's adapter
             * "description"): often empty on Direct3D 12, then null.
             */
            driver: string | null;
            /** PCI ids. */
            vendorId: number | null;
            deviceId: number | null;
            adapterType: "discrete" | "integrated" | "cpu" | null;
            /** The WebGPU back end in use. */
            backend: "d3d12" | "d3d11" | "vulkan" | "metal" | "opengl" | "opengles" | null;
        } | null;
        /**
         * How the frames are shown, as of the program's window (read it once
         * the first frame was drawn: before, the previous program's).
         */
        display: {
            /** "fifo": waits for the vertical blank; "immediate" or "mailbox": does not. */
            presentMode: "fifo" | "fifo-relaxed" | "immediate" | "mailbox" | null;
            /** The refresh rate of the window's screen, Hz. */
            refreshRate: number | null;
        };
        /** How this qjsfx was built. */
        build: {
            /** "Release", "Debug" or "Profile" (premake5.lua). */
            config: string | null;
            /** E.g. "gcc 14.2.0". */
            compiler: string | null;
            /** The processor it was built for: "x86_64", "x86", "arm64". */
            architecture: string | null;
            /** As process.versions. */
            qjsfx: string;
            quickjs: string;
        };
    }

    /**
     * The machine, read now (each call reads it again).
     */
    function systemInfo(): SystemInfo;
}
