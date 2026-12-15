# Jump Game

## Problem Statement
Given an integer array `nums`, you are initially positioned at the array's first index. Each element in the array represents your maximum jump length at that position. Return **true** if you can reach the last index, otherwise return **false**.

```
Example 1:
Input: nums = [2,3,1,1,4]
Output: true
Explanation: Jump 1 step from index 0 to 1, then 3 steps to the last index.

Example 2:
Input: nums = [3,2,1,0,4]
Output: false
Explanation: You will always arrive at index 3 no matter what. Its maximum jump length is 0, which makes it impossible to reach the last index.
```

## Core Challenges
* Recognizing that a naïve exhaustive search quickly explodes because each position can branch into many sub‑problems.
* Identifying overlapping sub‑problems that can be cached (DP) or avoided entirely (greedy).
* Reasoning about the *reachability* invariant – you only need to know the furthest index you can guarantee to reach, not the exact path.

## Approaches
### 1️⃣ Brute‑Force (Recursive Backtracking)
Try every possible jump from the current index.
```text
canJump(pos):
    if pos >= lastIndex → true
    for next in (pos+1 … min(pos+nums[pos], lastIndex)):
        if canJump(next) → true
    return false
```
*Time*: **O(2^n)** – exponential because each index may branch into many recursive calls.
*Space*: **O(n)** – recursion stack.

### 2️⃣ Better – DP / Memoization (Top‑Down)
Cache the result of each index: **GOOD** (can reach the end), **BAD** (cannot), **UNKNOWN** (not processed yet).
```text
memo[pos] = UNKNOWN for all pos
memo[last] = GOOD
canJump(pos):
    if memo[pos] != UNKNOWN → return memo[pos] == GOOD
    for next in reachable range:
        if canJump(next):
            memo[pos] = GOOD; return true
    memo[pos] = BAD; return false
```
*Time*: **O(n²)** in the worst case (each position scans forward up to `n`).
*Space*: **O(n)** for the memo array + recursion stack.

### 3️⃣ Optimal – Greedy (Linear Scan from the End)
Maintain the *goal* index you need to reach. Scan from right to left; if the current index can jump to or beyond the goal, update the goal to the current index. At the end, check if goal is 0.
```text
goal = lastIndex
for i from lastIndex down to 0:
    if i + nums[i] >= goal:
        goal = i
return goal == 0
```
*Time*: **O(n)** – single pass.
*Space*: **O(1)** – only a few integer variables.

## How to Explain the Transition in an Interview
1. **Start with the brute‑force** to show you understand the problem definition and can write a correct (but slow) solution.
2. **Identify the bottleneck** – exponential blow‑up caused by repeated work.
3. **Introduce memoization**: point out overlapping sub‑problems and how caching reduces repeated work, leading to a DP solution.
4. **Ask the interviewer** if we can do better than O(n²). This nudges the conversation toward the *reachability* insight.
5. **Derive the greedy invariant**: while scanning from the end, we only need to know the leftmost index that can still reach the current goal. This yields the linear solution.
6. **Summarize** the trade‑offs and why the greedy approach is optimal for this problem.

## Edge Cases Interviewers Love to Test
| Edge case | Reason it matters |
|-----------|-------------------|
| `nums = [0]` | Single element – already at the goal.
| `nums = [0,1]` | First element blocks any movement.
| Large jumps that overshoot the array, e.g., `[5,0,0,0]` | Ensure you cap jumps at the last index.
| All ones, e.g., `[1,1,1,1]` | Linear walk – tests O(n) logic.
| Decreasing jumps, e.g., `[4,3,2,1,0,0]` | Should return false; tests proper handling of a “dead zone”.

## Mock Interview Follow‑up Q&A
1. **Q:** *Can we modify the array in‑place to store DP results?*  
   **A:** Yes, we could reuse the input array to store a boolean reachable flag, but it destroys the original data. For LeetCode we usually keep the input immutable and use a separate memo array.
2. **Q:** *What if we need the **minimum number of jumps** instead of just reachability?*  
   **A:** That becomes the classic “Jump Game II” problem. The greedy two‑pointer/breadth‑first‑layer approach yields O(n) time and O(1) space for the minimum jumps.
3. **Q:** *Is the greedy solution provably correct?*  
   **A:** Yes. By processing indices from right to left, we maintain the invariant that `goal` is the leftmost index known to reach the end. If an index can reach `goal`, it becomes the new `goal`. When the loop finishes, `goal == 0` iff the start can reach the end.
4. **Q:** *How would you adapt the solution for a circular array where you can wrap around?*  
   **A:** The problem changes fundamentally; we would need to detect cycles and possibly use BFS on a graph of positions modulo `n`. The greedy invariant no longer holds.

---
*Prepared for a FAANG interview – clear explanations, optimal code, and interview‑ready discussion points.*
