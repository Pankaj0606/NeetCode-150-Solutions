# Non‑overlapping Intervals
## Problem Statement
Given an array of intervals `intervals` where `intervals[i] = [start_i, end_i]`, remove the minimum number of intervals so that the remaining intervals are **non‑overlapping**. Two intervals `[a, b]` and `[c, d]` are non‑overlapping if `b <= c` or `d <= a`.

**Return** the minimum number of intervals you need to remove.

### Core Challenges
1. **Choosing which intervals to keep** – the goal is to keep the *maximum* number of non‑overlapping intervals; the answer is `n - maxKept`.
2. **Global optimality** – a greedy choice (e.g., always keep the interval that ends earliest) works, but you must justify why local decisions lead to a global optimum.
3. **Handling edge cases** – single‑element intervals, fully nested intervals, and intervals that share endpoints.

---
## Approaches
### 1️⃣ Brute‑Force (Exponential)
*Generate every subset, check if it is non‑overlapping, and keep the largest valid subset.*
- **Time:** `O(2^n * n)` – `2^n` subsets, each validated in `O(n)`.
- **Space:** `O(n)` – recursion/iteration stack and temporary subset storage.
- **When to discuss:** Good for demonstrating the problem’s combinatorial nature and setting up DP/greedy.

### 2️⃣ DP after Sorting (Quadratic)
1. Sort intervals by **start** time.
2. `dp[i]` = length of the longest non‑overlapping chain that **ends** with interval `i`.
3. Transition: `dp[i] = 1 + max{ dp[j] | intervals[j].end <= intervals[i].start }`.
4. Answer = `n - max(dp)`.
- **Time:** `O(n^2)` (nested loops after sorting).
- **Space:** `O(n)` for the `dp` array.
- **Why it’s better:** Still exact, but replaces the exponential search with systematic sub‑problem reuse.

### 3️⃣ Greedy (Optimal – `O(n log n)`) 
1. Sort intervals by **end** time (earliest finishing first).
2. Iterate, keep a `prevEnd` pointer.
3. If the current interval starts `>= prevEnd`, keep it and update `prevEnd`.
4. Otherwise, discard it (increment removal count).
- **Time:** `O(n log n)` for sorting, `O(n)` scan.
- **Space:** `O(1)` extra.
- **Proof sketch:** By always picking the interval that finishes earliest, we leave the maximum possible room for the remaining intervals – a classic activity‑selection proof.

---
## Interview Narrative: From Brute‑Force to Optimal
1. **Start with brute‑force** to show you understand the exhaustive search space.
2. **Identify overlapping sub‑problems** – the decision “keep interval *i* or not” depends only on the last kept interval’s end.
3. **Introduce DP** to memoize the best chain length ending at each interval.
4. **Observe the DP transition is monotonic** – we only need the *earliest* finishing interval that is compatible, leading to the greedy insight.
5. **Present the greedy algorithm** as the final, optimal solution, backing it with the activity‑selection proof.

---
## Edge Cases Interviewers Love
| Edge case | Why it matters | Expected handling |
|-----------|----------------|-------------------|
| `[]` (empty input) | Base case | Return `0` |
| Single interval | No removal needed | Return `0` |
| All intervals identical | Max overlap | Remove `n‑1` |
| Intervals that only touch at endpoints (`[1,2]`, `[2,3]`) | Should be considered non‑overlapping | Keep both |
| Large `n` (up to 10⁵) with random values | Tests algorithmic complexity | Greedy `O(n log n)` passes |

---
## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve it without sorting?*  
**A:** Yes, using a priority queue to always discard the interval with the larger end when an overlap is detected. Complexity remains `O(n log n)`.

**Q2:** *What if intervals are given as a stream?*  
**A:** Maintain the current `prevEnd`. For each incoming interval, if it overlaps, drop the one with the larger end. This yields an online `O(1)` per interval after the first sort‑like decision.

**Q3:** *How would you modify the solution to return the actual set of intervals to remove?*  
**A:** In the greedy pass, store indices of discarded intervals in a list and return it (or its size).

**Q4:** *Is there a DP that runs in `O(n log n)`?*  
**A:** Yes – after sorting by start, use binary search to find the last non‑overlapping interval for each `i` (similar to weighted‑interval‑scheduling). This yields `O(n log n)` DP, but the greedy is simpler and equally optimal.

---
## Summary
- Brute‑force establishes the problem space.
- DP shows systematic sub‑problem reuse (`O(n^2)`).
- Greedy leverages the activity‑selection insight for the optimal `O(n log n)` solution.
- Knowing how to transition between these approaches demonstrates depth and clarity in an interview.
