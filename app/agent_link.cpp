/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx (the TCP link of its desktop agent, host/platform/board_host.cpp).

#include "agent_link.h"

#include <stdio.h>
#include <string.h>

#include "memory.h"
#include "sockets.h"
#include "system.h"

namespace {

/**
 * The link to one connected host: the agent sends through it; its reader
 * thread (readerThread) receives, then closes the socket and deletes it.
 */
class TcpLink : public agent::Link {
public:
    /**
     * Wraps an accepted socket (closed by the reader thread, not here).
     */
    explicit TcpLink(sockets::Socket socket) : _socket(socket) {
    }

    /**
     * The socket of the host.
     */
    sockets::Socket socket() const {
        return _socket;
    }

    /**
     * Sends bytes to the host; blocks until all are sent. False if the
     * host is gone.
     */
    bool send(const uint8_t *data, size_t size) override {
        // the error itself does not matter: the reader thread sees the host go
        int error = 0;
        return sockets::sendAll(_socket, data, size, &error);
    }

private:
    sockets::Socket _socket;   // accepted socket, closed by the reader thread
};

// The TCP links: one host at a time, a new host replaces the previous one.
struct Connections {
    agent::Agent      *agent = nullptr;    // borrowed: the agent the links are attached to
    sockets::Socket    listener;           // listening socket of the accept thread
    sys::Mutex         mutex;              // protects current
    TcpLink           *current = nullptr;  // connected host, owned by its reader thread; nullptr: none
};

Connections connections;                  // the links of this process

/**
 * End of a link (its reader thread stopped, or never started): detaches it
 * from the agent if it is still the current one, then closes its socket and
 * deletes it. 'reason' is printed when it was current.
 */
void endLink(TcpLink *link, const char *reason) {
    // detach the link from the agent only if it is still the current one (a
    // replaced link was already swapped out by attach(newLink))
    connections.mutex.lock();
    bool stillCurrent = connections.current == link;
    if (stillCurrent) {
        connections.agent->attach(nullptr);
        connections.current = nullptr;
        printf("qjsfx-run: %s\n", reason);
        fflush(stdout);
    }

    connections.mutex.unlock();

    // nobody else uses the link now: close and delete it
    sockets::closeSocket(link->socket());
    delete link;
}

/**
 * Reader thread of one host: gives the received bytes to the agent until the
 * host is gone. Owns 'argument', a TcpLink (started by acceptThread).
 */
void readerThread(void *argument) {
    TcpLink *link = (TcpLink *)argument;
    uint8_t *buffer = (uint8_t *)memory::allocate(sockets::RECEIVE_BLOCK);
    bool reading = true;

    // give every received block to the agent until the host disconnects, the
    // socket fails, or acceptThread shuts the socket down because a new host
    // replaced this one
    while (reading) {
        int received = recv(link->socket(), (char *)buffer, (int)sockets::RECEIVE_BLOCK, 0);
        reading = received > 0;
        if (reading) {
            connections.agent->receive(buffer, (size_t)received);
        }
    }

    // the buffer freed; then detach, close and delete the link
    memory::release(buffer);
    endLink(link, "the qjsfx tool disconnected");
}

/**
 * Accept thread: waits for hosts and attaches each one to the agent, for the
 * life of the process. Ends only if accept() fails.
 */
void acceptThread(void *) {
    for (;;) {
        // wait for the next host (set up with TCP_NODELAY: the small protocol
        // frames go out at once)
        int error = 0;
        sockets::Socket socket = sockets::acceptConnection(connections.listener, &error);
        if (socket == sockets::invalidSocket) {
            break;
        }

        // under the mutex, the new link replaces the current one
        TcpLink *link = new TcpLink(socket);
        connections.mutex.lock();
        if (connections.current != nullptr) {
            // the previous host is replaced: its reader thread ends and frees it
            sockets::shutdownSocket(connections.current->socket());
        }

        connections.current = link;
        connections.agent->attach(link);
        connections.mutex.unlock();

        // start the reader thread of the new link, which owns it from then on;
        // if it cannot start, nothing would ever read the link: end it now
        printf("qjsfx-run: the qjsfx tool connected\n");
        fflush(stdout);
        if (!sys::startThread(&readerThread, link, sys::defaultThreadOptions("agent-reader"))) {
            endLink(link, "the qjsfx tool was dropped: cannot start a reader thread");
        }
    }
}

} // namespace

/**
 * Listens and starts the accept thread.
 */
bool startAgentLink(agent::Agent *agent, int port) {
    // listen on the local address only
    sockets::initialize();
    int boundPort = 0;
    int error = 0;
    sockets::Socket listener = sockets::listenOn(AGENT_HOST, port, &boundPort, &error);
    if (listener == sockets::invalidSocket) {
        fprintf(stderr, "qjsfx-run: cannot listen on %s:%d: %s\n", AGENT_HOST, port, strerror(error));
        return false;
    }

    // what the threads need
    connections.agent = agent;
    connections.listener = listener;

    // start the accept thread; without it the tool cannot connect
    if (!sys::startThread(&acceptThread, nullptr, sys::defaultThreadOptions("agent-accept"))) {
        fprintf(stderr, "qjsfx-run: cannot start the thread that accepts the qjsfx tool\n");
        return false;
    }

    printf("qjsfx-run: waiting for the qjsfx tool on %s:%d\n", AGENT_HOST, boundPort);
    fflush(stdout);
    return true;
}
