## Problem Statement & Core Challenges
You are given an array of intervals where `intervals[i] = [start_i, end_i]`. Your task is to merge all overlapping intervals and return an array of the **non‑overlapping** intervals that cover all the intervals in the input.

**Core challenges**:
- Detecting overlap between two intervals.
- Deciding on an order to process intervals so that merging can be done in a single pass.
- Handling edge cases such as empty input, single‑element input, fully nested intervals, and intervals that touch at the endpoints.

---
## Approach 1 – Brute Force (O(n²) Time, O(1) Extra Space)
**Idea**: Repeatedly scan the list and merge any two overlapping intervals until no more merges are possible. No sorting is performed.

**Steps**
1. While a merge happened in the previous pass, iterate over every pair `(i, j)` with `i < j`.
2. If `max(start_i, start_j) <= min(end_i, end_j)`, the intervals overlap – merge them into a new interval `[min(start_i,start_j), max(end_i,end_j)]`.
3. Replace interval `i` with the merged interval and remove interval `j`.
4. Restart the scan because the list changed.

**Complexities**
- *Time*: In the worst case each pass removes only one interval → O(n²).
- *Space*: Only a few auxiliary variables → O(1).

---
## Approach 2 – Better / Intermediate Optimization (O(n log n) Time, O(n) Space)
**Idea**: Sort intervals by their start time. After sorting, any overlapping intervals will be contiguous, allowing a linear‑time merge.

**Steps**
1. Sort `intervals` by `start`.
2. Initialise a `merged` list with the first interval.
3. For each subsequent interval:
   - If it overlaps with the last interval in `merged` (`curr.start <= last.end`), extend `last.end`.
   - Otherwise, append the current interval to `merged`.

**Complexities**
- *Time*: Sorting dominates → O(n log n).
- *Space*: The `merged` list stores at most `n` intervals → O(n).

---
## Approach 3 – Optimal (O(n log n) Time, O(1) Extra Space)
**Idea**: The same sorting step is required (the lower bound for comparison‑based sorting). After sorting we merge **in‑place** using two pointers, eliminating the auxiliary list.

**Steps**
1. Sort `intervals` by `start`.
2. Use an index `idx` that points to the last merged interval (initially `0`).
3. Iterate `i` from `1` to `n‑1`:
   - If `intervals[i]` overlaps `intervals[idx]`, update `intervals[idx].end`.
   - Else, increment `idx` and copy `intervals[i]` to `intervals[idx]`.
4. Resize the array/vector to `idx+1` and return it.

**Complexities**
- *Time*: O(n log n) for sorting + O(n) for the linear pass.
- *Space*: Only a few indices → O(1) extra space.

---
## Transitioning from Brute Force to Optimal in an Interview
1. **Start with the obvious** – explain the brute‑force pairwise‑merge idea and its O(n²) cost.
2. **Identify the bottleneck** – the repeated scanning is expensive because we keep re‑checking the same intervals.
3. **Leverage ordering** – if intervals are sorted by start, any overlap can only happen with the *previous* interval in the sorted order.
4. **Show the linear pass** – after sorting, a single sweep merges everything.
5. **Discuss space** – the first linear solution uses an extra list; we can improve it by merging in‑place, achieving O(1) extra space.
6. **Conclude with optimal** – present the in‑place version and argue it meets the lower bound of O(n log n).

---
## Edge Cases Interviewers Love to Test
| Edge case | Why it matters |
|-----------|----------------|
| `[]` (empty input) | Should return an empty list without errors. |
| Single interval | No merging needed; output must be identical. |
| Fully nested intervals (e.g., `[1,10]`, `[2,3]`, `[4,5]`) | The algorithm must keep the outermost interval only. |
| Touching intervals (`[1,2]`, `[2,3]`) | Some definitions treat touching as overlapping; LeetCode expects them to be merged. |
| Intervals already sorted vs. unsorted | Confirms that the solution does not rely on pre‑sorted input. |
| Large coordinate values (up to 10⁹) | Guarantees no overflow when using `int` in Java/C++ (still safe). |

---
## Mock Interview Follow‑up Q&As
**Q1:** *Can we solve the problem in O(n) time without sorting?*  
**A:** Only if additional information is given (e.g., the range of possible coordinates is small enough for bucket/counting sort). For arbitrary integers, sorting is required, so O(n log n) is optimal.

**Q2:** *What if the intervals are given as a linked list instead of an array?*  
**A:** Convert to an array/vector (O(n) time, O(n) space) or sort the linked list using merge‑sort in O(n log n) time and O(1) extra space, then apply the same linear merge.

**Q3:** *How would you modify the algorithm to also return the total length covered by the merged intervals?*  
**A:** After merging, iterate over the resulting intervals and accumulate `end - start`. This is O(k) where `k` is the number of merged intervals.

**Q4:** *If the input size is huge and does not fit in memory, can we still merge intervals?*  
**A:** Use an external‑sort (e.g., sort chunks on disk) and then stream the sorted intervals, merging on the fly while keeping only the current merged interval in memory.
