# HTTP Server in C

A study project to understand how network communication works in C using low-level socket APIs.

## Goal

This project explores the fundamentals of how HTTP communication works under the hood — from opening a socket, binding to a port, accepting connections, reading raw bytes, and sending HTTP responses — all without any framework or library abstraction.

## Concepts covered

- Creating and configuring a TCP socket with `socket()` and `getaddrinfo()`
- Binding to a port and listening for connections with `bind()` and `listen()`
- Accepting client connections with `accept()`
- Reading raw HTTP request bytes with `recv()`
- Building and sending HTTP responses with `send()`

