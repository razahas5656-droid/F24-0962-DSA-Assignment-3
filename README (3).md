# University Laboratory Printer Queue System

## DSA Assignment 3 --- University of Haripur

**Student:** Muhammad Hasnain Raza\
**Roll Number:** F24-0962\
**Department:** Information Technology\
**Language:** C++\
**Course:** Data Structures and Algorithms

------------------------------------------------------------------------

## 1. Project Overview

The University Laboratory Printer Queue System demonstrates common data
structures and algorithms through a simple printer-job management
scenario. Each student record represents a print job. The project
implements:

1.  Record generation using personalized assignment parameters.
2.  A FIFO queue using a singly linked list.
3.  A priority queue using a sorted singly linked list.
4.  A deque using a doubly linked list.
5.  Linear search, insertion sort, and binary search.

The program is intended for learning and demonstration. It uses console
input/output and standard C++ libraries.

## 2. Personalized Assignment Parameters

The program uses these assignment values:

  Parameter                     Value
  ---------------------- ------------
  RR                               62
  T                                 6
  U                                 2
  Number of records, N             10
  Record IDs               6201--6210
  VIP record ID                  6299
  Existing search ID             6203
  Missing search ID              6200

The number of records is calculated as:

``` text
N = 8 + (RR mod 5)
  = 8 + (62 mod 5)
  = 8 + 2
  = 10
```

The priority formula is:

``` text
P(k) = ((k * (U + 2) + T) mod 3) + 1
     = ((4k + 6) mod 3) + 1
```

The generated priorities for records 6201--6210 are:

``` text
6201: 2    6202: 3    6203: 1    6204: 2    6205: 3
6206: 1    6207: 2    6208: 3    6209: 1    6210: 2
```

Priority **1** is the highest priority and is served before priority 2
and priority 3.

## 3. Features and Data Structures

### Practical 1 --- Record Generation

-   Generates 10 student/print-job records.
-   Assigns IDs 6201 through 6210.
-   Displays student name, document, page count, and calculated
    priority.
-   Prints the personalized assignment parameters.

### Practical 2 --- FIFO Queue (Singly Linked List)

Implemented operations: - `enqueue()` --- inserts a new record at the
rear. - `dequeue()` --- removes a record from the front. - `front()` ---
returns the front record. - `rear()` --- returns the rear record. -
`isEmpty()` --- checks whether the queue is empty. - `display()` ---
displays all records. - `size()` --- reports the current number of
records.

A normal queue follows **First In, First Out (FIFO)**. After three
dequeue operations, records 6201, 6202, and 6203 are removed, leaving
seven records.

### Practical 3 --- Priority Queue (Sorted Singly Linked List)

-   Inserts records according to priority.
-   Priority 1 is served first, followed by priority 2 and priority 3.
-   Records with the same priority retain their arrival order (FIFO
    stability).
-   Displays the queue after insertions and shows the complete serving
    order.

Expected serving order:

``` text
6203 (P1), 6206 (P1), 6209 (P1),
6201 (P2), 6204 (P2), 6207 (P2), 6210 (P2),
6202 (P3), 6205 (P3), 6208 (P3)
```

### Deque (Doubly Linked List)

A double-ended queue supports insertion and deletion at both ends: -
Insert at front. - Insert at rear. - Delete from front. - Delete from
rear. - Display deque contents.

### Practical 4 --- Searching and Sorting

-   **Linear search:** searches the original, unsorted records for IDs
    6203 and 6200.
-   **Insertion sort:** manually sorts records by ID in ascending order.
-   **Binary search:** searches the sorted records for IDs 6203 and
    6200.
-   Displays comparison counts.
-   Displays `low`, `mid`, and `high` values during each binary-search
    iteration.

Expected search results: - Linear search for 6203: found at index 2
(zero-based), 3 comparisons. - Linear search for 6200: not found, 10
comparisons. - Binary search for 6203: found at index 2 (zero-based), 3
comparisons. - Binary search for 6200: not found, 3 comparisons.

## 4. Requirements

-   C++ compiler supporting C++17 or later.
-   Windows, Linux, or macOS.
-   A terminal or IDE such as Visual Studio Code, Code::Blocks, or
    Dev-C++.
-   GCC/MinGW (`g++`) or another C++17-compatible compiler.

## 5. How to Compile and Run

### Windows (MinGW / GCC)

Open a terminal in the project folder and run:

``` bash
g++ -std=c++17 Source_Code/Assignment3.cpp -o Assignment3.exe
.\Assignment3.exe
```

### Linux / macOS

``` bash
g++ -std=c++17 Source_Code/Assignment3.cpp -o Assignment3
./Assignment3
```

If the source file is in the current directory rather than
`Source_Code`, adjust the path accordingly.

## 6. Project Structure

``` text
DSA-Assignment-3-F24-0962/
│
├── Source_Code/
│   └── Assignment3.cpp
│
├── README.md
│
└── (Optional) Screenshots/
    └── Add your original execution screenshots here
```

## 7. Complexity Summary

Let `n` be the number of records.

  Operation / Algorithm                                        Time Complexity
  ------------------------------------------------------------ ------------------
  Queue enqueue (with rear pointer)                            O(1)
  Queue dequeue                                                O(1)
  Queue front / rear                                           O(1)
  Queue display                                                O(n)
  Priority queue insertion (sorted linked list)                O(n)
  Priority queue dequeue from head                             O(1)
  Deque insertion/deletion at either end (with end pointers)   O(1)
  Deque display                                                O(n)
  Linear search                                                O(n)
  Insertion sort                                               O(n²) worst case
  Binary search (sorted array)                                 O(log n)

## 8. Testing Checklist

-   [ ] Program compiles successfully using C++17.
-   [ ] Practical 1 displays all 10 records and personalized parameters.
-   [ ] Queue initially contains all 10 records in original order.
-   [ ] First three dequeues remove 6201, 6202, and 6203.
-   [ ] Queue size after three dequeues is 7.
-   [ ] Empty queue condition and attempted empty dequeue are
    demonstrated.
-   [ ] Priority queue is displayed after each insertion.
-   [ ] Priority queue serves all records in the expected order.
-   [ ] Equal-priority records retain FIFO order.
-   [ ] Deque operations at both ends are demonstrated.
-   [ ] Linear and binary search results and comparison counts are
    displayed.
-   [ ] Binary search trace includes low, mid, and high.
-   [ ] Original screenshots and the hand-drawn diagram are added to the
    report.

## 9. Important Notes

-   Do not use built-in sorting or searching functions for the required
    insertion sort and search demonstrations.
-   Binary search must only be performed after sorting the records by
    ID.
-   Keep original execution screenshots for submission. Do not present
    expected results as actual execution evidence.
-   Draw the required priority-queue diagram by hand if the assignment
    instructions require a hand-drawn diagram.
-   Add the final GitHub repository URL to the report after publishing
    the project.

## 10. Author

**Muhammad Hasnain Raza**\
**Roll Number:** F24-0962\
\*\*University of Haripur --- Department of Information Technology

------------------------------------------------------------------------

*Data Structures and Algorithms --- Assignment 3*
