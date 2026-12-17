# OS Lab: C Functions and Process Creation (fork)

Summary of the C programs from three lab reports (Functions/Fork/Exec, OS 5 Lab, OS 6 Lab). All programs were written in `nano` on Ubuntu (VirtualBox) and compiled with `gcc`.

**Compile and run any file:**
```
gcc <file>.c -o <name>
./<name>
```

---

## Quick Overview

| File | Topic | Output |
|---|---|---|
| `pid.c` | Creating a process with `fork()` | PID printed 3 times |
| `function.c` | Function, no args, no return | `Hello from function!` x2 |
| `func.c` | Functions with args and return | sum 25, diff 5, mul 1000000 |
| `fork.c` | Two `fork()` calls | 4 processes (no output) |
| `fork2.c` | Parent vs child memory | Child: 200, Parent: 100 |
| `withoutav.c` | Type 1: no args, no return | `No_Arguments_and_No_Return!` |
| `returnvalue.c` | Type 2: no args, with return | `Got: 42` |
| `argument.c` | Type 3: args, no return | `Sum is: 8` |
| `withbothreturn.c` | Type 4: args and return | `Result: 8` |
| `process_approach.c` | 3 children + `wait()` | 3 sums, then parent exit message |

---

## Part 1: Functions, Fork, Exec

### `pid.c` - Process Creation
- **Goal:** create a new process using `fork()`.
- **What it does:** prints the PID, calls `fork()`, then prints the PID again.
- **Output:** "Before fork" prints once (e.g. PID 4417). "After fork" prints twice (parent 4417, child 4418).
- **Why:** before `fork()` only one process exists. After it, the parent and the child both run the next `printf`.
- **Used:** `fork()` (clone the process), `getpid()` (get the process ID).

### `function.c` - Function (no arguments, no return)
- **Goal:** call a function that takes nothing and returns nothing.
- **What it does:** `print_msg()` is written once and called twice from `main()`.
- **Output:** `Hello from function!` appears twice.
- **Why:** shows **code reuse**.

### `func.c` - Function (with arguments and return)
- **Goal:** pass values into functions and use the returned results.
- **Functions:** `jode(a,b)` adds, `ghatau(a,b)` subtracts, `mul(a,b)` multiplies.
- **Output:** sum = 25, difference = 5, multiplication = 1000000.
- **Flow:** `main()` calls each function, stores the result in a variable, prints it, then returns 0 (success).
- **Extra:** `time ./func` was used to measure run time (about 0.006s).

### `fork.c` - Two `fork()` calls
- **Goal:** find how many processes two `fork()` calls create.
- **Answer:** **4 processes** (2^2): the original parent plus 3 new ones.
- **How:**
  - 1st fork: P0 creates P1 (2 processes).
  - 2nd fork: P0 creates P2 and P1 creates P3 (4 processes).

### `fork2.c` - Parent vs child memory
- **Goal:** show that parent and child do **not** share variables.
- **What it does:** `shared_var = 100`, then `fork()`. The child sets it to 200 and prints. The parent waits, then prints.
- **Output:** `Child: 200`, then `Parent: 100`.
- **Why:**
  - `fork()` gives the child its **own copy** of memory.
  - The child's change does not affect the parent.
  - `wait(NULL)` makes the parent wait, so the child prints first.
  - The variable's name says "shared" but it is **not** shared.
- **Memory layout:** each process has its own Stack, Heap, Data/BSS and Text. In the parent, `pid` = the child's PID. In the child, `pid` = 0.

### Learning outcomes
- `fork()` returns **0 in the child** and **the child's PID in the parent**.
- Each process has its own address space.
- `wait()` keeps output in a predictable order.
- The OS uses **copy-on-write**: memory is copied only when changed.
- A function call stays in the same process. `fork()` creates a new, separate process.

---

## Part 2: OS 5 Lab - Four Types of C Functions

C functions are classified by two questions: **Does it take arguments? Does it return a value?**

| Type | File | Signature | Args | Return | Output |
|---|---|---|---|---|---|
| 1 | `withoutav.c` | `void print_something(void)` | No | No | `No_Arguments_and_No_Return!` |
| 2 | `returnvalue.c` | `int get_fixed_number(void)` | No | Yes | `Got: 42` |
| 3 | `argument.c` | `void print_sum(int a, int b)` | Yes | No | `Sum is: 8` |
| 4 | `withbothreturn.c` | `int add(int a, int b)` | Yes | Yes | `Result: 8` |

### Purpose of each type
- **Type 1:** does an action, needs no input, gives no data back.
- **Type 2:** produces data without outside input (here, always 42).
- **Type 3:** takes input and does something with it (like printing), but returns nothing.
- **Type 4:** the most common type. Takes input, processes it, returns a result.

### Key meanings
- `void` return type means nothing is sent back.
- `void` or `()` parameters means no data is passed in.
- `return` exits the function immediately and passes a value back.
- Arguments are **passed by value**, so the function works on copies.
- Each call creates a **stack frame** that is removed when it returns.
- A function must be declared or defined **before** it is called.
- A non-void function must return a value on every path.

---

## Part 3: OS 6 Lab - Multi-processing and Synchronization

### `process_approach.c`
- **Goal:** see one parent split into several independent child processes.
- **What it does:**
  - The parent forks **3 children** one after another.
  - Child 1 computes 10+5, Child 2 computes 50+25, Child 3 computes 100+200.
  - Each child prints its result and exits with `return 0;`.
  - The parent calls `wait(NULL)` three times, then prints its final message.
- **Output:**
  ```
  [Parent Process] Forking children to perform parallel calculations...
  [Child Process 1] Math: 10 + 5 = 15
  [Child Process 2] Math: 50 + 25 = 75
  [Child Process 3] Math: 100 + 200 = 300
  [Parent Process] All children finished their work. Exiting.
  ```

### Code used and what it means
- `fork()`: creates a child. Returns 0 in the child, the child's PID in the parent, and -1 on failure (this program does not check for failure).
- `pid_t`: the data type for process IDs.
- `return 0;` inside each `if` block: makes the child leave `main()` and stop. Without it, the child would keep running and fork more children.
- `wait(NULL)`: pauses the parent until one child ends. Three children need three calls. This also prevents **zombie processes**.
- `unistd.h` gives `fork()`. `sys/wait.h` gives `wait()`.
- `calculate_sum` is a Type 3 function (takes arguments, returns nothing).

### Observation: is the child output order fixed?
- **No.** Children may print as 1, 2, 3 or 2, 1, 3 or 3, 1, 2.
- The parent's first line is always first. The final line is always last (because of `wait`).
- **Why:** after `fork()`, each process waits in the kernel's ready queue. The scheduler (Linux uses the Completely Fair Scheduler) decides who runs next.
  - Multi-core: children can truly run in parallel, and whoever reaches `printf` first prints first.
  - Single core: processes take turns (context switches).
  - A process can be paused (preempted) at any moment.
- This is **asynchronous execution**. Only the parent is synchronized with the children. The children are not synchronized with each other.

---

## Final Conclusion
- Functions run **inside the same process** and make code reusable.
- `fork()` creates a **new process** with its own copy of memory.
- `wait()` lets the parent synchronize with its children.
- Child output order is **not guaranteed** unless the program adds synchronization.
