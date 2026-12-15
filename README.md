# Airport Runway Scheduling System

A C++ project that manages airport runway scheduling by assigning takeoff and landing slots to flights using data structures and algorithms.

## Features
- Binary heap-based priority queue for flight scheduling.
- Queue to manage waiting flights.
- Hash table for flight lookup using flight numbers.
- Priority aging to prevent long-waiting flights from starvation.
- Stack-based undo functionality.
- Merge sort for generating sorted reports.
- Timing analysis and edge-case handling.
- Documented test cases.

## Technologies Used
- C++
- Data Structures: Binary Heap, Queue, Stack, Hash Table.
- Algorithms: Merge Sort.

## How to Compile and Run

```bash
g++ *.cpp -o runway
./runway
```

## Author
Navya Jasuja