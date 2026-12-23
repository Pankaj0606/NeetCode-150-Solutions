# Max Area of Island

## Problem Statement
Given a 2D grid of `0`s (water) and `1`s (land), an *island* is a group of `1`s connected **4-directionally** (up, down, left, right). The **area** of an island is the number of cells with value `1` in it. Return the maximum area of an island in the grid. If there is no island, return `0`.

### Core Challenges
1. **Traversal** – We must explore all connected land cells efficiently.
2. **Visited Management** – Avoid revisiting cells, otherwise we double‑count or get infinite recursion.
3. **Space vs. Time Trade‑offs** – Keeping a separate `visited` matrix is easy but uses extra memory; modifying the input grid saves space but is destructive.

---

## Approaches
### 1️⃣ Brute‑Force (C++ / Java)
*For every land cell we start a fresh DFS/BFS that uses a **local** visited structure.*
- **Time:** `O((mn)^2)` in the worst case because each DFS can scan the whole grid and we start one from every `1`.
- **Space:** `O(mn)` for the temporary visited matrix per start cell (plus recursion stack).
- **When to use:** Demonstrates the naïve idea and is a good stepping stone in an interview.

### 2️⃣ Better / Intermediate (C++ / Java)
*Use a **global** visited matrix and run a single DFS/BFS per island.*
- **Time:** `O(mn)` – each cell is processed at most once.
- **Space:** `O(mn)` for the visited matrix (or `O(mn)` recursion stack).
- **Why it’s better:** Eliminates repeated work while still keeping the original grid intact.

### 3️⃣ Optimal (C++ / Java)
*Mutate the input grid in‑place (set visited land to `0`). No extra visited structure needed.*
- **Time:** `O(mn)` – same as the better approach.
- **Space:** `O(1)` extra (ignoring recursion stack). If recursion depth is a concern, replace DFS with an explicit stack/queue.
- **Interview tip:** Mention that LeetCode allows mutating the input; if not, fall back to the global visited version.

---

## Transition Narrative (Brute → Optimal)
1. **Start with the obvious:** “For each `1` I can run a flood‑fill to count its island.”
2. **Spot the inefficiency:** “I’m re‑exploring the same cells many times.”
3. **Introduce a visited set:** “If I remember which cells I already counted, I only start a flood‑fill from *unvisited* land.”
4. **Further optimisation:** “Do I really need a separate visited matrix? I can mark visited cells directly in the grid (e.g., turn `1` into `0`). This saves space.”
5. **Edge‑case handling:** “Make sure to restore the grid if the caller expects it unchanged, or clarify that the problem permits mutation.”

---

## Edge Cases Interviewers Love
| Edge case | Why it matters |
|-----------|----------------|
| Empty grid (`[]`) | Should return `0` without errors. |
| All water (`0`s) | Guarantees the algorithm returns `0`. |
| All land (`1`s) | Tests recursion depth / stack overflow handling. |
| Single row or column | Confirms 4‑directional logic works on thin grids. |
| Large grid (e.g., 300×300) | Checks time‑complexity guarantees. |

---

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve this without recursion?*  
**A:** Yes, replace DFS with an explicit stack or a BFS queue. This avoids stack‑overflow on very large islands.

**Q2:** *What if diagonal connections also count?*  
**A:** Extend the direction vectors to include the four diagonals (total 8 neighbours) and the rest of the algorithm stays unchanged.

**Q3:** *How would you parallelise the solution?*  
**A:** Partition the grid into blocks, run island‑counting in each block concurrently, then merge islands that touch block borders using a Union‑Find structure.

**Q4:** *If the grid is immutable, how do you achieve O(1) extra space?*  
**A:** Use a global `visited` boolean matrix (O(mn) space) – that’s the best we can do without mutating the input.

---

## Code Implementations
Below are ready‑to‑submit snippets for **C++** and **Java** covering all three approaches.
