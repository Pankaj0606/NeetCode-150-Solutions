# Meeting Rooms – Interview Guide

## Problem Statement
Given an array of **intervals** where `intervals[i] = [start_i, end_i]`, determine if a person can attend **all** meetings. Return `true` if there are **no overlapping** intervals, otherwise return `false`.

### Core Challenges
1. Detecting any overlap among a set of intervals.
2. Handling edge‑cases such as zero‑length meetings, unsorted input, and large input sizes.
3. Communicating the trade‑offs between a naïve O(n²) scan and the optimal O(n log n) solution.

---

## Approaches
### 1️⃣ Brute‑Force (O(n²) time, O(1) space)
Compare every pair of intervals. If any pair overlaps, return `false`.

### 2️⃣ Better / Intermediate (O(n log n) time, O(1) extra space)
* Sort the intervals by **start time**.
* Scan once and compare each interval with its immediate predecessor – if `prev.end > cur.start` there is an overlap.
* Sorting dominates the runtime, giving O(n log n).

### 3️⃣ Optimal (O(n log n) time, O(1) space – same as "Better")
The “better” approach is already optimal for this problem because any solution must at least look at every interval and, in the worst case, sort them.  Some candidates mention a **min‑heap** (O(n log n) time, O(n) space) – it works but uses more memory, so the sorted‑array scan is preferred.

---

## Complexity Summary
| Approach | Time | Space |
|----------|------|-------|
| Brute‑Force | O(n²) | O(1) |
| Better / Optimal (sort & scan) | O(n log n) | O(1) |
| Heap‑based (alternative) | O(n log n) | O(n) |

---

## How to Walk the Interviewer Through the Progression
1. **Start with the definition of overlap** – two intervals `[a,b]` and `[c,d]` overlap iff `a < d && c < b`.
2. **Brute‑Force** – show the double loop, explain why it works, then point out the quadratic blow‑up.
3. **Observation** – after sorting by start time, any overlap can only happen between **adjacent** intervals. This eliminates the need for the inner loop.
4. **Implement the sort‑and‑scan** – discuss choice of comparator, stability, and why we only need O(1) extra space.
5. **Optional discussion** – a min‑heap can also detect overlaps but uses extra memory; mention why the sorted array is preferable.

---

## Edge Cases Interviewers Love
| Input | Reason |
|-------|--------|
| `[]` or single interval | Trivially `true` – no pair to conflict. |
| Intervals with same start time, e.g., `[[1,4],[1,3]]` | Overlap because start is equal and end of one is after the other's start. |
| Zero‑length meetings, e.g., `[[5,5],[5,6]]` | Overlap only if the zero‑length meeting’s end (`5`) is **greater** than the next start – here it is not, so `true`. |
| Large coordinates (up to 10⁹) | Ensure you use `long`/`int64` only if language requires; int is fine in Java/C++ for given constraints. |
| Already sorted vs. reverse sorted input | Confirms your algorithm does not rely on pre‑sorted data. |

---

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve this in O(n) time without sorting?*  
**A:** Only if the input is already sorted or we have additional constraints (e.g., bounded range allowing bucket sort). In the general case, sorting is required to guarantee detection of all overlaps.

**Q2:** *What if we need to return the **minimum number of meeting rooms** instead of a yes/no?*  
**A:** Use a min‑heap of end times or a sweep‑line with two sorted arrays (starts and ends). The answer is the maximum size the heap reaches.

**Q3:** *How would you modify the solution for **open intervals** (end is not inclusive)?*  
**A:** Change the overlap check to `prevEnd > curStart` → `prevEnd > curStart` still works because open intervals only overlap when `prevEnd > curStart`. If they were half‑open `[start, end)`, the same condition applies.

**Q4:** *Is there a way to early‑exit while sorting?*  
**A:** Not with standard library sorts; however, you could implement a custom quick‑select‑based partition that checks for overlap during partitioning, but the worst‑case complexity remains O(n log n).

---

## TL;DR
* **Brute‑Force:** double loop, O(n²).
* **Optimal:** sort by start, then linear scan, O(n log n) time, O(1) extra space.
* Communicate the reasoning clearly, discuss edge cases, and be ready to extend the solution to related problems (e.g., minimum rooms).
