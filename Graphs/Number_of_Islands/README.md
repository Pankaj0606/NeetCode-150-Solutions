# Number of Islands – Interview Guide

## Problem Statement
Given a 2D grid of `'1'`s (land) and `'0'`s (water), count the number of **distinct islands**. An island is formed by connecting adjacent lands horizontally or vertically. The grid edges are surrounded by water.

### Core Challenges
1. **Visiting each land exactly once** – avoid double‑counting.
2. **Handling recursion depth** – deep recursive DFS can overflow the call stack on large inputs.
3. **Choosing the right data structure** – trade‑offs between simplicity (DFS/BFS) and optimality (Union‑Find).

---

## Approaches
### 1️⃣ Brute‑Force (Recursive DFS – modifies the input)
```cpp
int rows = grid.size();
int cols = grid[0].size();
int count = 0;
for each cell (i,j):
    if grid[i][j] == '1':
        ++count;
        dfs(i,j)   // flood‑fill, turning visited '1' into '0'
```
*Time*: **O(R·C)** – each cell visited once.
*Space*: **O(R·C)** recursion stack in the worst case (all land).

### 2️⃣ Better (Iterative BFS – avoids recursion limits)
```cpp
queue<pair<int,int>> q;
for each cell (i,j):
    if grid[i][j] == '1':
        ++count;
        push (i,j) into q and mark as '0'
        while q not empty:
            pop cell, push its 4 neighbours that are '1' and mark them '0'
```
*Time*: **O(R·C)** – same as DFS.
*Space*: **O(min(R·C, perimeter))** – queue holds at most the frontier of the current island.

### 3️⃣ Optimal (Union‑Find / Disjoint Set Union)
1. Treat every `'1'` cell as a node.
2. Union it with its upper and left neighbours if they are also `'1'`.
3. After processing the whole grid, the number of distinct roots equals the number of islands.
*Time*: **O(R·C·α(N))** ≈ **O(R·C)** (α is inverse Ackermann, practically constant).
*Space*: **O(R·C)** for the parent & rank arrays.

---

## From Brute‑Force to Optimal – How to Explain in an Interview
1. **Start with the obvious** – “I would scan the grid and run a flood‑fill (DFS/BFS) each time I hit a `'1'`.” Mention visited marking and complexity.
2. **Identify pain points** – recursion depth for huge grids, and the fact that we repeatedly allocate a stack/queue for each island.
3. **Introduce a global data structure** – “If we could keep a global connectivity structure, we would only need one pass.” Lead into Union‑Find, explaining `find`/`union` operations and path compression.
4. **Compare** – both approaches are linear, but Union‑Find gives a **single‑pass** solution with deterministic memory usage and no recursion/queue overhead.
5. **Conclude** – “In practice, DFS/BFS is perfectly fine, but Union‑Find showcases deeper algorithmic thinking and scales better for follow‑up variants (e.g., dynamic addition of land).”

---

## Edge Cases Interviewers Love
| Edge case | Why it matters |
|-----------|----------------|
| Empty grid (`[]`) | Should return 0 without errors. |
| Single row or single column | Guarantees you handle 1‑D adjacency correctly. |
| All water (`'0'` only) | Result is 0; ensures you don’t count false islands. |
| All land (`'1'` only) | Result is 1; tests recursion/stack depth. |
| Checkerboard pattern | Maximum number of islands (`⌈R·C/2⌉`). |
| Very large grid (10⁴×10⁴) | Checks for O(R·C) memory & stack safety. |

---

## Mock Interview Follow‑up Q&A
**Q1.** *Can we solve the problem without modifying the input grid?*  
**A:** Yes. Use a separate `visited` boolean matrix (or a `HashSet` of coordinates) instead of flipping `'1'` to `'0'`. The time/space complexities stay the same, but we preserve the original grid.

**Q2.** *How would you adapt the solution if diagonal connections also formed an island?*  
**A:** Extend the neighbor list to include the four diagonal directions (total 8 neighbours). The rest of the algorithm (DFS/BFS/Union‑Find) remains unchanged.

**Q3.** *What if lands can be added dynamically after the initial count?*  
**A:** Union‑Find shines here. Each new land cell is a new node; we union it with existing adjacent lands and update the island count in O(α(N)).

**Q4.** *Is there a way to parallelise the counting?*  
**A:** The grid can be partitioned into blocks, each processed independently with DFS/BFS, then a second pass merges islands that cross block boundaries using Union‑Find or a concurrent label‑equivalence algorithm.

---

**Happy coding!**
