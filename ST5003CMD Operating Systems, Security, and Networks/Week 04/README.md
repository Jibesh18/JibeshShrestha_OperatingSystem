# Week 4: C Libraries, Linking and ELF Executables

## Overview

This module explains how a C program uses the C Standard Library, how library code is attached to a program through linking, and how a compiled program can be inspected using `readelf` and `ldd`.

## Contents

| File | Description |
|---|---|
| `Lab2_1.pdf` | Lab report with screenshots, a command reference table and knowledge check answers |
| `procinfo.c` | Program that prints the process ID, the parent process ID and the current time using library functions |

## 1. The C Standard Library

Functions such as `printf()`, `getpid()` and `time()` are not written by the programmer. They are provided by the C Standard Library (**libc**), which on Linux is implemented as **glibc**. The library consists of two separate parts:

| Part | Purpose | Contains | Location |
|---|---|---|---|
| **Header files (`.h`)** | Tell the compiler which functions exist and how to call them | Declarations, prototypes, macros, type definitions (no executable code) | `/usr/include/` |
| **Compiled libraries (`.a`, `.so`)** | Provide the actual machine code that runs | Precompiled object code | `/lib/`, `/usr/lib/`, `/lib/x86_64-linux-gnu/` |

When `#include <stdio.h>` is used, the preprocessor copies the header into the source file. The compiler then knows that `printf()` exists, but the real code is attached later by the linker.

## 2. Static vs Dynamic Linking

**Linking** is the step that connects the names used in a program (such as `printf`) to the actual library code.

| Aspect | Static Linking | Dynamic Linking |
|---|---|---|
| Method | Library code is copied into the executable at compile time | The executable only references shared libraries, which are loaded at run time |
| File size | Large (961 KB in the lab) | Small (16 KB in the lab) |
| External `.so` files required | No | Yes |
| Library updates | Every program must be recompiled | All programs benefit automatically |
| Missing library | Not applicable | Program fails to start |
| Typical use | Embedded systems, containers, portable builds | Default on modern Linux systems |
| Build command | `gcc -static procinfo.c -o procinfo_static` | `gcc procinfo.c -o procinfo_dynamic` |

Dynamic linking reduces disk and memory usage because many programs share one copy of a library. Static linking avoids runtime dependency problems but produces larger files.

## 3. ELF Executables

**ELF** (Executable and Linkable Format) is the standard binary file format on Linux. Compiled programs are stored as ELF files. An ELF file can be examined from three views:

| View | Command | Purpose |
|---|---|---|
| ELF Header | `readelf -h <file>` | Confirms the file is a valid ELF executable and shows its architecture |
| Program Headers | `readelf -l <file>` | Shows which segments the OS loads into memory and with what permissions |
| Dynamic Section | `readelf -d <file>` | Lists the shared libraries required at run time |

### Important fields

| Field | Meaning |
|---|---|
| **Magic** (`7f 45 4c 46`) | Identifies the file as ELF (the bytes spell ".ELF") |
| **Class** | `ELF64` indicates a 64-bit file |
| **Machine** | Must match the CPU (for example x86-64) |
| **Type** | `EXEC` for fixed-address executables, `DYN` for position-independent executables and shared libraries |
| **INTERP** | Path of the dynamic linker, for example `/lib64/ld-linux-x86-64.so.2` |
| **LOAD** | Memory regions: `R` is read-only data, `R E` is executable code (`.text`), `RW` is `.data` and `.bss` |
| **GNU_STACK** | Stack permissions. `RW` is secure. `RWE` means an executable stack, which is a security risk |
| **NEEDED** | A shared library the program requires, for example `libc.so.6` |

## 4. Tracing Dependencies with `ldd`

`ldd <file>` resolves each required library to its location on disk. Typical entries are:

- `libc.so.6`: the C library, found in `/lib/x86_64-linux-gnu/`
- `linux-vdso.so.1`: a virtual library supplied by the kernel for fast system calls
- `ld-linux-x86-64.so.2`: the dynamic linker that loads all other libraries

For a statically linked program, `ldd` reports **"not a dynamic executable"**, because the file has no dynamic section and no `INTERP` entry.

## Command Reference

| Command | What to check | Information provided |
|---|---|---|
| `readelf -h <file>` | Type, Machine | Whether the file is a valid executable for this CPU |
| `readelf -l <file>` | INTERP | Which dynamic linker runs first |
| `readelf -l <file>` | GNU_STACK | Whether the stack is secure |
| `readelf -l <file>` | LOAD flags | Which regions are code, read-only data or read-write data |
| `readelf -d <file>` | NEEDED | Which shared libraries must be loaded before `main()` |
| `ldd <file>` | Full output | Location of each required library |
| `ldd <file>` | "not a dynamic executable" | The program is statically linked |

## Knowledge Check Summary

- **Header file vs shared library:** a header file provides declarations to the compiler, while a shared library contains the code that actually runs.
- **Static vs dynamic linking:** static linking copies library code into the program at compile time, while dynamic linking keeps it outside and uses it at run time.
- **ELF header:** the first part of an ELF file. It describes the type of file and how the system should run it. It is viewed with `readelf -h`.
- **Alias (bookmark):** a short name for a long command or path, for example `alias lab="cd ~/Documents/linux_lab"`.

## Build and Run

```bash
gcc procinfo.c -o procinfo_dynamic         # dynamic build
gcc -static procinfo.c -o procinfo_static  # static build
ls -lh procinfo_dynamic procinfo_static    # compare file sizes

readelf -h procinfo_dynamic                # ELF header
readelf -l procinfo_dynamic                # program headers
readelf -d procinfo_dynamic                # dynamic section
ldd procinfo_dynamic                       # shared library paths
ldd procinfo_static                        # "not a dynamic executable"
```

## Conclusion

Header files declare library functions, and compiled libraries supply their code. The linker joins the two, either by copying the code into the program (static) or by loading it at run time (dynamic). The tools `readelf` and `ldd` make it possible to verify the architecture, memory layout, security settings and dependencies of any ELF executable.