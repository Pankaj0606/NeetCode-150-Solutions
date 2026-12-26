# Rotting Fruit (LeetCode 994)
## Problem Statement
You are given an `m x n` grid where each cell can have one of three values:
- `0` – an empty cell.
- `1` – a fresh orange.
- `2` – a rotten orange.
Every minute, any fresh orange that is 4-directionally adjacent to a rotten orange becomes rotten. Return the minimum number of minutes that must elapse until no cell has a fresh orange. If this is impossible, return `-1`.

## Core Challenges
1. **Multi‑source spread** – All rotten oranges start spreading simultaneously.
2. **Shortest time to infect all** – We need the *minimum* minutes, not just any simulation.
3. **Detect impossibility** – Fresh oranges isolated by empty cells can never rot.

## Approaches
### 1️⃣ Brute‑Force (Repeated Scanning)
- **Idea**: Simulate minute‑by‑minute. For each minute, scan the whole grid; whenever a rotten orange is found, rot its fresh neighbours in a *copy* of the grid. Repeat until no changes occur.
- **Complexities**:
  - Time: `O(k * m * n)` where `k` is the number of minutes (worst‑case `k = m*n`). This degrades to `O((m*n)^2)`.
  - Space: `O(m * n)` for the copy grid.
- **Why it works**: Directly follows the problem statement, but far from optimal.

### 2️⃣ Better (Level‑Order BFS with Queue Size)
- **Idea**: Treat every rotten orange as a source in a BFS. Process the queue level‑by‑level; each level corresponds to one minute. Keep a counter of fresh oranges to stop early.
- **Complexities**:
  - Time: `O(m * n)` – each cell is visited at most once.
  - Space: `O(m * n)` for the queue in the worst case.
- **Improvement**: No need to copy the grid each minute; we mutate in‑place and stop as soon as all fresh oranges are rotten.

### 3️⃣ Optimal (BFS with Timestamp)
- **Idea**: Store the *time* each orange becomes rotten inside the queue (`(row, col, minute)`). The maximum timestamp encountered is the answer. This removes the need for a separate `minutes` counter and level‑size bookkeeping.
- **Complexities**:
  - Time: `O(m * n)` – identical to the previous BFS.
  - Space: `O(m * n)` – queue holds at most all cells.
- **Why it’s considered optimal**: It is the cleanest, most expressive BFS; it directly yields the answer without extra loops.

## Transitioning in an Interview
1. **Start with the brute‑force scan** – Show you understand the problem mechanics.
2. **Identify the inefficiency** – Mention the repeated full‑grid scans and the hidden `k` factor.
3. **Introduce BFS** – Explain that the spread is exactly a multi‑source shortest‑path problem on an unweighted grid.
4. **Refine to the timestamp version** – Point out that storing the minute with each node eliminates the need for a separate level loop, making the code shorter and less error‑prone.
5. **Discuss edge‑case handling** – Fresh‑orange counter, empty grid, all rotten, etc.

## Edge Cases Interviewers Love
| Situation | Expected Behaviour |
|-----------|--------------------|
| No oranges (`grid` contains only `0`) | Return `0` (nothing to rot) |
| All oranges already rotten | Return `0` |
| Fresh oranges isolated by empty cells | Return `-1` |
| Large grid with a single rotten orange in a corner | Verify algorithm runs in `O(m*n)` not `O((m*n)^2)` |
| Multiple rotten sources – they should spread **simultaneously** | BFS naturally handles this |

## Mock Interview Follow‑up Q&As
**Q1:** *Can we solve this without extra space?*  
**A:** We still need a queue for BFS, which is `O(m*n)` in the worst case. In‑place marking (changing `1` to `2`) avoids a separate visited matrix, but the queue is unavoidable for a true multi‑source spread.

**Q2:** *What if the grid is huge and doesn’t fit in memory?*  
**A:** We could process it row‑by‑row using a sliding window and a deque to store frontier cells, but that’s beyond typical interview constraints.

**Q3:** *How would you modify the solution to return the final grid state?*  
**A:** After BFS finishes, the `grid` already reflects the final state (all reachable fresh oranges turned to `2`). Just return it or copy it as needed.

**Q4:** *Is there a way to parallelise the spread?*  
**A:** Yes – each BFS level can be processed in parallel because cells in the same level are independent. In practice, the overhead outweighs benefits for interview‑scale inputs.

---
*Happy coding!*
