# Find Median from Data Stream

## Problem Statement
Design a data structure that supports the following two operations:
1. `addNum(int num)`: Add a integer number from the data stream to the data structure.
2. `findMedian()`: Return the median of all elements so far.

The median is the middle value in an ordered integer list. If the size of the list is even, the median is the average of the two middle values.

### Core Challenges
* Maintaining a dynamic collection of numbers while being able to query the median efficiently.
* Balancing time‑complexity of insertion vs. query.
* Handling edge cases such as duplicate numbers, negative values, and large streams (potentially up to 10⁵‑10⁶ elements).

---

## Approaches
### 1️⃣ Brute‑Force (Sort on Query) – O(N log N) per `findMedian`
* **Data structure:** `vector<int>` (or `ArrayList<Integer>` in Java) storing all numbers.
* **addNum:** `O(1)` – just push back.
* **findMedian:** Sort a copy of the container each time → `O(N log N)`. Then pick the middle element(s).

### 2️⃣ Intermediate – Keep a Sorted Container (Binary Insertion) – O(log N) per `addNum`, O(1) per `findMedian`
* **Data structure:** Sorted `vector`/`ArrayList` where we insert each new number at the correct position using binary search.
* **addNum:** Locate insertion index with `lower_bound` → `O(log N)`, then `vector::insert` which may shift elements → `O(N)` in worst case, but on average it's acceptable for moderate N.
* **findMedian:** Direct index access → `O(1)`.
* This approach is a step up because the expensive sorting work is done incrementally.

### 3️⃣ Optimal – Two Heaps (Max‑Heap & Min‑Heap) – O(log N) per operation
* **Idea:** Split the numbers into two halves.
  * **Max‑heap** (`lower`) stores the smaller half (largest element on top).
  * **Min‑heap** (`higher`) stores the larger half (smallest element on top).
* **Invariant:** Sizes differ by at most one and every element in `lower` ≤ every element in `higher`.
* **addNum:** Push into appropriate heap, then rebalance → `O(log N)`.
* **findMedian:** If sizes equal → average of two tops, else top of the larger heap → `O(1)`.
* This is the classic solution interviewers expect.

---

## Transition Narrative (Interview Tips)
1. **Start with the obvious:** Mention storing everything and sorting on query – simple but too slow.
2. **Identify the bottleneck:** Sorting each time is expensive; we need a structure that keeps the data ordered *as we insert*.
3. **Propose a sorted list:** Explain binary search insertion, discuss the `O(N)` shift cost, and why it still may not satisfy strict `O(log N)` requirements for large streams.
4. **Introduce the two‑heap insight:** Realize we only need the middle elements, not the whole ordering. Two heaps give us constant‑time median access while keeping insertion logarithmic.
5. **Show the rebalancing logic** and prove the invariant – this demonstrates deep understanding.

---

## Edge Cases Interviewers Love
| Edge case | Why it matters | How we handle |
|-----------|----------------|--------------|
| No elements added before `findMedian` | Should not crash; define behavior (return 0 or throw). | In code we assume at least one element (LeetCode guarantees) or guard with an assert.
| All numbers are the same | Median should be that number; tests heap invariants.
| Very large positive/negative ints | Use `long long` for sum when averaging two ints to avoid overflow (C++) or cast to `double` after converting to `long` (Java).
| Alternating insertions causing size imbalance | Rebalancing step ensures size difference ≤ 1.
| Even vs. odd count | Different median formula – covered in `findMedian`.

---

## Mock Interview Follow‑up Q&As
**Q1:** *Can we achieve O(1) for both `addNum` and `findMedian`?*
**A:** No, because inserting a new element can change the ordering of the entire stream. At least `O(log N)` is required to maintain the ordering property needed for median retrieval.

**Q2:** *What if the stream is extremely large and we cannot store all numbers?*
**A:** We could use a **quantile sketch** (e.g., t‑digest) that approximates the median with bounded error using sub‑linear space. This is beyond the classic exact‑median requirement.

**Q3:** *How would you modify the two‑heap solution to support removal of arbitrary numbers?*
**A:** Use a **hash‑map delayed deletion** technique (lazy removal) or a balanced BST (e.g., `TreeMap` in Java) that supports O(log N) delete while still allowing median access.

**Q4:** *Why do we need two heaps instead of a single balanced BST?*
**A:** A BST also gives `O(log N)` insertion/deletion and can retrieve the k‑th element in `O(log N)` with order‑statistics augmentation, but it’s more complex to implement. Two heaps are simpler and provide the same asymptotic bounds for this specific problem.

---

## Complexity Summary
| Approach | addNum | findMedian | Space |
|----------|--------|------------|-------|
| Brute‑Force | O(1) | O(N log N) | O(N) |
| Sorted Insertion | O(log N) *plus* O(N) shift (worst) | O(1) | O(N) |
| Two Heaps (Optimal) | O(log N) | O(1) | O(N) |

---

*Ready to copy‑paste into your IDE!*
