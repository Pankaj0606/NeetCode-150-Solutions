# Valid Parenthesis String (LeetCode 678)

## Problem Statement
Given a string `s` containing only three types of characters: `'('`, `')'` and `'*'`, we need to determine if `s` can be **valid**. A string is valid if we can replace each `'*'` with either `'('`, `')'` or an empty string so that the resulting string is a **well‑formed parentheses** string.

### Core Challenges
1. **Wildcard handling** – `'*'` can become three different characters, exploding the search space.
2. **Balancing parentheses** – we must ensure that at any point the number of closing brackets never exceeds the number of opening ones.
3. **Efficiency** – a naïve exhaustive search is exponential; interviewers expect you to reason about pruning and greedy invariants.

---

## Approaches
We present three progressively better solutions for both C++ and Java.

### 1️⃣ Brute‑Force (Backtracking) – O(3^n) time, O(n) space
We recursively try every possible substitution for each `'*'`. If at any recursion step the number of open parentheses (`open`) becomes negative we prune that branch.

**Why it works:** It explores the entire decision tree, guaranteeing correctness.

**Drawback:** Exponential blow‑up – infeasible for `n > 20`.

---

### 2️⃣ Intermediate DP / Set‑Based Exploration – O(n²) time, O(n) space
Instead of enumerating every concrete string, we keep a **set of possible open‑parentheses counts** after processing each character.
* For `'('` we increment every count.
* For `')'` we decrement (and discard negatives).
* For `'*'` we consider three actions: `+1`, `-1`, or `0`.
After each step we prune duplicate counts. The set size is bounded by `n`, giving a worst‑case quadratic runtime.

**Why it’s better:** It collapses many equivalent branches into a single state, dramatically reducing the search space while still being easy to explain.

---

### 3️⃣ Optimal Greedy – O(n) time, O(1) space
Maintain two counters while scanning left‑to‑right:
* `low` – the **minimum** possible number of open brackets.
* `high` – the **maximum** possible number of open brackets.
When we see:
* `'('` → `low++ , high++`
* `')'` → `low-- , high--`
* `'*'` → `low--` (treat as `')'`) and `high++` (treat as `'('`).
Clamp `low` to `0` because we can always discard extra closing brackets by turning a preceding `'*'` into `'('` or empty. If at any point `high < 0` the string is impossible. At the end, the string is valid iff `low == 0`.

**Why it’s optimal:** The two counters capture the entire feasible interval of open‑parentheses counts; no extra memory is needed and each character is processed once.

---

## Complexity Summary
| Approach | Time | Space |
|----------|------|-------|
| Brute‑Force (Backtrack) | O(3^n) | O(n) (recursion stack) |
| DP / Set‑Based | O(n²) (worst case) | O(n) |
| Greedy (Optimal) | O(n) | O(1) |

---

## Interview Narrative – From Brute to Optimal
1. **Start with the obvious:** “I would try every substitution for `'*'` using backtracking.” Write the recursive solution.
2. **Identify the bottleneck:** Exponential states. Ask the interviewer if we can **reuse** states that share the same number of open brackets.
3. **Introduce a DP/Set view:** “Instead of concrete strings, we only need to know how many opens are possible after each prefix.” Show the set‑based implementation.
4. **Push further:** Observe that the set is always a **contiguous interval** `[low, high]`. This leads to the greedy two‑counter method, which runs in linear time and constant space.
5. **Conclude:** “Thus we have an O(n) solution that is both simple to code and optimal.”

---

## Edge Cases Interviewers Love
| Input | Reason it’s tricky |
|-------|--------------------|
| `"*"` | Single wildcard – can be empty.
| `"(**)"` | Wildcards inside parentheses.
| `"(((******))"` | Large number of `'*'` that must be balanced.
| `"))))"` | Too many closing brackets – should fail early.
| `""` (empty) | Vacuously valid.
| `"*())"` | Needs `'*'` to become `'('` to compensate.

---

## Mock Interview Follow‑up Q&A
1. **Q:** *Can we modify the greedy algorithm to also return one possible valid string?*  
   **A:** Yes. Keep a stack of decisions for `'*'` (e.g., treat as `'('` when needed) and reconstruct a concrete assignment after the scan.
2. **Q:** *What if `'*'` could only be `'('` or empty, not `')'`?*  
   **A:** The greedy interval changes: `low` never decreases, `high` increases for `'('` and stays the same for `'*'`. The same idea applies.
3. **Q:** *How would you adapt the solution for a streaming input where the string is too large to store?*  
   **A:** The greedy method works on a stream because it only needs two counters.
4. **Q:** *Is there a DP solution with O(n) space and O(n²) time?*  
   **A:** Yes – a classic DP table `dp[i][j]` indicating whether `s[i..j]` can be valid. It runs in O(n³) naïvely, but with pruning it can be reduced to O(n²).

---

## Ready‑to‑Submit Implementations
Below are the three approaches for **C++** and **Java** following the LeetCode class signature `class Solution { public: bool checkValidString(string s); }` (C++) and `class Solution { public: boolean checkValidString(String s); }` (Java).
