# CPU Scheduling: Solved Questions 1 to 10

This file contains ten solved CPU scheduling questions. Each solution shows the process table, a Gantt chart, the completion, turnaround and waiting times, and the averages. Five scheduling methods are covered: First Come First Served (FCFS), Shortest Job First (SJF), Shortest Remaining Time First (SRTF), Priority, and Round-Robin.

## Contents

| File | Description |
|---|---|
| `CPU Scheduling Questions 1-10.pdf` | Solutions to ten scheduling questions with Gantt charts and calculations |

## Rules Used in All Questions

- **Priority:** a lower number means higher priority (1 is the highest).
- **Ties:** if two processes tie, the one that arrived earlier goes first, then the lower process ID.
- **Round-Robin arrivals:** if a new process arrives at the exact moment a time quantum ends, the new process joins the queue before the paused process.
- **Idle time:** if no process has arrived yet, the CPU stays idle until one does.

## Formulas

| Metric | Formula |
|---|---|
| Turnaround Time (TAT) | Completion Time (CT) − Arrival Time (AT) |
| Waiting Time (WT) | TAT − Burst Time (BT) |
| Average TAT | Sum of all TAT ÷ number of processes |
| Average WT | Sum of all WT ÷ number of processes |

## Methods Covered

| Method | Preemptive? | How the next process is chosen |
|---|---|---|
| FCFS | No | Earliest arrival first |
| SJF | No | Shortest burst time among waiting processes |
| SRTF (preemptive SJF) | Yes | Least remaining time, and it can interrupt the current process |
| Priority (non-preemptive) | No | Highest priority among waiting processes |
| Priority (preemptive) | Yes | Highest priority, and it can interrupt the current process |
| Round-Robin | Yes | Each process gets a fixed time slice (quantum) in turn |

## Results Summary

| Q | Method | Processes | Avg. TAT (ms) | Avg. WT (ms) |
|---|---|---|---|---|
| 1 | FCFS | 3 | 9.33 | 5.33 |
| 2 | SJF (non-preemptive) | 4 | 10.25 | 5.75 |
| 3 | Round-Robin (q = 2) | 4 | 10.50 | 7.00 |
| 4 | Priority (non-preemptive) | 4 | 4.50 | 1.00 |
| 5 | SRTF | 5 | 14.00 | 8.00 |
| 6 | Priority (preemptive) | 5 | 11.40 | 7.40 |
| 7 | Round-Robin (q = 3) | 5 | 10.20 | 6.20 |
| 8 | Priority (preemptive) | 6 | 9.33 | 5.17 |
| 9 | SRTF | 7 | 12.00 | 6.86 |
| 10 | Round-Robin (q = 2) | 8 | 13.00 | 9.00 |

The workloads differ in every question, so compare methods only within a question, not across them.

## Key Takeaways

- **Idle time can occur.** In Questions 4 and 9, the CPU waited with nothing to run because no process had arrived yet.
- **Preemptive methods help urgent or short jobs.** A newly arrived process with higher priority or less remaining time can take over the CPU right away (Questions 5, 6, 8 and 9).
- **Low-priority processes can be delayed for a long time.** In Question 8, P1 ran for 1 ms and then waited until 19 ms to resume. It did finish, so it was not starved forever, but this shows the risk of priority scheduling.
- **Round-Robin shares the CPU fairly.** Every process gets regular turns, but with more processes (Question 10) the average waiting time grows.

## How to Solve a Scheduling Question

1. List each process with its arrival time, burst time and priority.
2. Step through time and pick the next process using the method's rule.
3. Draw the Gantt chart, marking any idle gaps.
4. Read each completion time from the chart.
5. Calculate TAT (CT − AT) and WT (TAT − BT) for each process.
6. Divide the totals by the number of processes to get the averages.