# HTTP Server using C

This is a very basic HTTP server built in C using standard POSIX sockets. I made this project to help me learn network and related libraires from C.

## How to run
How to Run It

This program requires a standard C compiler (like GCC) and a system that supports the POSIX socket API (Linux, macOS, etc.).

Compile the file:
```bash
gcc server.c -o server 
```
or
```bash
make server && ./server
```
Start the server:

```bash
./server
```
You'll see messages like "listening..." and "waiting for connection...".

## How to Test
open up a browser and go to
`localhost:4500`
the response will be `Hello, World!`
