# CPU Scheduling: Short Notes and Worked Examples

This file explains the main CPU scheduling ideas and shows worked examples for three algorithms: First Come First Served (FCFS), Shortest Job First (SJF) without interruption, and Shortest Job First with interruption (also called Shortest Remaining Time First). Each example has a Gantt chart and the waiting and turnaround times.

## Contents

| File | Description |
|---|---|
| `CPU Scheduling.pdf` | Short notes, formulas, and 5 solved questions with step-by-step working |

## Key Terms

- **CPU scheduling:** deciding which process gets the CPU next, so the CPU stays busy.
- **Ready queue:** the processes in memory that are waiting for their turn on the CPU.
- **I/O-bound process:** spends most of its time waiting for input or output.
- **CPU-bound process:** spends most of its time doing calculations.
- **Burst time (BT):** how long a process needs the CPU.
- **Arrival time (AT):** when a process enters the ready queue.
- **Non-preemptive:** a running process cannot be interrupted until it finishes.
- **Preemptive:** a running process can be paused if another process needs less time.

## Formulas

| Metric | Formula |
|---|---|
| Completion Time (CT) | The time a process finishes (the end of its last Gantt chart block) |
| Turnaround Time (TAT) | CT − AT |
| Waiting Time (WT) | TAT − BT |
| Average Waiting Time | Total WT ÷ number of processes |
| Average Turnaround Time | Total TAT ÷ number of processes |

## Algorithms Covered

| Algorithm | Type | How it picks the next process |
|---|---|---|
| FCFS | Non-preemptive | The process that arrived first runs first |
| SJF | Non-preemptive | The shortest burst time among waiting processes runs next |
| SJF (SRTF) | Preemptive | The process with the least time remaining runs, and it can interrupt the current one |

## Results Summary

| Question | Algorithm | Avg. Waiting Time | Avg. Turnaround Time |
|---|---|---|---|
| 1 | FCFS | 17 ms | 27 ms |
| 2 | SJF (non-preemptive) | 7 ms | 13 ms |
| 3 | SJF (preemptive) | 6.5 ms | 13 ms |
| 3 | SJF (non-preemptive) | 7.75 ms | 14.25 ms |
| 4 | SJF (non-preemptive) | 2.67 ms | 5.5 ms |
| 4 | SJF (preemptive) | 2.67 ms | 5.5 ms |
| 5 | SJF (non-preemptive) | 2.2 ms | 5.4 ms |
| 5 | SJF (preemptive) | 2.2 ms | 5.4 ms |

## Key Takeaways

- **FCFS can be slow for short jobs.** In Question 1, two short processes waited behind a 24 ms process, so the average wait was 17 ms.
- **SJF gives lower waiting times than FCFS** on the same kind of workload, because short jobs finish first.
- **Preemptive SJF is better when a short job arrives while a long one is running.** In Question 3 it lowered the average wait from 7.75 ms to 6.5 ms.
- **Both versions can give the same result.** In Questions 4 and 5, no running process was ever interrupted, so the schedules were identical. In Question 4, a tie in remaining time (P4 and P5) did not cause an interruption, since only a strictly shorter time interrupts.

## How to Solve a Scheduling Question

1. List each process with its arrival and burst times.
2. At each moment, decide which process runs next using the algorithm's rule.
3. Draw the Gantt chart and read off each completion time.
4. Calculate TAT (CT − AT) and WT (TAT − BT) for each process.
5. Divide the totals by the number of processes to get the averages.