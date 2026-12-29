# Surrounded Regions (LeetCode 130)

## Problem Statement & Core Challenges

Given an `m x n` board containing `'X'` and `'O'`, capture all regions surrounded by `'X'`. A region is captured by flipping all `'O'`s into `'X'`s **only** if it is completely surrounded by `'X'` on all four sides. `'O'`s that are on the border, or connected to an `'O'` on the border, must **not** be flipped.

**Core challenges**:
1. Distinguish between `'O'`s that are *safe* (connected to the border) and those that are *capturable*.
2. Do it efficiently – the board can be up to `200 x 200` (LeetCode limits), so an `O(n*m)` solution is expected.
3. Manage space: interviewers often ask for an in‑place solution with `O(1)` extra memory (excluding recursion stack).

---

## Approaches

### 1️⃣ Brute‑Force (DFS per component)
**Idea** – For every `'O'` that hasn't been visited, run a DFS/BFS to collect its whole region. While traversing, record whether any cell touches the border. After the search finishes, flip the region to `'X'` if it never touched the border.

**Complexities**
- **Time**: `O((n*m) * (size of region))` → worst‑case `O((n*m)^2)` when each DFS scans the whole board repeatedly.
- **Space**: `O(n*m)` for the visited matrix + recursion/queue stack.

**Why it’s a brute‑force** – We repeat a full flood‑fill for every component, leading to massive redundant work.

---

### 2️⃣ Better / Intermediate Optimization (Border‑first Flood Fill)
**Idea** – Any `'O'` that can **escape** must be connected to the border. Start a DFS/BFS from **all border `'O'` cells**, marking them as *safe* (e.g., change to `'E'`). After this pass, every remaining `'O'` is guaranteed to be surrounded, so flip them to `'X'`. Finally, turn the temporary `'E'` back to `'O'`.

**Complexities**
- **Time**: `O(n*m)` – each cell is visited at most once.
- **Space**: `O(n*m)` for the visited/queue structure (can be reduced to `O(1)` by modifying the board in‑place).

**Interview transition** – Explain that instead of checking each region individually, we *reverse* the problem: mark the safe region first, then flip the rest. This eliminates repeated traversals.

---

### 3️⃣ Best / Optimal Approach (Union‑Find / DSU with Virtual Border Node)
**Idea** – Treat each cell as a node in a Disjoint Set Union. Add a **virtual node** representing the border. Union every `'O'` with its adjacent `'O'`s. Additionally, union any border `'O'` with the virtual node. After building the DSU, a cell `'O'` is safe iff it shares a set with the virtual node. Iterate the board once more to flip unsafe `'O'`s to `'X'`.

**Complexities**
- **Time**: `O(n*m * α(n*m))` ≈ `O(n*m)` (α is inverse Ackermann, practically constant).
- **Space**: `O(n*m)` for the parent/rank arrays. This is optimal in time, but not *in‑place*.

**Why this is considered optimal** – It achieves linear time with a clean abstraction and avoids recursion depth limits. If the interview asks for *O(1) extra space*, the border‑first flood‑fill (Approach 2) satisfies that requirement.

---

## How to Explain the Transition During an Interview
1. **Start with the naive view** – “For each `'O'` we could explore its region and decide whether to flip.” Highlight the repeated work.
2. **Identify the invariant** – “Only `'O'`s that can reach the border are safe.”
3. **Flip the perspective** – “Instead of checking every region, let’s *mark* the safe ones first.”
4. **Show the border‑first flood‑fill** – Walk through a quick example, emphasizing that each cell is visited once.
5. **Optional: DSU** – If the interviewer likes data‑structure depth, propose Union‑Find as a clean way to group cells and query safety in near‑constant time.
6. **Discuss trade‑offs** – In‑place vs. extra‑space, recursion depth, and constant‑factor overhead.

---

## Edge Cases Interviewers Love to Test
| Edge case | Why it matters |
|-----------|----------------|
| Empty board (`[]`) | Should return without error. |
| Single row or single column | Border cells are the whole board – nothing should be flipped. |
| All `'X'`s | No work needed; algorithm must handle gracefully. |
| All `'O'`s | Entire board is safe; nothing flips. |
| Checkerboard pattern | No region is fully surrounded; ensures algorithm doesn’t mistakenly flip isolated `'O'`s. |
| Large board with a tiny surrounded island | Tests that the algorithm correctly isolates a deep region. |

---

## Mock Interview Follow‑up Q&As
1. **Q:** *Can we solve this without extra memory at all?*  
   **A:** Yes. The border‑first flood‑fill can be done **in‑place** by temporarily marking safe cells with a different character (e.g., `'E'`). After the first pass we flip remaining `'O'` to `'X'` and turn `'E'` back to `'O'`. This uses only the recursion/stack space.

2. **Q:** *What if the board is huge and recursion depth may overflow?*  
   **A:** Replace recursive DFS with an explicit stack or BFS queue (iterative). This guarantees `O(n*m)` space in the worst case, which is safe for the given constraints.

3. **Q:** *How would you adapt the solution for a 3‑D version of the problem?*  
   **A:** The same principle applies – treat each cell as a node in a 3‑D grid. Perform a flood‑fill from all border `'O'` cells (now faces of the 3‑D cube) and mark safe cells. The time remains `O(N)` where `N` is the total number of voxels.

4. **Q:** *Why is Union‑Find not considered “in‑place” even though it’s linear time?*  
   **A:** Union‑Find requires auxiliary arrays (`parent`, `rank`) proportional to the number of cells, i.e., `O(n*m)` extra space. In‑place solutions modify the input board directly and only use a constant amount of extra memory.

---

## Summary
- **Brute‑Force** – Simple but quadratic time.
- **Border‑first Flood‑Fill** – Linear time, `O(1)` extra space (in‑place). Preferred in most interviews.
- **Union‑Find** – Linear time with a clean DSU abstraction, but `O(n*m)` extra space.

Pick the approach that matches the interview’s constraints and be ready to discuss trade‑offs!

---

---

**Happy coding!**
