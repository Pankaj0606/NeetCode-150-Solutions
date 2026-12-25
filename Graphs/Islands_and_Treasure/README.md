# Islands and Treasure

## Problem Statement
You are given a 2D grid of characters where:
- `'L'` represents land.
- `'W'` represents water.
- `'T'` represents a treasure that is located on land.

An **island** is a group of horizontally or vertically adjacent land cells (`'L'` or `'T'`).  The goal is to **return the number of islands that contain at least one treasure**.

### Core Challenges
1. **Identifying islands** – classic *Number of Islands* problem.
2. **Tracking treasure presence** while traversing an island.
3. **Choosing the right data‑structure** to achieve the desired time/space trade‑offs.

---

## Approaches
### 1️⃣ Brute‑Force (DFS/BFS with extra visited matrix)
*Traverse every cell. When an unvisited land/treasure cell is found, start a DFS/BFS to explore the whole island, marking visited cells. While exploring, keep a flag `hasTreasure`. After the traversal finishes, increment the answer if the flag is true.*

**Complexities**
- **Time:** `O(m * n)` – each cell is visited at most once.
- **Space:** `O(m * n)` for the `visited` boolean matrix + recursion/queue stack.

---

### 2️⃣ Better (Union‑Find / Disjoint Set Union)
*Treat every land/treasure cell as a node. Union adjacent land/treasure cells. Additionally, maintain a boolean `hasTreasure` for each root. After all unions, iterate over all roots and count those whose `hasTreasure` flag is true.*

**Complexities**
- **Time:** `O(m * n * α(mn))` where `α` is the inverse Ackermann function (practically constant).
- **Space:** `O(m * n)` for the parent, rank, and treasure‑flag arrays.

---

### 3️⃣ Optimal (In‑place DFS, O(1) extra space)
*Modify the input grid directly to mark visited cells (e.g., change `'L'`/`'T'` to `'W'`). This eliminates the need for a separate visited matrix. The DFS logic is identical to the brute‑force version, but we now reuse the grid for bookkeeping.*

**Complexities**
- **Time:** `O(m * n)` – still linear.
- **Space:** `O(1)` extra (ignoring recursion stack; can be made iterative to achieve true O(1)).

---

## Interview Narrative: From Brute‑Force to Optimal
1. **Start with the obvious** – “Let’s run a flood‑fill from every unvisited land cell.” Explain the visited matrix and the treasure flag.
2. **Identify the bottleneck** – the extra `O(mn)` space for `visited`. Interviewers love to see you think about space optimisation.
3. **Propose Union‑Find** – shows you know alternative graph representations and can still achieve linear time while keeping the code clean.
4. **Push further** – “Can we get rid of the auxiliary structures altogether?” Suggest mutating the input grid, which is safe because the problem does not require preserving the original grid.
5. **Discuss recursion depth** – for very large grids, switch to an explicit stack to keep the call‑stack bounded.

---

## Edge Cases Interviewers Love
| Edge case | Why it matters |
|-----------|----------------|
| Empty grid (`[]`) | Should return `0` without errors. |
| Grid with only water (`'W'`) | No islands → answer `0`. |
| All cells are treasure (`'T'`) | One giant island with treasure → answer `1`. |
| Treasure isolated by water | Each isolated `'T'` forms its own island → count each. |
| Very tall/narrow grid (e.g., 1×N) | Guarantees your algorithm works for non‑square shapes. |
| Large grid (10⁴×10⁴) – recursion depth | Highlights need for iterative DFS/BFS or tail‑recursion safety. |

---

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve the problem without modifying the input grid?*  
**A:** Yes. Use a separate `visited` matrix (brute‑force) or Union‑Find (better). Modifying the grid is only an optimisation when the caller does not need the original data.

**Q2:** *What if diagonal adjacency also counts?*  
**A:** Extend the direction vectors to include the four diagonal moves. All three approaches adapt trivially – just update the neighbor‑checking loop.

**Q3:** *How would you handle multiple queries like “how many islands contain at least *k* treasures?”*  
**A:** During the DFS/Union‑Find, keep a counter of treasures per component. After preprocessing, each query becomes a simple lookup/count over the component‑treasure map.

**Q4:** *What is the worst‑case recursion depth and how can you mitigate it?*  
**A:** In a grid that is a single long snake, recursion depth can be `m*n`. Switch to an explicit stack (iterative DFS) or BFS queue to keep the call‑stack bounded.

---

## Summary
- **Brute‑Force:** Simple flood‑fill with extra visited matrix – easy to code, O(mn) space.
- **Better:** Union‑Find – same linear time, but still O(mn) space; good to demonstrate DSU knowledge.
- **Optimal:** In‑place DFS/BFS – O(mn) time, O(1) extra space, the most interview‑friendly solution when mutating input is allowed.

Feel free to pick the implementation that best matches the constraints you’re given!

---
