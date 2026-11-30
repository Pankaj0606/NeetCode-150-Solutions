# Kth Largest Element in an Array

## Problem Statement
Given an integer array `nums` and an integer `k`, return the **kth largest** element in the array.  The kth largest element is the element that would be at index `len(nums) - k` if the array were sorted in non‑decreasing order.  You may assume `k` is valid, i.e., `1 ≤ k ≤ nums.length`.

## Core Challenges
* Finding the element without fully sorting the whole array.
* Handling large input sizes within time‑ and space‑constraints.
* Explaining trade‑offs between simplicity (brute force) and optimality (quick‑select / heap).

## Approaches

### 1. Brute Force – Full Sort
```text
Sort the array in descending order (or ascending and pick from the end) and return the element at index k‑1.
```
* **Time Complexity:** `O(n log n)` – sorting dominates.
* **Space Complexity:** `O(1)` (or `O(n)` if the language’s sort creates a copy).

### 2. Better – Min‑Heap of Size k
```text
Maintain a min‑heap that stores the k largest elements seen so far.
* Push each number into the heap.
* If heap size exceeds k, pop the smallest element.
* After processing all numbers, the heap root is the kth largest.
```
* **Time Complexity:** `O(n log k)` – each insertion/deletion costs `log k`.
* **Space Complexity:** `O(k)` – the heap holds at most k elements.

### 3. Optimal – Quick‑Select (Hoare’s Selection)
```text
Use the partition step of QuickSort to place a pivot in its final sorted position.
* If the pivot index equals the target index (n‑k), we have the answer.
* Recur only on the side that contains the target.
```
* **Average Time Complexity:** `O(n)` – each partition reduces the problem size.
* **Worst‑Case Time Complexity:** `O(n²)` – rare, can be mitigated with randomised pivot.
* **Space Complexity:** `O(1)` extra (in‑place partition).

## Interview Narrative – From Brute Force to Optimal
1. **Start with the obvious:** “I would sort the array and pick the element.” This shows you understand the problem.
2. **Ask about constraints:** If `n` can be up to 10⁵ or 10⁶, sorting may be acceptable but we can do better.
3. **Introduce a heap:** “A min‑heap of size k gives us `O(n log k)` which is much faster when k ≪ n.”
4. **Push further:** “We can achieve average linear time with Quick‑Select, which is the classic solution for the kth order statistic.”
5. **Discuss robustness:** Mention randomising the pivot or using the “median‑of‑medians” algorithm to guarantee linear time.

## Edge Cases Interviewers Love
| Edge case | Why it matters |
|-----------|----------------|
| `k = 1` (largest element) | Checks if you handle the extreme of the heap size or quick‑select correctly. |
| `k = nums.length` (smallest element) | Guarantees you don’t off‑by‑one the target index. |
| All elements equal | Verifies that your algorithm doesn’t rely on distinct values. |
| Very large `n` with small `k` | Highlights the benefit of the heap approach. |
| Negative numbers & mixed signs | Ensures you treat values as generic integers. |

## Mock Interview Follow‑up Q&A

**Q1.** *Can we solve this without extra space?*  
**A:** Yes. Quick‑Select works in‑place, using only a constant amount of extra memory.

**Q2.** *What if the array is streamed and we cannot store it all?*  
**A:** Keep a min‑heap of size k while reading the stream; memory stays `O(k)`.

**Q3.** *How would you modify the solution to find the kth smallest element?*  
**A:** For the heap approach, use a max‑heap of size k. For Quick‑Select, target index `k‑1` instead of `n‑k`.

**Q4.** *Why might the worst‑case of Quick‑Select be unacceptable in production?*  
**A:** Because an adversarial input could trigger `O(n²)` time. Using a random pivot or the median‑of‑medians algorithm mitigates this risk.

---

Feel free to pick the implementation that best matches the constraints you’re given.
