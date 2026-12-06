# Insert Interval

## Problem Statement
Given a set of non-overlapping intervals sorted by their start time, insert a new interval into the list (merge if necessary) and return the resulting list of intervals.

**Input**
- `intervals`: a vector/array of intervals where each interval is represented as `[start, end]` and `intervals[i][0] <= intervals[i][1]`.
- `newInterval`: a single interval `[start, end]`.

**Output**
- The list of intervals after inserting `newInterval` and merging any overlapping intervals. The output must also be sorted by start time.

## Core Challenges
1. **Maintaining order** – the original list is sorted; we must keep the result sorted.
2. **Merging overlapping intervals** – after insertion, the new interval may overlap with several existing intervals.
3. **Edge cases** – empty input, new interval before/after all intervals, complete containment, etc.

## Approaches
### 1️⃣ Brute‑Force (Sort + Merge)
1. Append `newInterval` to the end of `intervals`.
2. Sort the whole list by start time (`O(n log n)`).
3. Perform a classic merge pass (`O(n)`).

**Complexities**
- Time: `O(n log n)` – dominated by sorting.
- Space: `O(n)` – for the sorted copy (or in‑place sort).

### 2️⃣ Better (Insert then Merge in One Pass)
1. Find the correct insertion index using binary search (`lower_bound`) – `O(log n)`.
2. Insert `newInterval` at that index (vector `insert` is `O(n)` but we avoid a full sort).
3. Merge the list in a single linear scan (`O(n)`).

**Complexities**
- Time: `O(n)` – insertion + merge (the `O(log n)` search is negligible).
- Space: `O(1)` extra (besides the output list).

### 3️⃣ Optimal (Single Pass Without Explicit Insertion)
Iterate through `intervals` once and build the answer on the fly:
- Add all intervals that end **before** `newInterval` starts.
- Merge all intervals that overlap with `newInterval` (expand its bounds).
- Add the merged `newInterval`.
- Append the remaining intervals.

**Complexities**
- Time: `O(n)` – one pass.
- Space: `O(1)` extra (output list only).

## Interview Narrative – From Brute‑Force to Optimal
1. **Start with the obvious** – “I’ll just add the interval and sort, then merge.” This shows you understand the problem.
2. **Identify the bottleneck** – sorting is unnecessary because the input is already sorted.
3. **Propose a better insertion** – use binary search to place the new interval, then merge.
4. **Push further** – realize you don’t even need to physically insert; you can treat the new interval as a moving window while scanning once. This demonstrates optimal thinking and mastery of two‑pointer techniques.

## Edge Cases Interviewers Love
| Case | Why it’s tricky |
|------|-----------------|
| `intervals = []` | Must return `[newInterval]`.
| `newInterval` before all others (`newInterval.end < intervals[0].start`) | No merging, just prepend.
| `newInterval` after all others (`newInterval.start > intervals.back().end`) | Append.
| `newInterval` completely covers several intervals | Must merge into a single large interval.
| `newInterval` is completely inside an existing interval | Result is unchanged except the new interval disappears.
| Adjacent intervals (`end == start`) – depending on definition, they are considered overlapping for this problem. |

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve this in‑place without extra space?*  
**A:** Yes. The optimal approach builds the answer in the same vector by using an index pointer to overwrite processed elements, achieving `O(1)` extra space.

**Q2:** *What if the input intervals are not sorted?*  
**A:** We would need to sort first (`O(n log n)`) before applying any of the above strategies.

**Q3:** *How would you adapt the solution for a streaming scenario where intervals arrive one by one?*  
**A:** Maintain a balanced BST (e.g., `TreeMap`) keyed by start time. Insertion merges with predecessor/successor in `O(log n)`.

**Q4:** *Can you generalize this to a “remove interval” operation?*  
**A:** Yes – iterate and split intervals that intersect the removal interval, similar to the merge logic but producing up to two pieces per overlapping interval.

---
*Feel free to copy the ready‑to‑submit code snippets below for C++ and Java.*

---
