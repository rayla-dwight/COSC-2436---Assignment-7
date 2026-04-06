# COSC-2436 Assignment 7: Hash Tables

## Overview
This project implements a hash table using separate chaining with a fixed size of 9 buckets. Each bucket is a LinkedList provided by the instructor, and all operations are implemented as lightweight pass-through methods to maintain simplicity and efficiency.

## Design
The HashTable class follows a “has-a” relationship, containing an array of LinkedList objects. The hash function uses modulo arithmetic (`id % SIZE`) to map integer keys to bucket indices. All public methods delegate work to the appropriate LinkedList, minimizing complexity and maximizing clarity.

## Implementation Details
- Table size is fixed at 9 (`#define SIZE 9`).
- Each bucket is a LinkedList storing `Data` structs.
- Insert, remove, and get operations are routed through the correct bucket using the hash function.
- Duplicate IDs are rejected by the underlying LinkedList.
- The analyze() method reports distribution statistics across buckets.

## Testing Strategy
Testing is fully modularized in the functions module and follows a two-layer approach:
1. **Deterministic Tests**: Explicit edge cases such as empty structures, single/multiple inserts, collisions, removals, duplicates, and count accuracy.
2. **Randomized Stress Tests**: Large sequences of random operations validated against a vector-based oracle to ensure correctness under dynamic conditions.

This approach ensures both correctness and robustness.

## How to Run
Compile and run the program. The `main()` function simply calls `runAllTests()`, which executes all deterministic and randomized tests for both the LinkedList and HashTable.

---

## Report Answers

### a. Exists Usage
Using `exists` inside the LinkedList is acceptable here because the hash table dramatically reduces the number of elements per list, keeping operations efficient. In the previous assignment, using `exists` doubled traversal time on a single large structure, but here each list is small, so the overhead is negligible.

### b. Tail Pointer Efficiency
The tail pointer allows constant-time insertion at the end of the linked list, which is critical for maintaining efficient insert operations in the hash table. Without it, each insert would require traversal, increasing time complexity unnecessarily.

### c. No Previous Pointer Tradeoff
The lack of a previous pointer simplifies node structure and reduces memory overhead, but it makes deletion more complex. Specifically, removing a node requires tracking the previous node during traversal, which adds slight complexity to the delete operation.

### d. AI Usage
Using AI for this assignment proved helpful in reducing implementation time for the very robust test cases, however it required significant oversight. In particular, function signatures and pointer-based interfaces had to be corrected to match the provided LinkedList and HashTable implementations. It also produced heavy hash table methods that would have resulted in performance nearing O=n which required reworking numerous times.
