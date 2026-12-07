/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx (the TCP link of its desktop agent, host/platform/board_host.cpp).

// The TCP link of the agent of qjsfx-run: the qjsfx tool (qjsfx run,
// qjsfx debug) connects to it. It listens on 127.0.0.1 only, without token
// (user, 2026-12-05): only this machine reaches it. One host at a time: a
// new one replaces the previous one. An accept thread waits for hosts; each
// host has a reader thread that hands the bytes to the agent.
#pragma once

#include "agent.h"

// The address the agent listens on, and its default port.
constexpr const char *AGENT_HOST = "127.0.0.1";
constexpr int AGENT_DEFAULT_PORT = 5555;

/**
 * Listens on AGENT_HOST:port and attaches each host that connects to
 * 'agent' (borrowed for the life of the process). False after printing why
 * (the port is taken, a thread cannot start).
 */
bool             startAgentLink(agent::Agent *agent, int port);
