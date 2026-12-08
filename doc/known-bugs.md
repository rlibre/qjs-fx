# Known bugs

Defects found and left as they are, with what triggers them and why they are
not fixed yet.

## A connect() still pending when the program ends is never freed

Found 2026-12-08 by reading the code (not reproduced), user's choice: noted,
not fixed.

- **Where.** `tool/net_module.cpp`: `netConnect()` allocates a
  `PendingConnect` (its `js::Resolver` holds the resolve and reject functions
  of the promise) and gives it to the loop as the opaque of a one-shot
  message source. Only `connectDone()`, when the connect thread answers, or
  the failure to start that thread delete it.
- **Why it leaks.** `rt::Loop::shutdown()` (`common/runtime/loop.cpp`) frees
  the timers and the unreported rejections, and `~Loop()` frees the source
  table, but nothing frees the opaque of a source still registered. A
  program that ends while a `connect()` waits for its thread (`process.exit`,
  a stop) leaves the `PendingConnect` and its two JS functions: a small leak
  in Release, and probably the leak assertion of `JS_FreeRuntime` in Debug.
- **Why it does not happen today.** `sys/net` exists only in the `qjsfx`
  tool, which runs its own `tool/js/cli.js`; every `connect()` there is
  awaited (`tool/js/device.js`, `tool/js/websocket.js`) before the command
  ends and calls `process.exit`. Ctrl+C during a slow connection kills the
  process without freeing the runtime: no assertion.
- **When it would.** A tool command that ends while a connection is still
  being made (a timeout then `process.exit`), or `sys/net` opened to the
  programs.
- **Possible fix.** A cleanup callback given to `Loop::addSource()`, called by
  `shutdown()` for every source still registered (the `PendingConnect` deleted
  there); it would cover any later source of the same kind. A change of the
  `Loop` API: to discuss first.
- The code comes from qjsx (`host/modules`, `common/runtime/loop`): qjsx
  probably has the same defect.
