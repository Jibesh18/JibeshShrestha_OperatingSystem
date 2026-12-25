# C Programming – Lab 2 and Lab 4

## About
This folder contains the C programs and practical exercises from **Lab 2 (C Libraries, Linking and ELF Executable Structure)** and **Lab 4 (Data Types and OS Memory Management)**. These labs explain how C programs use library functions, how Linux links and loads executable files, how data types use memory, and how a process stores variables in different memory segments.

## Files and what they do

### Lab 2 – C Libraries, Linking and ELF Executable Structure
- **`procinfo.c` – Process Information:** Displays the current process ID (PID), parent process ID (PPID), current date and time, and the `/proc/self/exe` path text. It uses `getpid()`, `getppid()`, `time()`, `localtime()` and `asctime()`.
- **C library headers – Header Files:** The lab explains headers such as `stdio.h`, `unistd.h` and `time.h`. They provide declarations, types and function information needed by the compiler.
- **Static and Dynamic Linking:** The lab compares executables that include library code at compile time with executables that use shared libraries when they run.
- **ELF inspection – `readelf`:** The lab uses `readelf` to inspect the ELF header, program headers and dynamic section of Linux executables.
- **Library dependency inspection – `ldd`:** The lab uses `ldd` to show the shared libraries required by a dynamically linked executable and where they are located.

### Lab 4 – Data Types and OS Memory Management
- **`datatype.c` – Data Type Sizes:** Uses `sizeof()` to print the sizes in bytes of `char`, `int`, `float`, `double`, `long`, `unsigned int` and `long long`.
- **`varadd.c` – Variable Addresses and Memory Segments:** Creates initialized and uninitialized global variables, a local variable, a static local variable and dynamically allocated memory. It prints their addresses and calculates the difference between a Stack address and a Heap address.
- **`usage.c` – Pointer and Heap Memory:** Creates an integer pointer, allocates space for an integer using `malloc()`, stores `30` in that memory, and prints the pointer's Stack address, the Heap address and the stored value.

## Observations
- A C program can use library functions such as `printf()`, `getpid()` and `time()` to perform common tasks.
- Header files contain declarations and information for the compiler. The actual compiled library functions are stored in library files.
- On Linux, C library headers are commonly found under `/usr/include/`, while library files are commonly found under `/lib/` and `/usr/lib/`.
- Static libraries commonly use the `.a` file format. Shared or dynamic libraries commonly use the `.so` file format.
- With **static linking**, required library code is copied into the executable. The executable is larger but has fewer runtime library dependencies.
- With **dynamic linking**, the executable uses shared libraries when it runs. The executable is usually smaller, and library code can be shared by multiple programs, but required libraries must be available.
- The `readelf -h` command displays general ELF information, such as file type, architecture and entry point.
- The `readelf -l` command displays program headers and the segments that the operating system maps into memory. The `INTERP` entry identifies the dynamic linker, while `LOAD` entries describe memory segments and permissions.
- The `readelf -d` command displays dynamic-linking information. The `NEEDED` entry lists shared libraries required by the executable.
- The `ldd` command shows the shared-library paths used by a dynamically linked program. A static executable may be reported as not a dynamic executable.
- `char`, `int`, `float`, `double` and other C data types use different amounts of memory. Their sizes can depend on the system architecture and compiler.
- A process has its own virtual address space, which is divided into memory segments.
- The **Text segment** stores program instructions. The **Data segment** stores initialized global and static variables. The **BSS segment** stores uninitialized global and static variables.
- The **Heap** is used for memory allocated dynamically, for example with `malloc()`. The **Stack** is used for local variables and function calls.
- In the usual process memory layout shown in the lab, the Text and Data/BSS areas are at lower addresses, the Heap grows upward, and the Stack is at higher addresses and grows downward.
- In `usage.c`, the pointer variable itself is stored separately from the integer memory it points to. The pointer holds the Heap address.
- Memory addresses can change between program runs. The exact sizes and address layout can also differ between systems.

## Why these programs were used
- To understand how a C program gets information about its process.
- To learn the role of C header files and compiled libraries.
- To compare static linking and dynamic linking.
- To understand how Linux executable files use the ELF format.
- To practise checking executable information and library dependencies with `readelf` and `ldd`.
- To learn how much memory different C data types use.
- To understand the purpose of the Text, Data, BSS, Heap and Stack segments.
- To see where global, static, local and dynamically allocated variables are stored.
- To practise using pointers and dynamic memory allocation.

## Learning outcomes
After completing these labs, I learned how to:
- Display process and parent process IDs using `getpid()` and `getppid()`.
- Display the current time using functions from `time.h`.
- Explain the difference between header files and compiled library files.
- Describe static and dynamic linking and their main differences.
- Inspect ELF headers, program headers and dynamic sections using `readelf`.
- Check shared-library dependencies using `ldd`.
- Use `sizeof()` to find the size of C data types.
- Identify the five main process memory segments: Text, Data, BSS, Heap and Stack.
- Explain the difference between initialized and uninitialized global/static variables.
- Print variable and pointer addresses using `%p`.
- Allocate memory dynamically using `malloc()`.
- Explain how a pointer can be stored on the Stack while pointing to data on the Heap.
- Understand that each process has its own virtual address space managed by the operating system.

## Compile and run

### Basic C programs
Using GCC in a Linux terminal:

```bash
gcc datatype.c -o datatype
./datatype

gcc varadd.c -o varadd
./varadd

gcc usage.c -o usage
./usage
```

### Process information program
The `procinfo.c` program uses POSIX functions, so compile and run it in Ubuntu or another Linux environment:

```bash
gcc procinfo.c -o procinfo
./procinfo
```

### Static and dynamic linking
Create a dynamically linked executable:

```bash
gcc procinfo.c -o procinfo_dynamic
```

Create a statically linked executable (static versions of the required libraries must be installed):

```bash
gcc -static procinfo.c -o procinfo_static
```

### Inspecting ELF executables
Run these commands on the dynamically linked executable:

```bash
readelf -h procinfo_dynamic
readelf -l procinfo_dynamic
readelf -d procinfo_dynamic
```

### Checking library dependencies

```bash
ldd procinfo_dynamic
ldd procinfo_static
```

The static executable may display `not a dynamic executable`.

## Note
- These programs and exercises are for learning C libraries, process information, linking, ELF executables, data types and memory management.
- `procinfo.c`, `readelf` and `ldd` are intended for Linux or another suitable POSIX environment.
- A static build may fail if the required static libraries are not installed.
- Data type sizes and memory addresses can vary between systems.
- `malloc()` allocates memory on the Heap. Dynamically allocated memory should be released with `free()` when it is no longer needed. The provided `usage.c` example demonstrates allocation and pointer use; it does not include a `free()` call.
- The executable path printed by `procinfo.c` is the literal `/proc/self/exe` text; the program does not resolve that symbolic link to the full executable path.
