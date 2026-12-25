# TCP-Scanner

A small TCP connect port scanner written in C.

> **Status:** early. It currently checks one hard-coded port (`8080`) on `127.0.0.1`.

![Terminal demo: port 8080 reported open while a Python server is running, then refused after the server is stopped](img/img1.png)

## How it works

1. Creates an IPv4 TCP socket with `socket()`.
2. Fills a `sockaddr_in` with the target address and port.
3. Calls `connect()`, which attempts a full TCP handshake.
4. Reports the port as open if the call succeeds, or prints the system error if it fails.
5. Closes the socket. No data is sent.

## Build

Requires Linux and GCC. There are no external libraries.

```bash
gcc -Wall -Wextra -g -o portScanner scanner.c
```

## Try it

Start a local server in one terminal:

```bash
python3 -m http.server 8080 --bind 127.0.0.1
```

Run the scanner in another:

```bash
./portScanner
```

| Server | Output |
|---|---|
| Running | `The port 8080 is open and Connected` |
| Stopped | `Connection refused` |

## Current limitations

- The address and port are fixed in the source code.
- Only one port is checked per run.
- There is no custom timeout, so a host that never replies can make it wait a long time.
- The result of `inet_pton()` is not checked.
- The exit status is `0` whether the port is open or not.

## Future Implementation

- Choose the address and port from the command line
- Scan a range of ports
- Add connection timeouts