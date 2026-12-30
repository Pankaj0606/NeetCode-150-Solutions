# Course Schedule (LeetCode 207)

## Problem Statement
Given `numCourses` labeled from `0` to `numCourses-1` and an array `prerequisites` where each element is a pair `[a, b]` meaning you must take course `b` before `a`, determine if it is possible to finish all courses.

**Input**
- `int numCourses`
- `vector<vector<int>> prerequisites` (C++) / `int[][] prerequisites` (Java)

**Output**
- `true` if you can finish all courses, otherwise `false`.

## Core Challenges
1. Detect a cycle in a directed graph.
2. Choose a representation that allows efficient traversal (adjacency list).
3. Balance time/space trade‑offs for large `numCourses` (up to 10⁵).

## Approaches
### 1️⃣ Brute‑Force DFS (No memoization)
For every course we start a fresh DFS and keep a local `visiting` set to detect a back‑edge. If any DFS finds a cycle we return `false`.

**Complexities**
- **Time:** O(N·(N+E)) – each DFS may traverse the whole graph again.
- **Space:** O(N+E) for the adjacency list + O(N) recursion stack per call.

### 2️⃣ Improved DFS with Global Visited & Recursion Stack
We keep two boolean arrays:
- `visited[i]` – node `i` has been fully processed (no cycles downstream).
- `onPath[i]` – node `i` is on the current recursion stack.
When we encounter a node already on the stack we found a cycle. Once a node finishes we mark it `visited` so future traversals skip it.

**Complexities**
- **Time:** O(N+E) – each edge examined once.
- **Space:** O(N+E) adjacency + O(N) for the two helper arrays + recursion stack.

### 3️⃣ Optimal Kahn’s BFS (Topological Sort)
Compute indegrees for every node. Push all nodes with indegree `0` into a queue. Repeatedly pop, decrement indegrees of neighbours, and push newly‑zero indegree nodes. If we process exactly `numCourses` nodes the graph is acyclic.

**Complexities**
- **Time:** O(N+E)
- **Space:** O(N+E) adjacency + O(N) indegree array + queue.

## Interview Narrative – From Brute‑Force to Optimal
1. **Start with the obvious:** “We have a directed graph, so we need to detect a cycle. The simplest way is to run DFS from every node.”
2. **Identify the inefficiency:** “Running a fresh DFS for each node repeats work. We can remember nodes that are already known to be safe.”
3. **Introduce memoisation / visited flags:** “A global `visited` array plus a recursion‑stack marker cuts the runtime to linear.”
4. **Show deeper insight:** “If we only need a yes/no answer, we don’t even need recursion. A topological sort (Kahn’s algorithm) gives the answer in one pass and avoids recursion depth limits.”
5. **Conclude with trade‑offs:** “DFS is easy to code and works for most constraints, but Kahn’s algorithm is the most robust for very large graphs or when recursion depth is a concern.”

## Edge Cases Interviewers Love
| Edge case | Why it matters |
|-----------|----------------|
| `numCourses = 0` | Empty graph – should return `true`.
| Duplicate prerequisite pairs | Should not affect correctness; ensure adjacency list can handle duplicates.
| Self‑dependency `[i,i]` | Immediate cycle – must be caught.
| Disconnected components | Cycle may exist in a sub‑graph only.
| Very deep chain (e.g., 0→1→2→…→N‑1) | Tests recursion depth; Kahn’s algorithm avoids stack overflow.

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve this with Union‑Find?*  
**A:** Union‑Find works for undirected cycles but not for directed ones, so it’s not suitable here.

**Q2:** *What if we need the actual order of courses?*  
**A:** Kahn’s algorithm naturally yields a topological ordering; just record the pop sequence.

**Q3:** *How would you handle extremely large inputs that don’t fit in memory?*  
**A:** Use a streaming approach – store only outgoing edges for nodes that appear in prerequisites, treat missing nodes as isolated with indegree 0.

**Q4:** *What is the impact of using recursion vs. an explicit stack?*  
**A:** Recursion is concise but limited by call‑stack size; an explicit stack (iterative DFS) removes that limitation and is safer for deep graphs.

---
*Prepared for a FAANG interview – you now have three solid solutions, complexity intuition, and a story to impress the interviewer.*

---
