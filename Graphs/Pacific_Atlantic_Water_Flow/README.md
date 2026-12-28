# Pacific Atlantic Water Flow

## Problem Statement
Given an `m x n` matrix of non‑negative integers representing the height of each cell, the **Pacific ocean** touches the left and top edges of the matrix and the **Atlantic ocean** touches the right and bottom edges. Water can flow from a cell to any of its four neighboring cells **only if** the neighbor's height is **less than or equal** to the current cell's height.

Return **all coordinates** `(i, j)` from which water can flow to **both** the Pacific and Atlantic oceans.

### Core Challenges
1. **Bidirectional reachability** – we need to know if a cell can reach *both* oceans, not just one.
2. **Avoiding exponential blow‑up** – naïve per‑cell searches lead to `O(m*n*(m+n))` which is too slow for the typical LeetCode constraints (`m, n ≤ 200`).
3. **Handling edge cells** – cells on the borders are trivially reachable to the adjacent ocean.
4. **Correctly propagating the “non‑increasing” flow rule** while traversing the grid.

---

## Approaches
### 1️⃣ Brute‑Force (DFS from every cell) – **O(m·n·(m+n))** time, **O(m·n)** space per DFS
For each cell we run two separate depth‑first searches:
* **Can it reach the Pacific?** – stop when we hit the top row or left column.
* **Can it reach the Atlantic?** – stop when we hit the bottom row or right column.
If both succeed we add the cell to the answer.

**Why it works:** The DFS explores every possible downhill path from the start cell, guaranteeing correctness.

**Drawbacks:** Re‑explores the same sub‑paths many times → exponential‑ish runtime.

---

### 2️⃣ Intermediate (Memoized DFS) – **O(m·n)** average time, **O(m·n)** extra space
We still start a DFS from each cell, but we **cache** the result of “can reach Pacific?” and “can reach Atlantic?” for every visited cell.
* Two `int` memo tables (`0 = unknown, 1 = reachable, -1 = not reachable`).
* When a DFS visits a neighbor whose result is already known, we reuse it instead of recursing.

**Why it’s better:** Each cell’s reachability is computed at most once per ocean, turning the worst‑case into linear time.

**Still not optimal:** We perform two full passes (one per ocean) and maintain two memo tables, which is a bit heavier than the pure reverse‑BFS solution.

---

### 3️⃣ Optimal (Reverse BFS/DFS from oceans) – **O(m·n)** time, **O(m·n)** space
Instead of asking *"Can this cell reach the ocean?"* we ask the opposite:
* **Start from all Pacific border cells** and flood‑fill **inward** to cells that are **higher or equal** (water could have come from those cells).
* Do the same from all Atlantic border cells.
* The intersection of the two visited sets are exactly the cells that can flow to **both** oceans.

Both BFS and DFS work; BFS is usually preferred for its iterative nature.

**Why it’s optimal:** Each cell is visited at most twice (once per ocean) and no redundant work is performed.

---

## Explaining the Transition in an Interview
1. **Start with the brute‑force** to show you understand the problem definition.
2. **Identify the repeated work** – many DFS traversals explore the same downhill corridors.
3. **Propose memoization** as a natural first optimisation (still DFS‑centric).
4. **Introduce the reverse‑flow insight** – water flows *downhill*, so if we start from the oceans and move *uphill* we automatically capture all cells that could have sent water there.
5. **Conclude with the reverse‑BFS solution**, highlighting linear complexity and clean implementation.

---

## Edge Cases Interviewers Love
| Edge case | Why it matters |
|-----------|----------------|
| `1 x 1` matrix | Both oceans touch the same cell – answer should be `[[0,0]]`. |
| All heights equal | Every cell can flow both ways – answer size = `m*n`. |
| Strictly decreasing rows/columns | Only border cells can reach the opposite ocean. |
| Large plateau surrounded by higher mountains | Only the plateau cells are reachable from both oceans. |
| Non‑square matrix (e.g., 1 × N or M × 1) | Guarantees handling of single‑row/column logic. |

---

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve this with Union‑Find?*  
**A:** Yes. Treat each cell as a node, union it with neighbors that are **higher or equal**. After building two DSUs (one seeded with Pacific borders, one with Atlantic borders) the intersection of the two sets gives the answer. Complexity remains `O(m·n·α)`, but the constant factor is higher than the BFS solution.

**Q2:** *What if the flow rule was “strictly lower” instead of “lower or equal”?*  
**A:** The same reverse‑BFS idea works; we just change the condition to `neighborHeight >= currentHeight` when expanding from the oceans.

**Q3:** *How would you parallelise the solution?*  
**A:** The two ocean BFS traversals are independent – they can run on separate threads or processes. The final intersection is a simple linear scan.

**Q4:** *What is the space complexity if we use recursion for DFS on a 200 × 200 grid?*  
**A:** The recursion depth could be up to `m·n` in the worst case, risking a stack overflow. Iterative BFS/DFS avoids this risk.

---

## Summary
* **Brute‑Force:** Easy to write, exponential‑ish runtime.
* **Memoized DFS:** Linear time on average, still DFS‑centric.
* **Reverse BFS/DFS (optimal):** Linear time, clean, and interview‑friendly.

Use the optimal approach in production; discuss the other two to demonstrate problem‑solving depth during an interview.
