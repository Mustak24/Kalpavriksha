# FCFS - Based OS Process Scheduling Simulator

## 1. Project Title

Design and Implementation of a FCFS Based Operating System Process Scheduler using Queues and HashMap in C

## 2. Objective

The goal of this project is to simulate a simplified CPU process scheduler similar to that of a modern operating system. The simulator will maintain processes using a Process Control Block PCB stored in a HashMap and manage process execution through Ready, Waiting, and Terminated queues.

The scheduler must support:

- FCFS based scheduling
- I/O blocking and I/O completion
- Process creation, termination, and inspection at runtime
- Execution timeline and logging
- Simulation of CPU time and I/O time

This project demonstrates concepts of OS scheduling, process state transitions, data structures, and CPU scheduling mechanics.

## 3. Key Concepts:

### CPU Burst

Time spent actively executing on the CPU.

This includes:

- arithmetic
- logic operations
- memory accesses (but not I/O and system calls)

This is what CPU schedulers consider as actual computation.

### I/O Burst

Time waiting for I/O operations:

- disk read/write
- network I/O
- keyboard/mouse input
- OS system call waiting

The process does not use CPU during this period.

## 4. System Architecture Overview

The simulator consists of:

### PCB Hashmap

- Key: PID
- Value: PCB structure containing process name, burst time, I/O timing, state, etc.

### Queues (Linked List based)

- Ready Queue: runnable processes in the Ready state
- Waiting Queue: processes performing I/O
- Terminated Queue: processes that have finished execution

### Scheduler

- Picks the process to be executed based on FCFS
- Simulates CPU burst and I/O events

### System Clock

- Drives CPU burst progression
- Updates waiting I/O times
- Triggers scheduling decisions

## 5. Input Specification

Input Process details and kill events

```text
<process_name> <pid> <burst_time> <io_start_time> <io_duration>
KILL PID <kill_time>
```

Example:

```text
chrome     101 10 4 3
vscode     102 8  3 2
terminal   103 6  2 3
spotify    104 5  0 0
notepad    105 7  5 2
KILL 102 7
KILL 105 10
```

## 6. Functional Requirements

### 6.1 Process Initialization

When program starts:

- Enter process details in the provided format
- Details should be stored in the Process Control Block
- Process should be ready to start execution

### 6.2 Scheduling Behavior

**1. Pick next process in ready queue**

Scheduler always selects the process to executed based on First-Come-First-Serve FCFS basis

**2. Running a Process**

Simulate CPU burst using: `sleep(1)` per time unit

Each tick:

- Keep track of the execution time
- Check for I/O requests
- Update I/O waiting times

**3. I/O Handling**

If the process reaches its defined I/O start time (time after which the process began executing)

- Move process to Waiting Queue
- Keep track of the I/O operation remaining time
- After I/O completes the process should be ready for execution again

> **NOTE**
>
> I/O operations of all processes happen in parallel. Hence the I/O execution time of all processes in the waiting queue should be updated at every tick
>
> I/O operations start at the end of the current tick

**4. Termination**

Occurs when a process completes execution or when kill event occurs:

- Move process to Terminated Queue
- If a `KILL pid t` is scheduled, it is applied at the start of tick `t`. If the process is running and kill occurs at tick `t`, it is terminated immediately (removed from all queues) and its completion_time is recorded as `t` (the time of the kill event).

## 7. Expected Output

After all the processes have terminated remove them from terminated queue and display the following details:

- PID
- Process Name
- Total Burst time
- I/O time
- Turnaround time
- Waiting time

**NOTE** As we are taking the input of all processes at the same time, arrival time of all processes will be 0

## 8. State Transitions

## Test Case 1

### Input

All processes arrive at time 0.

| Name | PID | CPU Burst | I/O Start | I/O Duration |
|---|---|---|---|---|
| chrome | 101 | 10 | 4 | 3 |
| vscode | 102 | 6 | - | - |
| notes | 103 | 4 | 2 | 2 |

### Expected Output

| PID | Name | CPU | IO | Turnaround | Waiting |
|---|---|---|---|---|---|
| 101 | chrome | 10 | 3 | 18 | 8 |
| 102 | vscode | 6 | 0 | 10 | 4 |
| 103 | notes | 4 | 2 | 20 | 16 |

## Test Case 2

### Input

| Name | PID | CPU Burst | I/O Start | I/O Duration |
|---|---|---|---|---|
| server | 201 | 12 | 5 | 3 |
| db | 202 | 6 | - | - |
| cache | 203 | 7 | 3 | 2 |

`kill 201 4`

At start of tick 4

### Expected Output

| PID | Name | CPU | IO | Status | Turnaround | Waiting |
|---|---|---|---|---|---|---|
| 201 | server | 12 | 3 | KILLED at 4 | - | - |
| 202 | db | 6 | 0 | OK | 10 | 4 |
| 203 | cache | 7 | 2 | OK | 19 | 12 |

## Test Case 3

### Input

| Name | PID | CPU Burst | I/O Start | I/O Duration |
|---|---|---|---|---|
| firefox | 301 | 8 | 3 | 2 |
| editor | 302 | 5 | - | - |
| music | 303 | 10 | 4 | 4 |

### Expected Output

| PID | Name | CPU | IO | Turnaround | Waiting |
|---|---|---|---|---|---|
| 301 | firefox | 8 | 2 | 17 | 9 |
| 302 | editor | 5 | 0 | 8 | 3 |
| 303 | music | 10 | 4 | 23 | 13 |

## Assignment Submission Guidelines

### GitHub Repository Setup

- Create a public GitHub repository (accessible by mentors) for submitting Kalpavriksha assignments throughout the program.
- Create a separate branch for assignment submission and raise a Pull Request PR for this branch.

### Submission Deadline

- The assignments should be done in C language.
- The final submission deadline is 11th December, 0500 PM.
- Late submissions will not be accepted under any circumstances.
- Any commits made to the repository after 11th December, 0500 PM will be disregarded.

### Prohibited AI Usage

- The use of AI or automated tools to complete the assignment is strictly prohibited.
- Assignments should be completed independently.

### Assignment Review and Compliance

- Mentors will thoroughly review each assignment submission.