# Last Stone Weight

## Problem Statement & Core Challenges
Given an array `stones` where `stones[i]` is the weight of the *i*‑th stone, we repeatedly smash the two heaviest stones together.  If the stones have equal weight, both are destroyed.  Otherwise, the stone with weight `x` and the stone with weight `y` (`x > y`) become a single stone with weight `x‑y`.  The process ends when there is at most one stone left.  Return the weight of the remaining stone (or `0` if none).

The core challenges are:
1. Efficiently retrieving the two largest stones at each step.
2. Updating the collection after each smash.
3. Handling edge cases such as an empty array or a single stone.

---

## Approaches
### 1️⃣ Brute‑Force (Sort each iteration) – O(n² log n) time, O(1) extra space
1. While `stones.size() > 1`:
   * Sort `stones` in descending order.
   * Pop the first two elements `a` and `b`.
   * If `a != b`, push `a‑b` back into the vector.
2. Return the remaining element or `0`.

**Why it works:** Sorting guarantees the two largest stones are at the front.

**Drawbacks:** Sorting every round is costly – the list shrinks slowly, leading to quadratic behaviour.

---

### 2️⃣ Better (Multiset) – O(n log n) time, O(n) space
* Use a `multiset<int>` (or `TreeSet` in Java) which keeps elements ordered.
* Repeatedly extract the two largest elements via `rbegin()`/`--end()`.
* Insert the difference back if non‑zero.

**Why it improves:** Insertion and deletion are logarithmic, and we avoid full re‑sorting each iteration.

---

### 3️⃣ Optimal (Max‑Heap / Priority Queue) – O(n log n) time, O(n) space
* Push all stones into a `priority_queue<int>` (max‑heap).
* While the heap size > 1:
   * Pop the two largest (`a`, `b`).
   * If `a != b`, push `a‑b`.
* Return the top element or `0`.

**Why it’s optimal:** A heap gives O(log n) push/pop, and the constant factor is lower than a balanced tree.

---

## Transition Narrative (Interview)
1. **Start with the obvious:** “We could sort each time.” Show the brute‑force code and discuss its `O(n² log n)` cost.
2. **Identify the bottleneck:** Re‑sorting is expensive; we only need the *largest* elements.
3. **Introduce a data structure that maintains order:** A `multiset`/`TreeSet` gives ordered access with `log n` updates.
4. **Refine further:** A max‑heap is purpose‑built for “extract‑max” operations, yielding the same asymptotic complexity with a smaller constant.
5. **Conclude:** The heap is the idiomatic solution for this problem.

---

## Edge Cases Interviewers Love
| Input | Reason it’s tricky |
|-------|--------------------|
| `[]` | Empty array – should return `0`.
| `[5]` | Single stone – answer is the stone itself.
| `[2,2,2,2]` | All equal – they annihilate pairwise, result `0`.
| Large numbers (e.g., `10⁹`) | Verify no overflow when computing differences.
| Many stones (e.g., `10⁵` elements) | Confirms algorithmic efficiency.

---

## Mock Interview Follow‑up Q&As
**Q1:** *Can we solve this without extra space?*  
**A:** In‑place sorting each iteration uses only `O(1)` extra space, but time blows up to `O(n² log n)`.  The optimal solution needs `O(n)` auxiliary space for the heap.

**Q2:** *What if we needed the *k*‑th remaining stone instead of the last one?*  
**A:** The heap still works; after the process stops we could continue popping until we reach the *k*‑th element, or adapt the algorithm to stop early.

**Q3:** *How would you handle negative weights?*  
**A:** The problem guarantees positive weights.  If negatives were allowed, the “largest” concept changes; we’d need to define a new rule or normalize values.

**Q4:** *Is there a linear‑time solution?*  
**A:** No, because we must repeatedly identify the two maximum elements, which inherently requires at least `Ω(n log n)` comparisons in the worst case.

---

## Summary
* **Brute‑Force:** Sort each round – simple but slow.
* **Better:** Use a balanced BST (`multiset`) – `O(n log n)`.
* **Optimal:** Use a max‑heap (`priority_queue`) – `O(n log n)` with lower constant factors.

Pick the heap in production; discuss the other approaches to demonstrate depth of understanding.
