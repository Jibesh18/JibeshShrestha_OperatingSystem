# Operating Systems – Race Conditions, Thread Synchronization and Deadlocks

## About
This folder contains the C programs and practical exercises from three Operating Systems labs: **Race Conditions**, **Thread Synchronization**, and **Deadlocks and Deadlock Mitigation**. The labs explain how threads share process memory, how unsynchronized access can cause incorrect results, how mutexes and semaphores coordinate threads, and how inconsistent lock ordering can cause deadlocks.

## Files and what they do

### Lab 1 – Race Conditions
- **`race1.c` – Bank Account Race Condition:** Creates two threads. One deposits 10 and the other withdraws 10 for 100,000 iterations. Both threads access the shared `bank_balance` without a lock. The `usleep(1)` delay makes overlapping access more likely.
- **`race2.c` – Shared Log Buffer:** Creates three threads. Each thread writes its ID into the shared `log_buffer` five times. All threads use the same `log_index` without synchronization, so entries can overwrite one another.

### Lab 2 – Thread Synchronization
- **`bank.c` – Bank Account Race Condition:** Runs a depositor and a withdrawer thread that update the same global bank balance one million times each without synchronization.
- **`corruption.c` – Shared Log Buffer Corruption:** Three threads write the letters A, B and C into one shared character array. They update the shared `log_index` without a lock.
- **`mutex.c` – Protecting a Critical Section with a Mutex:** Uses `pthread_mutex_lock()` and `pthread_mutex_unlock()` to protect changes to `bank_balance`. Only one thread can update the balance inside the critical section at a time.
- **`semaphore.c` – Limiting Database Connections with a Semaphore:** Creates five threads and uses a semaphore initialized to 3. This allows up to three threads to use the simulated database at the same time. Other threads wait until a permit becomes available.

### Lab 3 – Deadlocks and Deadlock Mitigation
- **`deadlock.c` – Circular Wait Deadlock:** Creates two threads that lock two mutexes in opposite orders. Each thread holds one lock and waits for the other, causing the program to hang.
- **`deadlock2.c` – Deadlock Prevention with Lock Ordering:** Makes both threads acquire `lock_A` before `lock_B`. Using the same lock order prevents circular wait and allows both transfers to finish.

## Observations
- A race condition occurs when multiple threads access and modify shared data without proper synchronization.
- Threads in the same process share global variables and other process resources. Their execution order depends on the operating system scheduler.
- Operations such as increasing or decreasing a shared variable are not automatically safe when multiple threads perform them at the same time. Updates can be lost or overwritten.
- In `race1.c` and `bank.c`, the expected final balance is 1000 because the deposits and withdrawals should cancel each other. An unsynchronized run may produce a different result.
- In `race2.c` and `corruption.c`, multiple threads can read the same `log_index` and write to the same array position. This can cause missing or repeated log entries.
- The exact output of a race-condition program can change between runs. In standard C, an unsynchronized data race is undefined behavior, so no particular result is guaranteed.
- A mutex protects a critical section by allowing only one thread at a time to hold the lock. The mutex in `mutex.c` prevents lost updates and keeps the final balance at 1000.
- A semaphore is a counting synchronization tool. In `semaphore.c`, the initial value of 3 allows three database threads to use the resource at once. The other threads wait for a permit.
- `sem_wait()` takes a permit, while `sem_post()` returns a permit. `sem_destroy()` cleans up the semaphore after the threads finish.
- A deadlock can occur when threads hold locks while waiting for locks held by one another.
- The four Coffman conditions for deadlock are mutual exclusion, hold and wait, no preemption and circular wait.
- In `deadlock.c`, the two threads acquire the mutexes in opposite orders, creating circular wait. The program does not reach its final balance message and must be stopped manually with Ctrl+C.
- In `deadlock2.c`, both threads acquire `lock_A` first and then `lock_B`. Consistent lock ordering prevents circular wait.
- `pthread_join()` makes the main thread wait until the specified thread finishes.
- `usleep(1)` and `usleep(1000)` are short delays used in the examples to make thread interleaving or a context switch more likely. A delay does not guarantee a particular output.

## Why these programs were used
- To understand how threads share data inside the same process.
- To observe how race conditions can produce lost updates and corrupted shared data.
- To practise creating and joining threads with `pthread_create()` and `pthread_join()`.
- To understand why shared variables need protection when multiple threads update them.
- To learn how a mutex protects a critical section.
- To understand how a counting semaphore limits access to a shared resource.
- To observe how inconsistent mutex ordering can create a deadlock.
- To learn how using a fixed lock order can prevent circular wait and avoid deadlock.

## Learning outcomes
After completing these labs, I learned how to:
- Explain what a race condition is and why it happens.
- Identify shared variables and critical sections in multithreaded programs.
- Create threads using `pthread_create()` and wait for them using `pthread_join()`.
- Explain why the result of an unsynchronized data race is unpredictable.
- Protect shared data with `pthread_mutex_lock()` and `pthread_mutex_unlock()`.
- Initialize and destroy a mutex using `pthread_mutex_init()` and `pthread_mutex_destroy()`.
- Use a semaphore with `sem_init()`, `sem_wait()`, `sem_post()` and `sem_destroy()`.
- Explain the difference between a mutex and a counting semaphore.
- Describe the four Coffman conditions required for deadlock.
- Recognize circular wait when threads acquire locks in different orders.
- Prevent circular wait by acquiring locks in a consistent global order.

## Compile and run

Use GCC in Ubuntu or another Linux environment. Compile the programs with the `-pthread` option.

### Lab 1 – Race Conditions

```bash
gcc race1.c -o race1 -pthread
./race1

gcc race2.c -o race2 -pthread
./race2
```

### Lab 2 – Thread Synchronization

```bash
gcc bank.c -o bank -pthread
./bank

gcc corruption.c -o corruption -pthread
./corruption

gcc mutex.c -o mutex -pthread
./mutex

gcc semaphore.c -o semaphore -pthread
./semaphore
```

### Lab 3 – Deadlocks and Deadlock Mitigation

```bash
gcc deadlock.c -o deadlock -pthread
./deadlock
```

The `deadlock` program is designed to hang because of circular wait. Stop it manually by pressing **Ctrl+C**.

Compile and run the fixed lock-ordering version:

```bash
gcc deadlock2.c -o deadlock2 -pthread
./deadlock2
```

## Note
- These programs are intended for Linux or another suitable POSIX environment.
- The C source files in this folder are transcribed from the code screenshots in the lab PDFs, keeping their displayed filenames and code logic. No synchronization or code fixes have been added to the examples.
- Some programs intentionally contain race conditions or a deadlock. Their output may vary, and the deadlock example is expected not to finish.
- The short `usleep()` delays only make thread overlap more likely; they do not guarantee a specific output.
- Always use `pthread_join()` to wait for the threads before printing the final result.
- The programs use `-pthread` when compiling so the POSIX thread library is linked correctly.

