# K Closest Points to Origin

## Problem Statement
Given an array `points` where `points[i] = [xi, yi]` represents a point on the X‑Y plane and an integer `k`, return **the `k` closest points to the origin (0,0)**. The distance between a point `(x, y)` and the origin is the Euclidean distance `sqrt(x² + y²)`. The answer can be returned in **any order**.

### Core Challenges
1. **Choosing the right data structure** – we need to keep only the `k` smallest distances while scanning the whole input.
2. **Balancing time vs. space** – a naïve full sort is simple but not optimal for large `n`.
3. **Handling ties and negative coordinates** – distance is always non‑negative, but the sign of coordinates must not affect the comparison.
4. **Edge‑case robustness** – empty input, `k == points.length`, duplicate points, and large coordinate values (up to 10⁴) that could overflow an `int` if squared.

---

## Approaches
### 1️⃣ Brute‑Force (Sort All)
* Compute the squared distance for every point.
* Store `(distance, index)` pairs, sort them **ascending**.
* Return the first `k` points.

**Complexities**
- Time: `O(n log n)` – sorting dominates.
- Space: `O(n)` – auxiliary array of distances.

### 2️⃣ Better (Max‑Heap of Size k)
* Maintain a **max‑heap** (priority queue) that holds at most `k` points.
* For each point, push `(distance, point)` onto the heap.
* If the heap size exceeds `k`, pop the farthest point (the heap root).
* After processing all points, the heap contains the `k` closest.

**Complexities**
- Time: `O(n log k)` – each push/pop is `log k`.
- Space: `O(k)` – only the heap is stored.

### 3️⃣ Optimal (Quick‑Select / `nth_element`)
* Use the **Quick‑Select** idea to partition the array around the `k`‑th smallest distance.
* In C++ we can call `std::nth_element` which does exactly that in average `O(n)` time.
* In Java we implement a manual quick‑select (or use `Arrays.sort` with a custom comparator for simplicity, which is still `O(n log n)` – here we provide a true quick‑select for optimality).
* After partitioning, the first `k` elements are the answer.

**Complexities**
- Time: `O(n)` average, `O(n²)` worst‑case (rare, mitigated by random pivot).
- Space: `O(1)` extra (in‑place partition).

---

## Interview Narrative: From Brute‑Force to Optimal
1. **Start with the obvious** – “I’ll compute every distance and sort.” This shows you understand the problem and can produce a correct solution quickly.
2. **Identify the bottleneck** – sorting the whole list is unnecessary because we only need the top `k`.
3. **Introduce a heap** – “I can keep a max‑heap of size `k` so I only store the candidates I care about.” This demonstrates knowledge of appropriate data structures and improves the runtime to `O(n log k)`.
4. **Push further** – “If we want linear average time, we can use quick‑select to partition the array around the `k`‑th distance.” Mention `nth_element` in C++ or a custom quick‑select in Java. This shows depth of algorithmic thinking.
5. **Discuss trade‑offs** – heap is deterministic `O(n log k)` and easy to code; quick‑select is faster on average but has a pathological worst case and is a bit more error‑prone.

---

## Edge Cases Interviewers Love
| Case | Why it matters | How we handle |
|------|----------------|--------------|
| `k == points.length` | No filtering needed | Return the original vector (or copy) directly.
| Duplicate points | Distance ties should not break correctness | Our comparisons use `<=`/`>` consistently; ties are kept arbitrarily which is allowed.
| Large coordinates (`|xi|,|yi| ≤ 10⁴`) | Squaring fits in 32‑bit (`10⁴² = 10⁸` < 2³¹) but be explicit about using `long long` in C++ to avoid overflow if constraints change. | Use `long long` for distance computation.
| Empty input (`points = []`) | Should return empty list, not crash. | Guard with early return.
| `k = 0` | Trivial but must not access invalid indices. | Return empty vector/array.

---

## Mock Interview Follow‑up Q&A
**Q1.** *Can we solve this without extra space?*  
**A:** Yes, the quick‑select approach works in‑place, using only `O(1)` auxiliary space (aside from recursion stack). The heap approach needs `O(k)` extra space.

**Q2.** *What if the points are streamed one by one and we cannot store them all?*  
**A:** The max‑heap of size `k` is perfect for a streaming scenario – we keep only the best `k` seen so far.

**Q3.** *How would you modify the solution for Manhattan distance (`|x|+|y|`)?*  
**A:** Replace the distance formula with `abs(x)+abs(y)`. The rest of the algorithm (heap or quick‑select) stays unchanged because we only rely on a monotonic distance metric.

**Q4.** *What if we need the `k` farthest points instead of the closest?*  
**A:** Flip the comparator: use a **min‑heap** of size `k` (or keep the max‑heap but pop when size > `k` for farthest) or adjust the quick‑select to partition around the `(n‑k)`‑th largest distance.

---

## Summary
* **Brute‑Force** – simple, `O(n log n)` time, `O(n)` space.
* **Heap** – deterministic `O(n log k)` time, `O(k)` space, great for streaming.
* **Quick‑Select** – average `O(n)` time, `O(1)` extra space, optimal for static arrays.

Choose the approach that matches the constraints and interview vibe. Happy coding!
