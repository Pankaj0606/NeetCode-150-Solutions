# Minimum Interval to Include Each Query

## Problem Statement
You are given a list of **intervals** `intervals[i] = [start_i, end_i]` and a list of **queries** `queries[j]`. For each query point `q`, you need to find the length of the **smallest interval** that contains `q`. The length of an interval `[a, b]` is `b - a + 1`. If no interval contains `q`, return `-1` for that query.

**Input**
- `intervals`: `vector<vector<int>>` / `int[][]` – `1 <= intervals.length <= 10^5`
- `queries`: `vector<int>` / `int[]` – `1 <= queries.length <= 10^5`
- All coordinates are in the range `[1, 10^9]`.

**Output**
- An array `answer` where `answer[j]` is the length of the smallest interval that includes `queries[j]` or `-1` if none exists.

## Core Challenges
1. **Huge input size** – a naïve `O(N·Q)` solution will time‑out.
2. **Dynamic interval eligibility** – as we sweep through query points, intervals become *eligible* (their start ≤ query) and later become *ineligible* (their end < query).
3. **Finding the minimum length quickly** – we need a data structure that can give the smallest length among all currently eligible intervals.

## Approaches
### 1️⃣ Brute‑Force (Worst‑Case)
For each query, scan every interval, check containment, and keep the minimum length.

**Complexity**
- Time: `O(N·Q)` – unacceptable for the given constraints.
- Space: `O(1)` besides the output array.

**When to mention** – good to start the conversation, show you understand the baseline and why it fails.

---
### 2️⃣ Sweep Line + Min‑Heap (Better / Intermediate)
1. Sort `queries` while remembering original indices.
2. Sort `intervals` by their start coordinate.
3. Iterate queries in ascending order.
   * Add every interval whose `start <= query` to a **min‑heap** keyed by interval length.
   * Remove intervals from the heap whose `end < query` (they can no longer cover any future query).
   * The top of the heap now holds the smallest‑length interval that covers the current query.
4. Write the answer back to the original index.

**Complexity**
- Time: `O((N + Q) log N)` – each interval is pushed/popped at most once.
- Space: `O(N)` for the heap and the sorted auxiliary arrays.

**Why it works** – the heap always contains exactly the intervals that *could* cover the current query, and it is ordered by length, giving `O(1)` access to the optimum.

---
### 3️⃣ Sweep Line + Min‑Heap (Optimal)
The “better” approach is already optimal for this problem because any solution must at least look at every interval and every query once. The implementation can be slightly refined (e.g., using a `multiset` instead of a heap) but the asymptotic bounds stay the same: `O((N+Q) log N)` time and `O(N)` space.

**Key points to stress in an interview**
- Sorting is `O(N log N + Q log Q)` which is dominated by the heap operations.
- Each interval is inserted **once** and removed **once**, guaranteeing linear heap work.
- No need for segment trees or binary indexed trees – the heap gives the minimum length directly.

## Transition from Brute‑Force to Optimal (Interview Narrative)
1. **State the brute‑force** and point out its `O(N·Q)` blow‑up.
2. **Observe monotonicity** – if we process queries in sorted order, the set of intervals that can cover a query only grows (by start) and shrinks (by end).
3. **Introduce a data structure** that can maintain the *minimum* among a dynamic set → a min‑heap.
4. **Explain the sweep** – add intervals when they become eligible, discard when they become useless.
5. **Conclude** with the final complexity and why it meets the constraints.

## Edge‑Case Checklist (Interviewers love these!)
| Edge case | Why it matters | How we handle |
|-----------|----------------|--------------|
| No interval contains a query | Should output `-1` | Heap empty → answer `-1` |
| Multiple intervals with the same length | Tie‑breaking not required, any works | Heap stores length only; ties are fine |
| Queries unsorted / duplicate queries | Must map back to original order | Store original index; duplicates processed independently |
| Very large coordinates (up to 1e9) | Prevent overflow when computing length | Use `long long` in C++ or `int` (still safe because length ≤ 1e9) |
| Single‑element intervals | Length = 1, still works | Heap handles length = 1 |

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve this without a heap?*  
**A:** Yes, a balanced BST (`multiset` in C++ or `TreeMap` in Java) can also keep intervals ordered by length and support removal of expired intervals in `O(log N)`. The overall complexity remains the same.

**Q2:** *What if we need to answer online queries (queries arrive one‑by‑one)?*  
**A:** We could keep the intervals sorted by start and use a pointer to add new intervals as queries increase. For arbitrary order we would need a segment tree or interval tree, which gives `O(log N)` per query.

**Q3:** *How would you modify the solution to return the actual interval instead of its length?*  
**A:** Store the interval’s `[start, end]` together with its length in the heap. When popping the top, return the stored interval.

**Q4:** *Is there a way to achieve `O(N + Q)` time?*  
**A:** Not with arbitrary intervals because we need to maintain a dynamic minimum; a lower bound of `Ω((N+Q) log N)` exists due to the need to order intervals by length.

---
**Happy coding!**
