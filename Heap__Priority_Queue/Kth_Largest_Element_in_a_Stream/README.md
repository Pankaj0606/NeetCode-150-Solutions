# Kth Largest Element in a Stream

## Problem Statement
You are given an integer `k` and an initial integer array `nums`.  Implement a class `KthLargest` that:
1. Initializes with `k` and the array `nums`.
2. Supports a method `int add(int val)` (or `int add(int val)` in Java) which inserts `val` into the stream and returns the **k‑th largest** element in the stream after the insertion.

The stream can be arbitrarily long – the solution must be efficient for both construction and each `add` operation.

## Core Challenges
* Maintaining the *k‑th* largest element without sorting the entire stream after every insertion.
* Handling duplicate values correctly.
* Keeping the solution **online** – we cannot wait until all values are known.
* Balancing time vs. space: a naïve solution is simple but too slow; the optimal solution uses extra space proportional to `k`.

---

## Approaches
### 1️⃣ Brute‑Force (Worst)
* **Idea** – Keep **all** numbers in a container (e.g., `vector`/`ArrayList`). After each `add`, sort the container in descending order and pick the element at index `k‑1`.
* **Complexities**
  * Construction: `O(n log n)` (sorting the initial array).
  * `add`: `O(m log m)` where `m` is the current stream size (because we sort again).
  * Space: `O(m)` – we store every element.
* **When to use** – Only when `k` and the number of operations are tiny; good for a quick prototype or to illustrate the baseline.

### 2️⃣ Better / Intermediate Optimization
* **Idea** – Use a **balanced BST** (`multiset` in C++, `TreeMap`/`TreeSet` in Java) that keeps elements sorted. Insertion is `O(log m)`. To obtain the k‑th largest we can keep an iterator that points to the element `k‑1` positions from the end and update it on each insertion.
* **Complexities**
  * Construction: `O(n log n)` (insert each initial element).
  * `add`: `O(log m)` for insertion + `O(1)` amortized to move the iterator.
  * Space: `O(m)`.
* **When to use** – When you need ordered iteration for other queries (e.g., range queries) but still want better than full re‑sorting.

### 3️⃣ Optimal (Best) – Min‑Heap of Size `k`
* **Idea** – Maintain a **min‑heap** that stores exactly the `k` largest elements seen so far. The heap root is the smallest among those `k` elements, i.e., the current k‑th largest.
  * If the heap size is `< k`, simply push the new value.
  * Otherwise, push the new value **only** if it is larger than the heap root, popping the root first.
* **Complexities**
  * Construction: `O(n log k)` – each initial element may cause a heap operation.
  * `add`: `O(log k)` – heap size never exceeds `k`.
  * Space: `O(k)` – we store only the top `k` elements.
* **Why it’s optimal** – Each operation touches at most `log k` nodes, which is the theoretical lower bound for a comparison‑based structure that must keep the k‑th order statistic online.

---

## Explaining the Transition in an Interview
1. **Start with the brute‑force** to show you understand the problem and can produce a correct solution quickly.
2. **Identify the bottleneck** – sorting the whole stream on every `add` is `O(m log m)` and will TLE for large `m`.
3. **Introduce a data structure that gives faster ordered insertions** – a balanced BST reduces insertion to `O(log m)`, but we still keep *all* elements.
4. **Ask the interviewer** what the *minimum* information we truly need is.  Since we only ever need the k‑th largest, we can discard everything smaller than it.
5. **Present the min‑heap of size `k`** – it stores exactly the needed information, giving `O(log k)` per operation and `O(k)` space.
6. **Optional discussion** – talk about edge cases, duplicate handling, and why a max‑heap would be less convenient (you’d need to pop `k‑1` elements each query).

---

## Edge Cases Interviewers Love
| Edge case | Why it matters | How each approach handles it |
|-----------|----------------|-----------------------------|
| `k` > initial array size | Constructor must still work; the heap will be smaller than `k` until enough `add` calls. | All approaches: just insert; optimal heap returns the smallest element when size < k (or undefined – we can define behavior). |
| All elements are the same | Tests duplicate handling and that the k‑th largest can be equal to others. | All approaches naturally keep duplicates; BST/multiset must allow equal keys. |
| Negative numbers & large magnitude | Ensures no overflow or sign bugs. | No special handling needed; heap works with any `int`. |
| Frequent `add` calls (e.g., 10⁵) with small `k` | Highlights the importance of `O(log k)` vs. `O(log m)`. | Brute‑force will TLE; BST is slower than heap; heap shines. |
| `k == 1` (largest element) | Reduces to “maintain max”. | Heap becomes a min‑heap of size 1 – essentially tracking the maximum. |

---

## Mock Interview Follow‑up Q&As
**Q1:** *Can we solve this with a max‑heap?*  
**A:** Yes, but you would need to pop `k‑1` elements on each query to reach the k‑th largest, which makes `add` `O(k log n)`. The min‑heap of size `k` gives `O(log k)`.

**Q2:** *What if we need to support removal of arbitrary elements from the stream?*  
**A:** The min‑heap alone cannot delete arbitrary values efficiently. We would need a balanced BST (multiset) or a hash‑map + lazy deletion technique.

**Q3:** *How would you adapt the solution for a **sliding window** of the last `N` elements?*  
**A:** Use a deque or a balanced BST that supports removal of the element exiting the window, while still maintaining a min‑heap of size `k` for the window. The removal cost becomes `O(log N)`.

**Q4:** *Is there a way to achieve `O(1)` per `add`?*  
**A:** Not with a comparison‑based model while keeping exact order statistics. You could use a **bucket / counting sort** approach if the value range is bounded (e.g., 0 ≤ val ≤ 10⁴), achieving amortized `O(1)` but at the cost of large extra space.

---

## TL;DR
* **Brute‑force:** store everything, sort each time – `O(m log m)` per `add`.
* **Better:** balanced BST (`multiset`) – `O(log m)` per `add`, still `O(m)` space.
* **Optimal:** min‑heap of size `k` – `O(log k)` per `add`, `O(k)` space.

Use the optimal heap solution in production; discuss the trade‑offs and the thought process to impress interviewers.
