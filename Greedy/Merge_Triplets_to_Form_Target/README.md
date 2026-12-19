# Merge Triplets to Form Target

## Problem Statement
You are given a list of **triplets** `triplets[i] = [a_i, b_i, c_i]` and a **target** triplet `target = [x, y, z]`.  
You may perform the following operation any number of times:

- Choose two triplets `t1` and `t2` and replace `t1` with a new triplet `[max(t1[0], t2[0]), max(t1[1], t2[1]), max(t1[2], t2[2])]`.

The operation is equivalent to taking the element‑wise maximum of any subset of triplets.  
Return `true` if it is possible to obtain `target` after any sequence of operations, otherwise return `false`.

### Core Challenges
* Recognize that the merge operation is **commutative** and **idempotent** – the order does not matter and merging the same triplet twice changes nothing.
* Any value larger than the corresponding component of `target` can never be “reduced”, therefore such triplets must be discarded.
* After discarding, we only need to know whether each component of `target` can be **covered** by at least one remaining triplet.

## Approaches

### 1️⃣ Brute‑Force (Exponential)
Enumerate every subset of `triplets`, compute the element‑wise maximum, and compare with `target`.

* **Time Complexity:** `O(2^n * 3)` – exponential in the number of triplets.
* **Space Complexity:** `O(1)` besides the input (or `O(n)` for recursion stack).

### 2️⃣ Better / Intermediate Optimization
* Filter out triplets that have any component greater than `target`.
* For the remaining list, keep a running maximum for each dimension while scanning once.
* After the scan, check if the three running maxima equal the target.

* **Time Complexity:** `O(n)` – linear scan.
* **Space Complexity:** `O(1)`.

### 3️⃣ Optimal (Same as Better, but expressed more concisely)
The “better” solution is already optimal because we only need three boolean flags:
* `hasX` – exists a triplet with `a == target[0]` and `b <= target[1]` and `c <= target[2]`.
* `hasY` – exists a triplet with `b == target[1]` and `a <= target[0]` and `c <= target[2]`.
* `hasZ` – exists a triplet with `c == target[2]` and `a <= target[0]` and `b <= target[1]`.

If all three flags are true, `target` is reachable.

* **Time Complexity:** `O(n)` – single pass.
* **Space Complexity:** `O(1)`.

## Interview Narrative – From Brute‑Force to Optimal

1. **Start with the definition** – “merge = element‑wise max”.
2. **Ask yourself**: “What can go wrong if a component exceeds the target?” – it can never be lowered, so those triplets are useless.
3. **Brute‑Force** shows the exhaustive idea but quickly hits the exponential wall.
4. **Observation**: we don’t need the exact subset, only to know whether each dimension can be covered.
5. **Derive the linear scan** – keep three flags or three running maxima.
6. **Conclude** with the optimal O(n) solution and discuss edge‑case handling.

## Edge Cases Interviewers Love

| Situation | Why it’s tricky | Expected handling |
|-----------|----------------|-------------------|
| No triplet is ≤ target in any dimension | All are discarded → answer `false`. |
| Exactly one triplet equals the target | Immediate `true`. |
| Multiple triplets each cover a different component | Need to combine them; flags must all be true. |
| Duplicate triplets | Doesn’t affect correctness; algorithm is idempotent. |
| Large `n` (up to 10⁵) | Guarantees O(n) solution is required. |

## Mock Interview Follow‑up Q&A

**Q1:** *Can we stop early once we have all three flags true?*  
**A:** Yes. As soon as `hasX && hasY && hasZ` become true we can return `true` without scanning the rest.

**Q2:** *What if the input contains negative numbers?*  
**A:** The algorithm works unchanged because the comparison is still “≤ target”. The problem statement on LeetCode guarantees non‑negative values, but the logic is generic.

**Q3:** *How would you modify the solution if the triplets had length k instead of 3?*  
**A:** Generalise the three flags to a boolean array of size k and check each dimension independently while still discarding any triplet that exceeds the target in any component. The complexity stays `O(n·k)`.

**Q4:** *Is there any benefit to sorting the triplets?*  
**A:** Sorting does not improve the asymptotic complexity; the linear scan already gives the optimal bound. Sorting would add `O(n log n)` overhead.

---

**Bottom line:** The optimal solution is a single pass with constant extra space – exactly what interviewers look for after you demonstrate the thought process from brute force to greedy insight.
