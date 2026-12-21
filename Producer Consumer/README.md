# Producer–Consumer Problem
## Using Multithreading in C

### 1. Problem Statement

Multithreading is widely used in modern applications to perform multiple tasks concurrently and improve system performance.

One common application of multithreading is the Producer–Consumer Problem, where producer threads generate data and consumer threads process that data using a shared buffer.

Your task is to design and implement a Producer–Consumer system in C using POSIX threads (pthreads). The system must support multiple producer and consumer threads working concurrently while ensuring thread-safe access to shared resources.

### 2. Objective

Implement a bounded buffer that supports the following operations:

1. Producer: Generates data and inserts it into the shared buffer.
2. Consumer: Retrieves elements from the shared buffer and processes them.
3. Synchronization: Ensures that multiple threads can access the shared buffer safely.

The implementation must prevent race conditions and ensure proper synchronization between threads.

### 3. Requirements

#### A. Data Structures

Implement a bounded circular buffer with the following properties:

- Fixed capacity defined at runtime.
- Integer array to store elements.
- Maintain `front`, `rear`, and `count` to track buffer state.

#### B. Thread Synchronization

Use the following synchronization mechanisms:

**1. Mutex (`pthread_mutex_t`)**

- Protect shared buffer operations.
- Prevent multiple threads from modifying the buffer simultaneously.

**2. Condition Variables (`pthread_cond_t`)**

- `not_full`: Producer threads must wait when the buffer is full.
- `not_empty`: Consumer threads must wait when the buffer is empty.

#### C. Thread Management

- Create multiple producer threads.
- Create multiple consumer threads.
- Use `pthread_join()` to wait for all threads to complete.
- Ensure all threads terminate gracefully.

### 4. Tasks

**initializeBuffer(int capacity)**

- Initialize the circular buffer, mutex, and condition variables.

**produce(void *arg)**

- Each producer thread generates its assigned input values.
- Insert each value into the shared buffer.
- If the buffer is full, wait until a consumer removes an element.

**consume(void *arg)**

- Retrieve elements from the buffer.
- If the buffer is empty, wait until a producer inserts an element.
- Maintain the total number of consumed elements and their sum.

**insert(int value)**

- Insert an element into the buffer in a thread-safe manner.

**remove()**

- Remove and return an element from the buffer in a thread-safe manner.

**destroyBuffer()**

- Destroy the mutex and condition variables and release allocated memory.

### 5. Constraints

- 1 ≤ Number of elements ≤ 100000
- 1 ≤ Number of producer threads ≤ 10
- 1 ≤ Number of consumer threads ≤ 10
- 1 ≤ Buffer capacity ≤ 1000
- All input values must be positive integers.
- All shared resources must be accessed in a thread-safe manner.
- No busy waiting or continuous polling is allowed.

### 6. Input Format

The first line contains four integers:

`N P C S`

Where:

- N = Total number of elements to process.
- P = Number of producer threads.
- C = Number of consumer threads.
- S = Shared buffer capacity.

The second line contains N positive integers representing the input elements.

Each producer thread must be assigned a portion of the input elements. The elements must be produced exactly once.

### 7. Output Format

Print the following information after all threads have completed:

- Total number of elements consumed.
- Sum of all consumed elements.

The output must be deterministic regardless of the order in which threads execute.

### 8. Example Test Case

**Input:**

```text
8 3 2 3
10 20 30 40 50 60 70 80
```

**Output:**

```text
Total elements consumed: 8
Sum of elements: 360
```

**Explanation:**

- Three producer threads generate the eight input elements.
- Two consumer threads retrieve elements from the shared buffer.
- The buffer has a maximum capacity of three elements.
- Producers wait when the buffer is full.
- Consumers wait when the buffer is empty.
- After all elements are consumed, the program prints the total count and sum.

### 9. Additional Requirements

1. Use the POSIX Threads (pthread) library.
2. Use mutexes and condition variables for synchronization.
3. Ensure that no elements are lost or processed more than once.
4. Handle thread termination without deadlocks.
5. Ensure that all allocated resources are properly released.
6. The program must work correctly with different numbers of producers, consumers, and buffer capacities.

### 10. Assignment Submission Guidelines

#### 1. GitHub Repository Setup

- Use your existing public GitHub repository for submitting assignments.
- Create a separate branch for this assignment.
- Raise a Pull Request (PR) for review.

#### 2. Implementation Requirements

- The assignment must be implemented in C.
- Use standard POSIX threading APIs.
- The implementation should be modular and follow good coding practices.

#### 3. Assignment Review

The implementation will be reviewed for correctness, synchronization, resource management, and code quality.