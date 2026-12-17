# Week 3, Lecture 3: Process Lifecycles and OS Interaction

This folder covers how Linux treats a running program as a **process**. The lab shows how a C program can find out its own process ID, control how long it runs, read input, write output, and report success or failure back to the shell.

## Contents

| File | Description |
|---|---|
| `Lab3.pdf` | Lab 3 report with five tasks, source code screenshots, terminal output and summaries |
| `Knowledge_Test.pdf` | 15 short questions and answers on processes, PIDs and exit codes |
| `task1_alive.c` | Runs for 30 seconds so it can be watched from a second terminal with `ps` |
| `task2_identity.c` | Prints its own process ID (PID) and its parent's ID (PPID), then sleeps for 20 seconds |
| `exit.c` | Task 3. Returns `0` for a positive number and `1` otherwise |
| `task4_input.c` | Reads a name from standard input and prints a greeting |
| `task5_control.c` | Prints its PID, asks whether to continue, and exits with `0` or `1` |

## What was done in each task

### Task 1: The long-running process (`task1_alive.c`)
- The program prints a start message, loops 30 times calling `sleep(1)`, then prints a finish message.
- It is compiled with `gcc task1_alive.c -o task1` and started in the background with `./task1 &`.
- From a second terminal, `ps aux | grep task1` shows the process while it is still alive.
- **Why it matters:** real servers run for days or months, so you need to know how to monitor processes that are active.

### Task 2: Process identity (`task2_identity.c`)
- `getpid()` returns the program's own PID and `getppid()` returns its parent's PID.
- The program sleeps for 20 seconds so the process can be inspected.
- `ps -p <PPID> -o pid,ppid,cmd` confirmed that the parent is `/usr/bin/bash`, the terminal shell.

### Task 3: Exit codes and OS feedback (`exit.c`)
- The user enters a number. A positive number prints `Success` and returns `0`. Anything else prints `Failure` and returns `1`.
- After running, `echo $?` shows the last exit code: `0` for input `5` and `1` for input `-5`.
- **Why it matters:** the exit code is how a program tells the OS or a script whether it worked.

### Task 4: Standard I/O streams (`task4_input.c`)
- `printf` writes a prompt to stdout, and `scanf("%s", name)` reads the user's name from stdin.
- The program then prints a greeting using the name entered.

### Task 5: Conditional execution and termination (`task5_control.c`)
- Combines the earlier ideas: it prints its PID, reads a choice from the user, and branches.
- Entering `1` prints `Continuing...`, sleeps 5 seconds and returns `0`. Anything else prints `Exiting...` and returns `1`.

## Key terms explained

| Term | Meaning |
|---|---|
| **Source code** | The C text written by the programmer, such as `task1_alive.c` |
| **Executable** | The compiled program, ready to run. Made with `gcc file.c -o name` |
| **Process** | A program that is currently running |
| **PID (Process ID)** | A unique number the operating system gives to every process so it can identify and manage it |
| **PPID (Parent PID)** | The PID of the process that started this one, usually the terminal shell (bash) |
| **Exit code** | An integer a program returns to the OS when it ends. `0` means success, non-zero means failure |
| **`$?`** | A shell variable that holds the exit code of the last command. View it with `echo $?` |
| **`return 0;` / `return 1;`** | How `main()` sets the exit code |
| **stdin** | Standard input, the stream a program reads from (the keyboard by default). `scanf` reads from it |
| **stdout** | Standard output, the stream a program writes to (the terminal by default). `printf` writes to it |
| **Background process (`&`)** | Adding `&` after a command runs it in the background so the terminal stays free |
| **`ps` / `ps aux`** | Commands that list running processes |
| **`sleep(n)`** | Pauses the program for `n` seconds |
| **`getpid()`** | System call that returns the current process's PID |
| **`getppid()`** | System call that returns the parent process's PID |
| **`fork()`** | System call that creates a new process |
| **`exec()`** | System call that replaces the current process with a new program |
| **Kernel** | The core of the OS that manages processes and resources. C programs talk to it through system calls |

## Process lifecycle in short

1. **Before execution:** the program is stored on disk.
2. **During execution:** it is loaded into memory (RAM) and the OS assigns it a PID.
3. **When it ends:** it finishes its work or is terminated, returns an exit code, and the OS frees its memory.

## How to compile and run

```bash
gcc task1_alive.c -o task1
./task1 &                 # run in the background
ps aux | grep task1       # check it from another terminal

gcc task2_identity.c -o task2
./task2 &

gcc exit.c -o task3
./task3
echo $?                   # show the exit code

gcc task4_input.c -o task4
./task4

gcc task5_control.c -o task5
./task5
echo $?
```

## Conclusion

C programs do not run in isolation. They are processes managed by the Linux kernel. Using `getpid()`, `sleep()` and return codes, this lab connects high-level C code to low-level OS process management.