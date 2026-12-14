/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx.

// Command line of the qjsfx tool (every command but '--version', handled in
// C++: tool/main.cpp).
//
// Status messages go to stderr; stdout carries the results.
import * as fs from "sys/fs";
import { join, resolve } from "stdlib/path";
import { qjsfxVersion } from "sys/compiler";
import { build, buildForExecutable } from "qjsfx:build";
import { warningText } from "qjsfx:compile";
import { makeLibrary } from "qjsfx:library";
import { loadProject } from "qjsfx:project";
import { Device } from "qjsfx:device";
import { upload, reducePackage } from "qjsfx:deploy";
import { KIND, KEY, STREAM } from "qjsfx:protocol";
import { PackageIndex } from "qjsfx:debuginfo";
import { CdpServer } from "qjsfx:cdp";
import { makeExecutable } from "qjsfx:executable";
import { writeTypings } from "qjsfx:typings";
import { pluginTypingsFile } from "qjsfx:plugins";

// The port qjsfx-run listens on for the tool (on 127.0.0.1), by default.
const AGENT_PORT = 5555;

const HELP = `usage: qjsfx <command> [arguments]

commands:
  build [directory] [--executable]     compile the project (qjsfx.json) into a .qjspkg,
                                       which qjsfx-run runs: qjsfx-run <package.qjspkg>;
                                       --executable: the game as ONE executable file
                                       instead, build/<name>[.exe] in the project
                                       (no .qjspkg, no debug information nor sources);
                                       first writes the typings of the API for VS Code
                                       (.qjsfx/types, and a jsconfig.json if none)
  mklib [directory] [--output <file>]  compile a library project into a .qjslib
  run [directory]                      build the project, send it to qjsfx-run (started
                                       by hand, on this machine) and run it there; shows
                                       its output until it ends (or Ctrl+C)
      --agent-port <port>              the port of qjsfx-run (default ${AGENT_PORT})
  debug [directory]                    build the project, send it to qjsfx-run and run
                                       it, then serve the debugger to VS Code ("node"
                                       attach, 127.0.0.1) until qjsfx-run goes away
      --agent-port <port>              the port of qjsfx-run (default ${AGENT_PORT})
      --port <port>                    the port of the debugger (default: "debugPort"
                                       of qjsfx.json, 9339)
      --restart                        start the program when VS Code attaches (its
                                       start can be debugged; Restart of VS Code
                                       starts it again)
  exec <script.js> [arguments]         run a script of the repository's tools: an ES
                                       module that exports main(args), run by the tool
                                       with everything allowed (tools/opencv/generate.js)
  help                                 this help
  --version                            versions of qjsfx and QuickJS`;

/**
 * '--name value' options and '--flag' flags; everything else is positional.
 */
function parseArguments(args, { values = [], flags = [] }) {
    const options = {};
    const positional = [];

    for (let i = 0; i < args.length; i++) {
        // not an option: positional
        const arg = args[i];
        if (!arg.startsWith("--")) {
            positional.push(arg);
            continue;
        }

        // an option with a value (the next argument, skipped), or a flag
        const name = arg.slice(2);
        if (values.includes(name)) {
            if (i + 1 >= args.length) {
                throw new Error(`${arg} needs a value`);
            }

            options[name] = args[++i];
        } else if (flags.includes(name)) {
            options[name] = true;
        } else {
            throw new Error(`unknown option ${arg}`);
        }
    }

    return { options, positional };
}

/**
 * A status message, on stderr.
 */
function status(text) {
    console.error(`qjsfx: ${text}`);
}

/**
 * Compile warnings on stderr, like a compiler: "file:line:column: warning: text".
 * They do not make the command fail.
 */
function printWarnings(warnings) {
    for (const warning of warnings) {
        console.error(`${warning.file}:${warning.line}:${warning.column}: warning: ${warningText(warning)}`);
    }
}

/**
 * A warning in a frame of stars, on stderr: hard to miss among the lines of
 * a build ('lines': its text, line by line).
 */
function framedWarning(lines) {
    const width = Math.max(...lines.map(line => line.length)) + 4;
    const border = "*".repeat(width);
    status(border);

    for (const line of lines) {
        status(`* ${line.padEnd(width - 4)} *`);
    }

    status(border);
}

/**
 * The typings of the API written in the project in 'directory', for VS Code
 * (qjsfx:typings), FIRST: also when the build fails after. A configuration
 * of the project that hides them, or a failure to write them, is a framed
 * warning, never a failed build.
 */
function writeProjectTypings(directory) {
    // the project's output folder, left out of the configuration written,
    // and its plugins; a project that cannot be read fails in the build,
    // said there
    let project;
    try {
        project = loadProject(directory);
    } catch {
        return;
    }

    try {
        const result = writeTypings(directory, project.output, project.plugins);
        if (result.configWritten !== null) {
            status(`wrote ${result.configWritten} (the typings of qjsfx for VS Code)`);
        }

        if (result.warning !== null) {
            const fix = result.fix !== null ? [`    ${result.fix}`] : [];
            framedWarning(["warning: VS Code will not see the typings of qjsfx:", result.warning, ...fix]);
        }

        for (const name of result.missingPlugins) {
            framedWarning([`warning: no typings for the plugin '${name}' (${pluginTypingsFile(name)})`]);
        }
    } catch (error) {
        framedWarning([`warning: the typings of qjsfx could not be written: ${error.message}`]);
    }
}

/**
 * Says the warnings and the notes of a build (build(), buildForExecutable()).
 */
function reportBuild(result) {
    printWarnings(result.warnings);

    for (const note of result.notes) {
        status(note);
    }
}

/**
 * The last line of qjsfx build and qjsfx mklib: the version of qjsfx and the
 * time the command took, in seconds ('start': Date.now() when it began).
 */
function printVersionAndTime(start) {
    const seconds = (Date.now() - start) / 1000;
    console.log(`  qjsfx ${qjsfxVersion}, ${seconds.toFixed(2)} s`);
}

/**
 * qjsfx build: the package of the project; with --executable the game as
 * one executable instead (its package, without debug information nor
 * sources, appended to the player; no .qjspkg written).
 */
function buildCommand(args) {
    // the whole command is timed, the typings included
    const start = Date.now();

    const { options, positional } = parseArguments(args, { flags: ["executable"] });
    if (positional.length > 1) {
        throw new Error("usage: qjsfx build [directory] [--executable]");
    }

    // the typings first
    const directory = positional[0] ?? ".";
    writeProjectTypings(directory);

    // the executable, if asked
    if (options.executable) {
        const result = buildForExecutable(directory);
        reportBuild(result);
        const executable = makeExecutable(result.project, result.archive, result.icon);
        console.log(`built ${executable.file}`);
        console.log(`  ${result.scriptCount} module(s), ${executable.size} bytes, build ${result.buildId.slice(0, 12)}`);
        printVersionAndTime(start);
        return 0;
    }

    // else the package
    const result = build(directory);
    reportBuild(result);
    console.log(`built ${result.file}`);
    console.log(`  ${result.scriptCount} module(s), ${result.size} bytes, build ${result.buildId.slice(0, 12)}`);
    printVersionAndTime(start);
    return 0;
}

/**
 * qjsfx mklib: the .qjslib of a library project.
 */
function mklibCommand(args) {
    // the whole command is timed
    const start = Date.now();

    const { options, positional } = parseArguments(args, { values: ["output"] });
    if (positional.length > 1) {
        throw new Error("usage: qjsfx mklib [directory] [--output <file>]");
    }

    const result = makeLibrary(positional[0] ?? ".", options.output);
    printWarnings(result.warnings);
    console.log(`built ${result.file}`);
    console.log(`  library ${result.name} ${result.version}, ${result.moduleCount} module(s), ${result.size} bytes`);
    printVersionAndTime(start);
    return 0;
}

/**
 * Builds the project in 'directory' (its warnings and notes said). Returns
 * { project, file } (the package made).
 */
function buildProject(directory) {
    writeProjectTypings(directory);
    const result = build(directory);
    reportBuild(result);
    status(`built ${result.file}`);
    return { project: loadProject(directory), file: result.file };
}

/**
 * Opens qjsfx-run (the agent on 127.0.0.1:'port') and its session;
 * 'handlers' get its events (Device.open). A qjsfx-run of another version
 * is said, not refused (the bytecode version is what must match).
 */
async function openAgent(port, handlers) {
    // the connection, then the session
    const target = `tcp:127.0.0.1:${port}`;
    let agent;
    try {
        agent = await Device.open(target, handlers);
    } catch (error) {
        throw new Error(`cannot reach qjsfx-run on 127.0.0.1:${port} (${error.message}): start it first`);
    }

    const info = await agent.hello();
    status(`connected to ${info.get(KEY.AGENT)} ${agent.version ?? ""} on 127.0.0.1:${port}`);

    // another version of qjsfx: said
    const isOtherVersion = agent.version !== undefined && agent.version !== qjsfxVersion;
    if (isOtherVersion) {
        status(`warning: qjsfx-run is version ${agent.version}, this tool ${qjsfxVersion}`);
    }

    return agent;
}

/**
 * Sends the package 'file' to qjsfx-run (in its RAM; nothing is written on
 * its side) and says so.
 */
async function sendPackage(agent, file) {
    const bytes = fs.readFileSync(file);
    const buildId = await upload(agent, bytes, { ram: true });
    status(`sent ${reducePackage(bytes).length} bytes, build ${buildId.slice(0, 12)}`);
}

/**
 * The output of the program to the same streams here, and its end.
 * Returns { handlers, exited }: 'exited' settles with the exit code of the
 * program started after the handlers were made (a program qjsfx-run was
 * running ends first: that end does not count), or 1 when qjsfx-run goes away.
 */
function programHandlers() {
    // the end of the program settles 'exited'
    let started = false;
    let onExit = () => {};
    const exited = new Promise(resolve => {
        onExit = resolve;
    });

    const handlers = {
        /**
         * Output of the program, to the same stream here.
         */
        onLog(stream, text) {
            if (stream === STREAM.STDERR) {
                process.stderr.write(text);
            } else {
                process.stdout.write(text);
            }
        },
        /**
         * The program started or ended.
         */
        onEvent(kind, payload) {
            if (kind === KIND.STARTED) {
                started = true;
                status(`program started (build ${String(payload.get(KEY.BUILD_ID)).slice(0, 12)})`);
            } else if (kind === KIND.EXITED && started) {
                status(`program ended (code ${payload.get(KEY.CODE)})`);
                onExit(payload.get(KEY.CODE));
            }
        },
        /**
         * qjsfx-run went away: the wait ends with code 1.
         */
        onClose() {
            status("qjsfx-run closed the connection");
            onExit(1);
        },
    };

    return { handlers, exited };
}

/**
 * qjsfx run: builds, sends, runs, shows the output until the program ends.
 */
async function runCommand(args) {
    const { options, positional } = parseArguments(args, { values: ["agent-port"] });
    if (positional.length > 1) {
        throw new Error("usage: qjsfx run [directory] [--agent-port <port>]");
    }

    // the package, sent and started
    const { file } = buildProject(positional[0] ?? ".");
    const program = programHandlers();
    const agent = await openAgent(Number(options["agent-port"] ?? AGENT_PORT), program.handlers);
    await sendPackage(agent, file);
    await agent.request(KIND.RUN);

    // its output, until it ends
    const code = await program.exited;
    agent.close();
    return code;
}

/**
 * qjsfx debug: builds, sends, runs (or with --restart waits for VS Code),
 * then serves the debugger (CDP) until qjsfx-run goes away (or Ctrl+C).
 */
async function debugCommand(args) {
    const { options, positional } = parseArguments(args, {
        values: ["agent-port", "port"],
        flags: ["restart"],
    });

    if (positional.length > 1) {
        throw new Error("usage: qjsfx debug [directory] [--agent-port <port>] [--port <port>] [--restart]");
    }

    // the package; the packages of the project, to find the one running
    const { project, file } = buildProject(positional[0] ?? ".");
    const output = join(project.directory, project.output);
    const index = new PackageIndex([output], { sourceRoot: project.directory });

    // qjsfx-run; the output of the program goes through the server
    let server = null;
    let agentClosed;
    const closed = new Promise(resolve => {
        agentClosed = resolve;
    });

    const handlers = {
        onLog: (stream, text) => server?.output(stream, text),
        onClose: () => agentClosed(),
    };
    const agent = await openAgent(Number(options["agent-port"] ?? AGENT_PORT), handlers);

    // the package in its RAM; started now, or when VS Code attaches (--restart)
    await sendPackage(agent, file);
    await agent.request(options.restart ? KIND.STOP : KIND.RUN);

    // the server
    const port = Number(options.port ?? project.debugPort);
    server = new CdpServer({
        device: agent, index, port,
        title: `qjsfx ${project.name}`,
        sourceCache: join(output, "debug-src"),
        restart: options.restart === true,
        onStatus: status,
    });
    server.start();
    status(`debugger on 127.0.0.1:${server.port()} (VS Code: "node" attach to this port)`);

    // until qjsfx-run goes away (or Ctrl+C)
    await closed;
    status("qjsfx-run closed the connection");
    await server.close();
    return 1;
}

/**
 * qjsfx exec: imports the script (an ES module given by its path, which may
 * import others beside it) and calls its main() with the arguments after
 * it; its result is the exit code (0 when it returns nothing). The tool's
 * own permissions: everything.
 */
async function execCommand(args) {
    const [script, ...rest] = args;
    if (script === undefined) {
        throw new Error("usage: qjsfx exec <script.js> [arguments]");
    }

    // the module, by its absolute path (the tool loads such names from the disk)
    const module = await import(resolve(script));
    if (typeof module.main !== "function") {
        throw new Error(`${script} exports no main(args)`);
    }

    return await module.main(rest);
}

// The commands, by name.
const COMMANDS = {
    build: buildCommand,
    mklib: mklibCommand,
    run: runCommand,
    debug: debugCommand,
    exec: execCommand,
};

/**
 * Runs the command of 'args' (the arguments after 'qjsfx') and exits with its code.
 */
export async function main(args) {
    // no command, or help: the help
    const [command, ...rest] = args;
    const wantsHelp = command === undefined || command === "help" || command === "--help";
    if (wantsHelp) {
        console.log(HELP);
        return;
    }

    // run the command; any error ends the tool with code 1
    try {
        const run = COMMANDS[command];
        if (run === undefined) {
            throw new Error(`unknown command '${command}' (see 'qjsfx help')`);
        }

        const code = await run(rest);
        process.exit(code ?? 0);
    } catch (error) {
        console.error(`qjsfx: ${error.message}`);

        // A syntax error of a compiled module: the stack gives file:line:column.
        if (error instanceof SyntaxError && error.stack) {
            console.error(error.stack.trimEnd());
        }

        process.exit(1);
    }
}
