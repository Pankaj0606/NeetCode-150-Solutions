# Course Schedule II

## Problem Statement
You are given `numCourses` labeled from `0` to `numCourses-1` and an array `prerequisites` where `prerequisites[i] = [a, b]` indicates that you must take course `b` before course `a`.  
Return **any** ordering of courses you can finish all courses. If it is impossible, return an empty array.

## Core Challenges
* Detect a cycle in a directed graph.
* Produce a linear ordering (topological sort) when no cycle exists.
* Handle large inputs efficiently (up to 10⁵ courses / edges).

## Approaches

### 1️⃣ Brute‑Force (Backtracking over all permutations)
*Generate every possible ordering and test if it satisfies all prerequisites.*

**Time Complexity:** `O(N! * E)` – factorial due to permutation generation.  
**Space Complexity:** `O(N + E)` for adjacency list and recursion stack.

### 2️⃣ DFS‑Based Topological Sort
*Depth‑first search with three‑color marking to detect cycles and build order in post‑order.*

**Time Complexity:** `O(N + E)` – each vertex/edge visited once.  
**Space Complexity:** `O(N + E)` for adjacency list + recursion stack.

### 3️⃣ Kahn’s Algorithm (BFS + Indegree)
*Iteratively remove nodes with indegree 0, building the order greedily.*

**Time Complexity:** `O(N + E)` – linear.  
**Space Complexity:** `O(N + E)`.

## Interview Narrative: From Brute‑Force to Optimal
1. **Start with the obvious:** “Try every ordering.” Show the backtracking code – it demonstrates understanding of the problem definition.
2. **Identify the bottleneck:** factorial blow‑up; we need to avoid enumerating all permutations.
3. **Leverage graph properties:** The problem is a classic *topological sort*. Introduce DFS with cycle detection – still linear but uses recursion.
4. **Push further:** Explain that DFS needs recursion stack and can be harder to reason about for cycle detection in an interview. Offer Kahn’s algorithm, which uses a queue and indegrees – often the interviewer's favourite because it’s iterative and easy to explain.

## Edge Cases Interviewers Love
| Edge case | Why it matters |
|-----------|----------------|
| `numCourses = 1, prerequisites = []` | Trivial single node. |
| Multiple independent chains | Ensures algorithm doesn’t assume a single path. |
| Large cycle (e.g., 0→1→2→…→0) | Must correctly return empty array. |
| Duplicate prerequisite pairs | Should not break indegree counting. |
| Disconnected graph with a cycle in one component | Overall result must be empty. |

## Mock Interview Follow‑up Q&A

**Q1:** *Can we return any valid order?*  
**A:** Yes. Topological sort is not unique; any order that respects all edges is acceptable.

**Q2:** *What if the graph is huge and recursion depth exceeds the stack?*  
**A:** Switch to Kahn’s BFS approach which is iterative and uses O(N) explicit queue space.

**Q3:** *How would you modify the solution to also output whether a cycle exists?*  
**A:** Both DFS and Kahn naturally detect a cycle – DFS returns false on back‑edge, Kahn checks if the resulting order size < N.

**Q4:** *Can we solve it with a priority queue to get the lexicographically smallest order?*  
**A:** Yes. Replace the normal queue in Kahn’s algorithm with a min‑heap (priority queue) to always pick the smallest available course number.

---

**Bottom line:** Master the three approaches, be ready to discuss their trade‑offs, and articulate the transition from an exponential brute‑force idea to the optimal linear‑time topological sort.
