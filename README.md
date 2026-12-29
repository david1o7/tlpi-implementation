# The Linux Programming Interface (TLPI) — Standalone Implementations

This repository contains my personal C implementations of the code examples from **Michael Kerrisk's** book, [*The Linux Programming Interface*](https://man7.org). 

Rather than using the book's shared `tlpi_hdr.h` library and helper functions, every program here has been written and adapted to **compile and run as a standalone file** using standard Linux/POSIX headers.

## Why Standalone?
The official TLPI source distribution relies on a custom header (`tlpi_hdr.h`) and shared error-handling routines (`errExit`, `usageErr`, etc.) to keep book listings concise. To deepen my understanding of Linux system calls and standard library functions, I rewrote these examples to be completely self-contained—handling errors, headers, and data types directly via standard C and POSIX APIs.

## Repository Structure
Code is organized by book chapter:

## Compilation & Usage
Because each file is standalone, you can compile any example directly using `gcc` or `clang` without needing a complex `Makefile` or external book libraries:

```bash
# Standard compilation
gcc -Wall -Wextra -g example.c -o example

# For chapters requiring POSIX threads or real-time libraries
gcc -Wall -Wextra example.c -o example -pthread 
```

## Topics I'm Covering right now/Covered
- [X] **Alternative / Advanced I/O Models** *(In Progress — Chapter 63: `select`, `poll`, `epoll`, Signal-Driven I/O)*
      
## Credits & Disclaimer
* All original concepts, architecture, and problem statements belong to **Michael Kerrisk**, author of *The Linux Programming Interface* (No Starch Press).
* Official book source code and errata can be found at [man7.org/tlpi](https://man7.org).
