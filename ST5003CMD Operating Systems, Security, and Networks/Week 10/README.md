# C Programming – Lecture 10, OS Lab 7, OS Lab 8 and Lecture 11

## About
This folder contains the C programs practised in **Lecture 10 (Arrays, Strings and Structures)**, **OS Lab 7 (Process Control Block)**, **OS Lab 8 (POSIX Threads)** and **Lecture 11 (Shared Memory and Race Conditions)**. The programs cover basic C data structures, processes, threads and shared data.

## Files and what they do

### Lecture 10 – Arrays, Strings and Structures
- **`array1.c` – Array:** Displays selected values from an array and shows how elements are accessed using indexes.
- **`array.c` – 1D Array:** Changes an array element and reads another element using its index.
- **`arrayd.c` – Array and Pointers:** Prints array addresses and values to show how an array name refers to its first element and how pointer arithmetic works.
- **`array2.c` – 2D Array:** Uses a two-dimensional array with rows and columns, reads an element and changes another element.
- **`string.c` – String:** Shows how characters are stored in a character array and printed as a string.
- **`string2.c` – String List:** Stores multiple words in a two-dimensional character array and accesses a word or character using indexes.
- **`struct.c` – Structure:** Groups student information such as ID, grade and name into one structure. The updated version creates and displays three student records.

### OS Lab 7 – Process Control Block
- **`structpcb.c` – Process Table:** Defines a `PCB` structure and stores details for three processes, including PID, state, program counter, CPU registers and burst time.

### OS Lab 8 – POSIX Threads
- **`thread.c` – Basic Thread Creation:** Creates a new thread using `pthread_create()` and displays messages from the main thread and the new thread.
- **`thread2.c` – Thread Joining:** Creates a thread and uses `pthread_join()` so the main thread waits until the new thread finishes.
- **`thread3.c` – Concurrent Execution:** Runs a main thread and a child thread with loops and short delays using `sleep()`. Their messages can appear in an interleaved order.
- **`thread4.c` – Passing Arguments to a Thread:** Passes a value to a new thread using a pointer and displays the received value.
- **`thread5.c` – Sequential Execution:** Calls two functions one after another and shows how their work is completed sequentially.
- **`thread6.c` – Parallel Execution:** Creates two threads to perform separate tasks and uses `pthread_join()` to wait for both to finish.

### Lecture 11 – Shared Memory and Race Conditions
- **`ipc.c` – Shared Memory:** Uses `mmap()` with `MAP_SHARED` and `MAP_ANONYMOUS` so the parent and child processes can access the same integer. The child changes the value from 50 to 99.
- **`ra.c` – Race Condition:** Creates two threads that increment the same shared counter 100,000 times each without a lock. Some increments may be lost.
- **`sync.c` – Synchronized Threads:** Uses a mutex lock to protect the shared counter while two threads increment it. The expected final value is 200,000.
- **`async.c` – Parallelism with Local Counters:** Each thread increments its own local counter and returns its result. The main thread combines the two results to get 200,000.

## Observations
- Array indexes are used to access individual elements, starting from index `0`.
- A one-dimensional array stores values in a sequence, while a two-dimensional array stores values in rows and columns.
- An array name usually refers to the address of its first element when used in expressions.
- A C string is a character array that ends with the null character `\0`.
- A structure groups different types of information under one name. The dot (`.`) operator accesses its members.
- The process table program displays three process records with different states: Running (`X`), Ready (`R`) and Waiting (`W`).
- The structure may contain padding bytes added by the compiler for memory alignment.
- `pthread_create()` starts a new thread, while `pthread_join()` makes the main thread wait for that thread to finish.
- Threads in the same process can run concurrently and share the process's data.
- `sleep()` adds a delay, which can make the output from different threads appear interleaved.
- A value can be passed to a thread using a pointer argument.
- Sequential execution completes one task after another. Parallel execution allows separate threads to work at the same time.
- With `ipc.c`, the child changes the shared memory value to 99, and the parent can see the updated value.
- With `ra.c`, two threads update the same counter without synchronization, so the actual result may be lower than the expected 200,000.
- With `sync.c`, the mutex allows only one thread at a time to update the shared counter, producing the expected result of 200,000.
- With `async.c`, each thread uses a private counter, and the main thread safely adds the two returned results.

## Why these programs were used
- To practise declaring, initializing, reading and updating arrays.
- To understand how array indexes, memory addresses and pointers are related.
- To learn how strings are stored and accessed in C.
- To practise grouping related data using structures.
- To understand how a simple process table can represent information kept about processes by an operating system.
- To learn how to create, run and manage threads in C.
- To understand why `pthread_join()` is needed before a program finishes.
- To observe concurrent, sequential and parallel execution.
- To learn how to pass values to threads using pointers.
- To understand how parent and child processes can share memory.
- To see how a race condition happens when threads update shared data at the same time.
- To practise using a mutex to protect shared data.
- To compare shared variables with separate local variables in threaded programs.

## Learning outcomes
After completing these programs, I learned how to:
- Create and use one-dimensional and two-dimensional arrays.
- Access and update array elements using indexes.
- Understand basic array-to-pointer behaviour and pointer arithmetic.
- Declare character arrays and work with strings.
- Create structures, initialize records and access structure members.
- Use a structure array to represent a simple process table.
- Recognize that compilers may add padding to structure members for memory alignment.
- Create threads using `pthread_create()` and wait for them using `pthread_join()`.
- Understand basic concurrency and the difference between sequential and parallel execution.
- Pass arguments to a thread using pointers.
- Share memory between parent and child processes using `mmap()`.
- Explain how a race condition can cause lost updates.
- Use `pthread_mutex_lock()` and `pthread_mutex_unlock()` to protect a shared variable.
- Use local counters to avoid multiple threads changing the same variable.
- Combine thread results in the main function.
- Understand why synchronization is important when working with shared data.

## Compile and run

### Basic C programs
Using GCC in a terminal:

```bash
gcc filename.c -o program
./program
```

For example:

```bash
gcc structpcb.c -o pcb
./pcb
```

On Windows, if GCC is installed:

```bash
gcc structpcb.c -o pcb.exe
pcb.exe
```

### POSIX thread programs
These programs use POSIX threads and Linux functions. Compile and run them in Ubuntu or another Linux environment with GCC. Add `-pthread` when compiling thread programs.

For example:

```bash
gcc thread.c -o thread -pthread
./thread
```

### Shared-memory program

```bash
gcc ipc.c -o ipc
./ipc
```

### Race-condition program

```bash
gcc ra.c -o ra -pthread
./ra
```

### Mutex program

```bash
gcc sync.c -o sync -pthread
./sync
```

### Local-counter parallel program

```bash
gcc async.c -o async -pthread
./async
```

Replace the filename and output name to compile another program. For example, use `thread2.c` and `thread2` for the second Lab 8 program.

## Note
- The programs are practice examples for learning C arrays, strings, structures, process tables, shared memory and threads.
- Lab 8 and Lecture 11 programs use Linux/POSIX functions and are intended to run in Ubuntu or another Linux environment.
- On Windows, use WSL or a Linux virtual machine to compile and run the POSIX programs.
- The output order of concurrent threads may change between runs.
- The actual counter in `ra.c` can vary because the program intentionally demonstrates a race condition.
- The output of the basic C programs may depend on the values initialized in each program.
