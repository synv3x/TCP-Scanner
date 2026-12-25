# TCP-Scanner

A small TCP connect port scanner written in C.

> **Status:** early. It checks one port, chosen on the command line, on `127.0.0.1`.

## How it works

1. Creates an IPv4 TCP socket with `socket()`.
2. Converts the port argument with `strtol()` and fills a `sockaddr_in` with the target address and port.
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
./portScanner 8080
```

| Server | Output |
|---|---|
| Running | `The port 8080 is open and Connected` |
| Stopped | `Connection refused` |

## Current limitations

- The address is fixed to `127.0.0.1`.
- The port argument is not validated: text such as `abc` becomes `0`, and values above `65535` wrap around.
- Only one port is checked per run.
- There is no custom timeout, so a host that never replies can make it wait a long time.
- The result of `inet_pton()` is not checked.
- The exit status is `0` whether the port is open or not.

## Future Implementation

- Validate the port argument
- Choose the address from the command line
- Scan a range of ports
- Add connection timeouts
