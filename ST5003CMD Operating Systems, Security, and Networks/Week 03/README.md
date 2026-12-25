# C Programming – Lab 3: Investigating Process Lifecycles and OS Interaction

## About
This folder contains the programs and study material from **Lab 3: Investigating Process Lifecycles and OS Interaction**. The lab explains how the Linux operating system manages running processes, identifies processes using PID and PPID, monitors programs, receives exit status codes, and handles standard input and output. The included Knowledge Check and Knowledge Test files review the main operating system concepts.

## Files and what they do

### C Programs
- **`task1_alive.c` – The Long-Running Process:** Prints a starting message, runs a loop for 30 seconds and uses `sleep(1)` to pause for one second during each loop. It then prints a finished message. This program can be run in the background and checked from another terminal.
- **`task2_identity.c` – Process Identity (PID and PPID):** Uses `getpid()` to display the current process ID and `getppid()` to display the parent process ID. It then sleeps for 20 seconds so the process can be checked using Linux process commands.
- **`exit.c` – Exit Codes and OS Feedback:** Asks the user to enter a number. A positive number prints `Success` and returns `0`; zero or a negative number prints `Failure` and returns `1`. The shell can read this return value as the program's exit status.
- **`task4_input.c` – Standard I/O Streams:** Uses `printf()` to ask for the user's name, `scanf()` to read it from standard input, and `printf()` again to display a welcome message.
- **`task5_control.c` – Conditional Execution and Termination:** Displays the current PID, asks the user whether to continue, and checks the answer. If the user enters `1`, it prints a continuing message, sleeps for five seconds and returns `0`. Otherwise, it prints an exiting message and returns `1`.

### Study and Lab Documents
- **`Lab3.pdf` – Lab Instructions and Practical Work:** Explains the five tasks, their C source code, terminal execution and verification, and the main lessons about process management.
- **`Knowledge Check.pdf` – Memory and Pointer Questions:** Reviews data types, memory segments, Stack and Heap behaviour, memory leaks, pointer addresses, `%p` and page tables.
- **`Knowledge Test.pdf` – Operating System Basics:** Reviews source code and executables, compiling with GCC, processes, PID, exit status, `fork()`, `exec()`, process listing and memory cleanup.

## Observations
- A **program** is a set of instructions stored on disk. A **process** is a program that is currently running.
- When a program is executed, the operating system creates a process, loads it into memory and assigns it a unique Process ID (PID).
- The **PID** identifies a running process. The **PPID** identifies the process that started it, such as the terminal shell.
- The `getpid()` function returns the current process ID, while `getppid()` returns the parent process ID.
- The `sleep()` function pauses a process for a specified number of seconds. It is useful for keeping a process active long enough to monitor it.
- Adding `&` to a shell command runs a program in the background, allowing the terminal to accept other commands.
- The `ps` command can display running processes and their PIDs and parent PIDs. Options such as `ps aux` show a broader process list.
- A program reports its result to the operating system through its exit status. By convention, `return 0` means success, while a non-zero value indicates an error or another unsuccessful result.
- In a shell, `echo $?` displays the exit status of the most recently completed command.
- Standard input (**stdin**) is normally used to receive keyboard input. Standard output (**stdout**) is normally used to display normal program output.
- `scanf()` reads input from stdin, and `printf()` writes output to stdout.
- Conditional statements such as `if` and `else` allow a program to make decisions based on user input.
- A process ends when it completes its work or is terminated. The operating system reclaims the process's resources and memory.
- The operating system uses process information and memory-management structures, including page tables, to keep each process's memory space separate.
- `fork()` is used to create a new process. `exec()` replaces the current process image with another program.
- The `exit.c` and `task5_control.c` examples show how a program's return value communicates success or failure to the shell.

## Why these programs were used
- To understand what a process is and how it differs from a program.
- To practise keeping a process active and monitoring it from another terminal.
- To learn how Linux identifies processes using PID and PPID.
- To use `getpid()`, `getppid()` and `sleep()` in C programs.
- To understand how a C program sends success or failure information to the operating system.
- To practise checking an exit status with `echo $?`.
- To understand standard input and standard output using `scanf()` and `printf()`.
- To practise making decisions with `if` and `else`.
- To connect C programming concepts with Linux process-management commands and system calls.

## Learning outcomes
After completing this lab and reviewing the knowledge files, I learned how to:
- Explain the difference between source code, an executable file and a running process.
- Compile a C source file using GCC.
- Explain that the operating system assigns a PID to each process.
- Display a process's PID and PPID using `getpid()` and `getppid()`.
- Pause a program using `sleep()`.
- Run a program in the background using `&`.
- View running processes using `ps`.
- Explain the purpose of `fork()` and `exec()`.
- Use `return 0` to indicate success and a non-zero return value to indicate failure.
- Check a program's exit status using `echo $?`.
- Explain the roles of stdin and stdout.
- Read user input using `scanf()` and display output using `printf()`.
- Use conditional statements to control program execution.
- Explain that the operating system reclaims a process's resources when it ends.
- Describe basic memory concepts, including Stack, Heap, memory leaks, pointers and page tables.

## Compile and run

Compile each C program with GCC from the folder containing the source files:

```bash
gcc task1_alive.c -o task1
gcc task2_identity.c -o task2
gcc exit.c -o task3
gcc task4_input.c -o task4
gcc task5_control.c -o task5
```

### Task 1 – Run and monitor a background process

```bash
./task1 &
```

The terminal displays a background job number and PID. While it is running, use another terminal to inspect it:

```bash
ps aux | grep task1
```

The program finishes after approximately 30 seconds.

### Task 2 – Display and verify PID and PPID

```bash
./task2 &
```

The program prints its PID and PPID and remains active for 20 seconds. You can verify the process using:

```bash
ps -ef | grep task2
```

### Task 3 – Check exit codes

```bash
./task3
echo $?
```

Enter a positive number to get `Success` and exit status `0`. Enter zero or a negative number to get `Failure` and exit status `1`.

### Task 4 – Read standard input

```bash
./task4
```

Enter your name when prompted. The program displays a welcome message.

### Task 5 – Test conditional execution

```bash
./task5
```

Enter `1` to continue. Enter another value, such as `0`, to exit with a non-zero status.

To check the exit status after Task 5, run:

```bash
echo $?
```

## Note
- These examples are intended for Linux or a suitable POSIX environment because they use functions from `unistd.h`, such as `getpid()`, `getppid()` and `sleep()`.
- The PID and PPID values change between runs because the operating system assigns process IDs dynamically.
- The background process must still be running when you try to inspect it with `ps`.
- `echo $?` must be run immediately after the command whose exit status you want to check.
- In `task4_input.c`, `scanf("%s", name)` reads one word and stops at whitespace. The example uses a 50-character array, so input should be kept within the available buffer size.
- `return 0` conventionally indicates success. Non-zero exit codes indicate failure or another status defined by the program.
- The operating system assigns PIDs, manages process execution and frees process resources when a process ends.
- The Knowledge Check and Knowledge Test documents contain review questions for related OS concepts; they are study material rather than additional C source programs.
