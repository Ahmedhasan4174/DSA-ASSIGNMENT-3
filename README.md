# DSA Assignment 3: Hospital OPD Token System

- **Name:** AHMED HASSAN
- **Roll Number:** F24-0670
- **Assignment:** 3

## Description
A menu-driven C++ program that manages hospital OPD patients using data structures implemented from scratch (no STL containers).

## Personalized Parameters
| Parameter | Calculation | Value |
|---|---|---|
| RR, T, U | last two digits of roll number | 70, 7, 0 |
| Records (N) | 8 + (70 mod 5) | 8 |
| Record IDs | RR + sequence number | 7001 to 7008 |
| Priority(k) | ((k × (0 + 2) + 7) mod 3) + 1 | 1 to 3 |
| VIP ID | RR + 99 | 7099 |
| Existing SearchID | RR + ((70 mod 8) + 1) | 7007 |
| Missing ID | RR + 00 | 7000 |

## Compile and Run
    g++ Source_Code/Assignment3.cpp -o Assignment3
    ./Assignment3          (Windows: Assignment3.exe)

In Dev-C++ or Code::Blocks, open `Assignment3.cpp` and press Build and Run.

## Data Structures and Operations
- **Queue (singly linked list):** enqueue, dequeue, front, isEmpty, display
- **Priority queue (sorted singly linked list):** insert, serve, display; equal priorities stay in arrival order
- **Deque (doubly linked list):** insertFront, insertRear, deleteFront, deleteRear, display
- **Arrays:** linear search, bubble sort by ID, binary search with comparison counts
