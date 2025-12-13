# Minitalk 42

This project has been created as part of the 42 curriculum by amartel.

# Description

## Overview

## Client

## Server
print pid of prgram 
why not protect putnbr with int max ? 

with linux pid can't reach int max if you run that command
```sh
cat /proc/sys/kernel/pid_max
```

normaly isn't upper than 99999 so you don't need to protect.

## Devcontainer

I use docker for code everywhere. (e.g Macos, every linux distro...)

# Project Instruction (extended suject)

| Programs names | client, server |
| :--- | :--- |
| Files to Submit | Makefile, *.c, *.h |
| Makefile | NAME, all, clean, fclean, re |
| Arguments | any |
| External Function | - write , ft_printf or any equivalent YOU coded </br> - signal, sigemptyset ,sigaddset, sigaction, kill, getpid </br> - malloc, free </br> - pause, sleep, usleep, exit |
| Global variable authorized | yes one per program (client, server),  but its usage must be justified |
| Libft authorized | yes |
| Description | see Description section |

# Resources

- [OpenClassroom (french)](https://openclassrooms.com/forum/sujet/signaux-sigusr1-et-sigusr2-64553)