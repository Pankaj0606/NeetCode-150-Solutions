# Jump Game II – Interview Guide

## Problem Statement
Given an array of non‑negative integers `nums`, where each element represents the maximum jump length from that position, return the minimum number of jumps required to reach the last index. You are initially positioned at the first index. It is guaranteed that you can always reach the last index.

**Example**
```
Input:  nums = [2,3,1,1,4]
Output: 2
Explanation: Jump 1 step from index 0 to 1, then 3 steps to the last index.
```

## Core Challenges
1. **Choosing the optimal next jump** – a greedy decision at each step can lead to the global optimum, but proving it is non‑trivial.
2. **Balancing time vs. space** – a naïve DP explores all previous positions (O(n²) time, O(n) space). Interviewers love to see you reason about why a linear‑time, constant‑space solution exists.
3. **Edge‑case awareness** – single‑element arrays, large jumps that overshoot the end, and arrays filled with zeros (except the last element) are common traps.

---

## Approaches
### 1️⃣ Brute‑Force (DP O(n²) time, O(n) space)
For each index `i` compute the minimum jumps needed to reach it by scanning all previous indices `j` that can jump to `i`.
```
for i = 1 … n‑1:
    dp[i] = INF
    for j = 0 … i‑1:
        if j + nums[j] >= i:
            dp[i] = min(dp[i], dp[j] + 1)
```
*Time*: O(n²) – every pair of indices may be examined.
*Space*: O(n) – the `dp` array.

### 2️⃣ Better / Intermediate (BFS O(n²) worst‑case, O(n) space)
Treat each index as a node in a graph; edges go from `i` to every `k` where `i < k ≤ i+nums[i]`. Perform a level‑order BFS until the last index is reached. Each level corresponds to one jump.
*Time*: O(n²) in the worst case (e.g., `nums = [1,1,1,…]`).
*Space*: O(n) for the visited array and queue.
This is conceptually clearer than the DP table and mirrors how many candidates initially think about the problem.

### 3️⃣ Optimal (Greedy O(n) time, O(1) space)
Maintain two pointers while scanning the array once:
- `currentEnd` – the farthest index reachable with the current number of jumps.
- `farthest` – the farthest index reachable with one additional jump.
When the iterator reaches `currentEnd`, we must increase the jump count and set `currentEnd = farthest`.
```
for i in 0 … n‑2:
    farthest = max(farthest, i + nums[i])
    if i == currentEnd:
        jumps++
        currentEnd = farthest
```
*Time*: O(n) – each element is processed once.
*Space*: O(1) – only a few integer variables.
The greedy proof relies on the fact that extending `currentEnd` as far as possible never harms the optimal solution.

---

## How to Transition During an Interview
1. **Start with the brute‑force DP** – it shows you understand the definition of “minimum jumps”.
2. **Identify the bottleneck** – O(n²) comes from repeatedly scanning previous positions.
3. **Introduce the graph view** – each index is a node; a BFS naturally yields the minimum number of edges (jumps). Explain the visited set to avoid revisiting nodes.
4. **Spot the pattern** – while performing BFS you notice that you only need the *rightmost* reachable index of the current level. That insight leads directly to the greedy two‑pointer solution.
5. **Present the greedy code** – emphasize O(1) space and linear time, and be ready to sketch a short proof.

---

## Edge Cases Interviewers Love
| Input | Reason it’s tricky |
|-------|--------------------|
| `[0]` | Single element – answer is 0.
| `[1,0]` | Immediate jump lands on the last index.
| `[2,0,0]` | Large jump that overshoots the end.
| `[1,1,1,1,1]` | Linear walk – worst‑case for BFS.
| `[100000,0,0,…]` (large `n`) | Tests O(1)‑space greedy vs. O(n)‑space solutions.

---

## Mock Interview Follow‑up Q&As
**Q1:** *Can we solve the problem with recursion and memoization?*  
**A:** Yes, a top‑down DP (`dfs(i) = 1 + min(dfs(j))` for all reachable `j`) works but still has O(n²) time in the worst case and risks stack overflow for large `n`.

**Q2:** *Why does the greedy approach guarantee the minimum number of jumps?*  
**A:** At each jump we choose the farthest reachable index within the current jump range. Any optimal solution must make a jump no later than that farthest point; otherwise it would need an extra jump to get past it. Hence extending `currentEnd` greedily never increases the total jumps.

**Q3:** *How would you modify the algorithm to also return the actual jump indices?*  
**A:** Keep a `prev` array during the greedy scan: when `i` becomes the new `currentEnd`, store the index that gave the current `farthest`. After the loop, backtrack from the last index using `prev` to reconstruct the path.

**Q4:** *What if the array could contain negative numbers?*  
**A:** The problem definition breaks – a negative jump would move you backwards, turning the graph into one with cycles. The greedy proof no longer holds; you’d need a BFS/DP that handles cycles and detects unreachable states.

---

**Bottom line:** Start simple, expose the inefficiency, then guide the interviewer toward the linear‑time greedy insight. This progression demonstrates problem‑solving depth and communication skills.
