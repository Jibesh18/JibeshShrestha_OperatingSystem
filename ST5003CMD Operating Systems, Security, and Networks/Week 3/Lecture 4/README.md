# Week 3, Lecture 4: Data Types and Memory Segments

This folder covers how a data type decides how much memory a variable needs, and where different kinds of variables are stored inside a running process (Text, Data, BSS, Heap and Stack).

## Contents

| File | Description |
|---|---|
| `Lab4.pdf` | Lab 4 report: data type sizes, memory segments, and address mapping |
| `Knowledge_Check.pdf` | 10 short questions and answers on data types and memory layout |
| `datatype.c` | Prints the size in bytes of each data type |
| `varadd.c` | Prints the addresses of variables in each memory segment and the gap between the stack and the heap |
| `usage.c` | Shows a pointer on the stack that points to a value on the heap |

## What was done in this lecture

### 1. Data type sizes (`datatype.c`)
- The program prints how many bytes each data type takes, for example `char` is 1 byte and `double` is 8 bytes.
- **Idea:** the data type tells the OS how much memory to give a variable.

### 2. Variable addresses in each segment (`varadd.c`)
- The program prints the address of variables that live in different memory segments (Data, BSS, Heap, Stack).
- It also shows the gap between the stack and the heap.
- **Idea:** where a variable is declared decides which segment it lands in, and the addresses show the layout of the process.

### 3. Stack pointer to heap value (`usage.c`)
- A pointer variable is stored on the stack, but the value it points to is stored on the heap.
- **Idea:** a pointer and the memory it points to can be in different segments.

## Key terms explained

| Term | Meaning |
|---|---|
| **Data type** | Tells what kind of value a variable holds (number, letter) and how much memory it needs |
| **Byte** | The basic unit of memory. `char` uses 1 byte and `double` uses 8 bytes |
| **Process memory layout** | The way the OS divides a running program's memory into segments |
| **Text segment** | Holds the program's machine code. It is fixed in size (immutable) and sits at the lowest addresses |
| **Data segment** | Holds global and static variables that have a starting value |
| **BSS segment** | Holds global and static variables with no starting value. They are set to 0 |
| **Heap** | Memory allocated at run time (for example with `malloc`). It must be released with `free()` |
| **Stack** | Holds local variables and function calls. It is dynamic and sits at the highest addresses |
| **Memory leak** | Memory taken from the heap but never released with `free()`, so it is wasted |
| **Pointer** | A variable that stores a memory address |
| **`ptr`** | The address the pointer points to |
| **`&ptr`** | The address of the pointer variable itself |
| **`%p`** | `printf` format for printing an address. It expects a `void *` |
| **`(void *)` cast** | Used when printing a pointer with `%p`, because `%p` only reads `void *` pointers |
| **Virtual address** | The address a process sees. The OS maps it to real memory |
| **Page table** | The structure the OS uses to track which memory belongs to which process |

## Memory layout (low to high addresses)

```
Low addresses
+---------+
|  Text   |  program code
+---------+
|  Data   |  initialised globals/statics
+---------+
|  BSS    |  uninitialised globals/statics (zero)
+---------+
|  Heap   |  grows upward (malloc)
+---------+
|   ...   |  gap between heap and stack
+---------+
|  Stack  |  grows downward (local variables)
+---------+
High addresses
```

## Key points from the Knowledge Check

- **Data vs BSS:** Data stores variables with a starting value, BSS stores variables with no starting value.
- **Why the stack is high and text is low:** the text segment is fixed in size, while the stack is dynamic and needs room to grow.
- **When a function returns:** its stack memory is freed automatically.
- **Forgetting `free()`:** causes a memory leak.
- **Separate memory per process:** each process has its own memory space, tracked by the OS using page tables.

## How to compile and run

```bash
gcc datatype.c -o datatype
./datatype

gcc varadd.c -o varadd
./varadd

gcc usage.c -o usage
./usage
```

## Conclusion

Every variable has a type that fixes its size, and every variable lives in a specific segment of the process. Knowing the layout (Text, Data, BSS, Heap, Stack) explains where data is stored, how long it lives, and why heap memory must be freed manually.