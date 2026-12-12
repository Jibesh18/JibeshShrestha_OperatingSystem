# Operating Systems: Week 2, Lecture 2

Beginner-friendly notes and practice files for **ST5003CMD Operating Systems, Security and Networks**. The topic is how to use basic Linux commands and how a C program turns into something a computer can run.

## What's in this folder

| File | What it is |
|---|---|
| `Lab1.pdf` | Lab 1 report: Linux file commands, installing software with `apt`, compiling a first C program |
| `Lab_2.pdf` | Lab 2 report: C program structure, compilation stages, return values |
| `Knowledge Check.pdf` | Short written answers on operating system basics |
| `lab1_hello.c` | Prints a message, then adds 100 and 200 |
| `lab2_hello.c` | Prints "Hello, World!" |
| `number.c` | Asks for a number and prints it back |
| `username.c` | Asks for a name, age and height, then prints them neatly |
| `return.c` | Prints a message and returns `0` to show it worked |

## What was used (and why)

- **Linux:** the environment for all the labs. It's free and the standard way to learn how an OS works.
- **C language:** a simple, fast language that shows how programs talk to the computer.
- **GCC:** turns C code into a program you can run. Installed with `sudo apt install build-essential`.
- **nano:** a simple text editor in the terminal, used to write the code.
- **apt:** Linux's app installer, used to update the system and install GCC.

## Linux commands practiced

- `mkdir`, `cd`, `ls -l`: make folders, move around, list files with permissions
- `cat`: show what's inside a file
- `cp`, `mv`, `rm`: copy, rename or move, and delete files
- `gcc -Wall`: compile and show warnings so you catch mistakes early
- `gcc -o name`: choose the name of the finished program
- `./name`: run the program

## Key ideas in the C programs

- `#include <stdio.h>`: pulls in the code for input and output
- `printf`: prints text to the screen
- `scanf`: reads what the user types
- `main()`: where every C program starts
- `return 0`: tells the OS "everything went fine"; any other number means an error
- `echo $?`: shows the exit code of the last program you ran

## How C code becomes a program (4 stages)

1. **Preprocessing** (`.c` to `.i`): pastes in `#include` files and removes comments. Use `gcc -E`.
2. **Compiling** (`.i` to `.s`): turns C into assembly, a low-level text language. Use `gcc -S`.
3. **Assembling** (`.s` to `.o`): turns assembly into machine code (1s and 0s). Use `gcc -c`.
4. **Linking** (`.o` to the final program): joins your code with library code like `printf`.

C is a *compiled* language because all of this happens before the program runs. That makes it faster than interpreted languages, which translate code line by line while running.

## Operating system basics

- **Operating system:** software that manages the hardware and sits between the user and the computer (Linux, Windows, macOS).
- **Three jobs of an OS:** act as a bridge, share out resources (CPU, memory, devices), and give programs a stable base to run on.
- **Kernel:** the core of the OS that controls hardware. The full OS is the kernel plus tools and interfaces.
- **Program vs process:** a program is code sitting on disk; a process is that program while it's running.
- **Virtualization:** splitting one computer into several virtual ones, e.g. running Windows and Linux on the same machine.

## How to run a program

```bash
gcc -Wall lab2_hello.c -o hello
./hello
echo $?   # prints 0 if it worked
```