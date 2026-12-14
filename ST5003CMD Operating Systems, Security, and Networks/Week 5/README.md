# Week 5: Process Memory Layout with GDB

This folder contains two lab reports and two C programs that show how a running program is organised in memory. The GNU Debugger (GDB) is used to find where each memory segment is located.

## Contents

| File | Description |
|---|---|
| `Lab4_1.pdf` | Lab 4.1 report. Covers the text, read-only data and initialized data segments, and byte order. |
| `Lab4_2.pdf` | Lab 4.2 report. Covers the BSS, heap and stack regions, with post-lab questions. |
| `demo2.c` | Contains a function (Text), a string constant (RoData) and an initialized global variable (Data). |
| `demo.c` | Contains an uninitialized global variable (BSS), a local variable (Stack) and a `malloc` allocation (Heap). |

## Tools Used

- **GCC** compiles the programs. The `-g` flag adds debugging information.
- **GDB** pauses the program and reads its memory.
- **readelf** shows the layout stored in the compiled file.

## Memory Segments

| Segment | What it holds | Example in the code |
|---|---|---|
| `.text` | Program instructions (read-only) | `check_execution()` |
| `.rodata` | Constants (read-only) | The string literal in `demo2.c` |
| `.data` | Global variables with a starting value | `data_global_var` |
| `.bss` | Global variables without a starting value | `bss_global_var` |
| Heap | Memory requested while the program runs | `malloc(sizeof(int))` |
| Stack | Local variables inside functions | `stack_local_var` |

## Key Findings

- **Little-endian system:** The value `0x12345678` is stored as `78 56 34 12`, so the system stores the smallest byte first. This is expected on x86-64.
- **Segments sit in separate regions:** The function, string constant and global variable each fall inside their own section range, as shown by `info files`.
- **Heap and stack grow toward each other:** The heap grows upward and the stack grows downward, so the gap between them shrinks as both are used.
- **Addresses in the file and in GDB differ:** `readelf` shows `.bss` at `0x4010`. GDB shows `0x555555558010` after loading. The difference is a fixed offset added because the program is position-independent (PIE).
- **Addresses usually change between runs:** The OS randomizes them (ASLR). Each process also has its own private virtual memory, so one process cannot read another's memory.
- **Code and constants are kept apart:** Code needs permission to run, while constants only need to be read. Separating them is safer and works better with the CPU caches.

## Main GDB Commands

| Command | Purpose |
|---|---|
| `break <line>` | Pause the program at a chosen line |
| `run` | Start the program |
| `info files` | Show the address range of each section |
| `info proc mappings` | Show the live memory map, including heap and stack |
| `print` | Show a variable's value or address |
| `x/1wd <address>` | Read one 4-byte value from memory and show it as a decimal |

## How to Run

```bash
gcc -g demo.c -o demo
gdb ./demo
```

Then, inside GDB:

```
break 23
run
info proc mappings
```

Use `demo2.c` the same way, and set the breakpoint at the line before `return 0`.