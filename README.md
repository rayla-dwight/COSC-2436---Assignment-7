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
Using exists() inside the LinkedList was inefficient in the previous assignment because it required a full traversal before performing the actual operation, effectively doubling the work on a single large structure. In this hash table, separate chaining limits operations to a single bucket, so exists() only traverses a small subset of the data rather than the entire dataset. While this still introduces an extra pass within that bucket, the reduced scope makes the overhead acceptable in practice. Thus, it is not inherently efficient, but it is reasonable due to the hash table’s partitioned design.

### b. Tail Pointer Efficiency
The tail pointer enables constant-time insertion at the end of the linked list, which is critical for efficient hash table inserts. Without it, each insertion would require traversal to the end of the list, increasing insertion time from O(1) to O(n) per bucket. Since insert operations are frequent in hash tables, this optimization significantly improves overall performance. It ensures that even in collision-heavy scenarios, insertion remains efficient.

### c. No Previous Pointer Tradeoff
The absence of a previous pointer simplifies the node structure and reduces memory overhead, making most operations straightforward. However, deletion becomes more complex because the list must track the previous node during traversal to correctly relink nodes. This added complexity is isolated to the delete operation, where both the target and its predecessor must be identified. As a result, most operations remain simple, but deletion requires additional handling.

### d. AI Usage
AI was helpful in accelerating development, particularly for structuring comprehensive test cases, but it was not fully reliable. It initially produced implementations that did not adhere to the assignment’s strict interface and simplicity requirements, requiring corrections to align with the provided LinkedList and expected design. Additionally, some generated approaches introduced unnecessary complexity that conflicted with the intended lightweight, pass-through design. These issues required manual refinement to ensure correctness and adherence to specifications.