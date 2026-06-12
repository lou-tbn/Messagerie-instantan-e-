# Multi-Client TCP Chat Server in C

A multi-threaded TCP chat server built in C using POSIX sockets and pthreads. Multiple clients can connect simultaneously, choose a username, and send messages that are broadcast in real time to all other connected participants.

This project was developed as part of the **Operating Systems** course (L3).

## Features

- Concurrent client handling via one thread per client
- Real-time message broadcasting to all connected peers (except the sender)
- Username identification on connection
- Thread-safe client management with a mutex
- Doubly-linked list for per-client message history
- Up to 10 simultaneous clients

## Project Structure

```
.
├── Serveur.c       # Server: socket setup, accept loop, client threads, broadcast
├── Client.c        # Client: connect, send messages, receive in a background thread
├── Utilitaire.c    # Doubly-linked list for message storage
├── Utilitaire.h    # Shared types (Client, Message) and constants
└── clients.txt     # Persistent user registry (username / password)
```

## Requirements

- Linux / macOS (POSIX environment)
- GCC
- pthreads (`-lpthread`)

## Build

Compile the server and client separately:

```bash
gcc Serveur.c Utilitaire.c -o serveur -lpthread
gcc Client.c  Utilitaire.c -o client  -lpthread
```

## Usage

**1. Start the server** (listens on port 8080):

```bash
./serveur
```

**2. Connect one or more clients** (each in its own terminal):

```bash
./client
```

You will be prompted for a username. Once connected, type messages and press Enter to send them to all other connected clients.

## How It Works

1. The server creates a TCP socket bound to port `8080` and enters an accept loop.
2. For each incoming connection a new `pthread` is spawned via `handle_client`.
3. The client thread receives the username first, then enters a receive loop.
4. Every message received is passed to `broadcast_message`, which forwards it to every other connected client under a mutex lock.
5. On the client side a dedicated receive thread prints incoming messages while the main thread reads and sends user input.

## Configuration

| Constant      | File        | Default     | Description                     |
|---------------|-------------|-------------|---------------------------------|
| `PORT`        | Serveur.c   | `8080`      | Server listening port           |
| `MAX_CLIENTS` | Serveur.c   | `10`        | Maximum simultaneous clients    |
| `SERVER_IP`   | Client.c    | `127.0.0.1` | Server IP the client connects to|
| `MAX_LEN`     | Utilitaire.h| `100`       | Maximum message / username length|

## License

Academic project — feel free to reuse for learning purposes.
