# Minitalk 42

*This project has been created as part of the 42 curriculum by [amartel](https://profile.intra.42.fr/users/amartel).*

[![wakatime](https://wakatime.com/badge/user/1c291166-2001-49b1-85d5-2e496934f6a6/project/80d0dbd0-f0f8-444b-a654-37e775012a63.svg)](https://wakatime.com/badge/user/1c291166-2001-49b1-85d5-2e496934f6a6/project/80d0dbd0-f0f8-444b-a654-37e775012a63)

# Description

You create two program "server" and "client"
- Server: This program launches first. It displays its own Process ID (PID) and waits to receive messages from the client. When a message is received, it prints it to the standard output.

- Client: This program requires two arguments: the PID of the server and the MSG (message) to send to the server.

- Server Bonus: After receiving the message, the server sends the signal SIGUSR2 to the client to acknowledge receipt. And [unicode](https://en.wikipedia.org/wiki/Unicode) support (e.g "👍", "はい" or "Д") [Link table unicode](https://symbl.cc/en/unicode-table/)

- Client Bonus: display message in the standard output when the server acknowledge the message send.

## Overview

I used Linux signals to create communication between the client and server processes, using `SIGUSR1` and `SIGUSR2`.

I tranforms my string into binary and send `SIGUSR2` for `1` and `SIGUSR1` for `0`. The server receives the bytes and stores them in an `unsigned char` to reconstruct the character. It buffers the characters in a string (`static char *s`) until it receives `\0`, then displays the string on the standard output of the server program. 

(bonus) : When the server finishes displaying the string, it sends a `SIGUSR2` signal back to the client to **acknowledge that the message was printed**.

## Client

The client protect **wrong PID** (e.g -1, 0) but not `PID_MAX` because other OS may not have the same `PID_MAX` like [Macos (2016)](https://apple.stackexchange.com/questions/51119/whats-the-maximum-pid-for-mac-os-x)

For send the message i used **big shift** on a `unsigned char` in condiction if i signal SIGUSR1 or SIGUSR2.

### The global variable

This is **necessary to determine when the server is ready for the next signal**. It is significantly **faster** than `usleep(1)`, because it eliminates unnecessary waiting time. The client sends the next signal immediately upon confirmation.

```c
volatile sig_atomic_t	g_server_ready = 0;
```
Defined in header <signal.h>
```c
typedef /* unspecified */ sig_atomic_t;
```
An integer type which can be accessed as an atomic entity even in the presence of asynchronous interrupts made by signals. -> [Reference Doc](https://en.cppreference.com/w/c/program/sig_atomic_t)

## Server
The server prints its PID upon startup. It displays the client's message only after receiving the full string.

### Why use define _POSIX_C_SOURCE 199309L ?

When i dev Minitalk in devcontainer (debian) the container don't know the struct `struct sigaction	sa;`, This definition is required to enable POSIX features on Debian. 

### Sigation struct

It's a [struct](https://man7.org/linux/man-pages/man2/sigaction.2.html) defined in `singal.h`

```c
struct sigaction {
	void			(*sa_handler)(int);
	void			(*sa_sigaction)(int, siginfo_t *, void *);
	sigset_t		sa_mask;
	int				sa_flags;
	void			(*sa_restorer)(void);
};
```

### Why not protect putnbr with int max ? 

On Linux (and [macOS](https://apple.stackexchange.com/questions/51119/whats-the-maximum-pid-for-mac-os-x)), PIDs typically fit within a standard integer range. You can check the limit on Linux with:
You can check with that command (Linux)
```sh
cat /proc/sys/kernel/pid_max
```
Normally, this value is not higher than 99999 (or 2^22 on 64-bit systems), so it's does not exceed `INT_MAX`.

(tips) : You can view active processes on Linux using:
```sh
ls /proc/
```
Every directory named with a number represents a running process on your machine.

## Core

My [libft](https://git.0verlight.com/42/custom_libft) function.

## Devcontainer

I use docker for code everywhere. (e.g Macos, every linux distro...)

It an image of Debian arm with bassic tools (C, norminette, git).

# Project Instruction (extended suject)

| Programs names | client, server |
| :--- | :--- |
| Files to Submit | Makefile, *.c, *.h README.md |
| Makefile | NAME, all, clean, fclean, re |
| Arguments | any |
| External Function | - write , ft_printf or any equivalent YOU coded </br> - signal, sigemptyset ,sigaddset, sigaction, kill, getpid </br> - malloc, free </br> - pause, sleep, usleep, exit |
| Global variable authorized | yes one per program (client, server),  but its usage must be justified |
| Libft authorized | yes |
| Description | see Description section |


# Instruction

```sh
# for Mandatory
make
# for bonus
make bonus
```
run ./server before ./client

```sh
./client <PID> <MSG>
```

# Resources

- [OpenClassroom (french)](https://openclassrooms.com/forum/sujet/signaux-sigusr1-et-sigusr2-64553)
- [List all signal Linux](https://faculty.cs.niu.edu/~hutchins/csci480/signals.htm)
- [🐈 your Crtl + C](https://www.youtube.com/watch?v=m6WXrC9Mxzo)
- [Reference to sig_atomic_t](https://en.cppreference.com/w/c/program/sig_atomic_t)
- [Macos PID max (2016)](https://apple.stackexchange.com/questions/51119/whats-the-maximum-pid-for-mac-os-x)
- [Struct sigaction](https://man7.org/linux/man-pages/man2/sigaction.2.html)