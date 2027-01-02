# Graph Valid Tree

## Problem Statement
Given `n` nodes labeled from `0` to `n-1` and a list of undirected edges, determine if these edges form a **valid tree**. A graph is a valid tree if it is **connected** (there is a path between any two nodes) and **acyclic** (contains no cycles).

```
Input:  n = 5, edges = [[0,1],[0,2],[0,3],[1,4]]
Output: true
```

## Core Challenges
1. **Detecting cycles** in an undirected graph.
2. **Ensuring connectivity** – every node must be reachable from any other node.
3. Handling edge‑cases such as `n == 0`, duplicate edges, or self‑loops.

## Approaches
### 1️⃣ Brute‑Force (Adjacency Matrix + DFS)
- Build an `n x n` adjacency matrix.
- Run a DFS from node `0`, tracking the parent to detect back‑edges (cycles).
- After DFS, verify that every node was visited (connectivity).
- **Time Complexity:** `O(n²)` – scanning the whole matrix for each DFS step.
- **Space Complexity:** `O(n²)` for the matrix + `O(n)` recursion stack.

### 2️⃣ Better (Adjacency List + BFS/DFS)
- Use an adjacency list (`vector<vector<int>>` / `List<List<Integer>>`).
- Perform a standard DFS/BFS from node `0` while keeping a `visited` set and a `parent` reference to detect cycles.
- After traversal, ensure all nodes are visited.
- **Time Complexity:** `O(n + m)` where `m = edges.size()`.
- **Space Complexity:** `O(n + m)` for the adjacency list and visited array.

### 3️⃣ Optimal (Union‑Find / Disjoint Set Union)
- **Key Insight:** A tree with `n` nodes must have exactly `n‑1` edges. Any extra edge creates a cycle.
- Iterate over edges and union the two endpoints.
- If two vertices are already in the same set, a cycle exists → return `false`.
- After processing all edges, if we never detected a cycle and the edge count is `n‑1`, the graph is a tree.
- **Time Complexity:** `O(n α(n))` ≈ `O(n)` (α is the inverse Ackermann function).
- **Space Complexity:** `O(n)` for the parent & rank arrays.

## Transitioning in an Interview
1. **Start with the definition** – “tree = connected + acyclic”.
2. **Brute‑Force** shows you understand both properties (DFS + visited check). Mention its `O(n²)` cost due to the matrix.
3. **Improve to adjacency list** – reduces time to linear in edges, still uses DFS/BFS.
4. **Introduce Union‑Find** – explains why edge count `n‑1` is a quick early‑exit and how DSU gives near‑constant time unions/finds.
5. **Discuss trade‑offs** – DSU is optimal for large, dense graphs; adjacency list is simpler to code and easier to explain.

## Edge Cases Interviewers Love
| Edge case | Why it matters | Expected handling |
|-----------|----------------|-------------------|
| `n == 0` | Empty graph – by definition not a tree. | Return `false` (or `true` if the platform defines an empty tree as valid; clarify). |
| Duplicate edges | May falsely create a cycle detection. | DSU will catch it because the two vertices are already connected. |
| Self‑loop `[i,i]` | Immediate cycle. | Detect during iteration and return `false`. |
| Disconnected components (e.g., `edges` missing some nodes) | Violates connectivity. | After DFS/BFS ensure all nodes visited; DSU will leave multiple sets. |
| `edges.size() != n-1` | Quick reject – a tree must have exactly `n-1` edges. | Return `false` before any heavy work. |

## Mock Interview Follow‑up Q&As
**Q1:** *Can we solve this without extra space?*  
**A:** Yes. Perform a DFS using the input edge list to build a temporary adjacency list on‑the‑fly, but you still need `O(n + m)` space for the visited array. Truly O(1) extra space isn’t possible because we must track visited nodes.

**Q2:** *What if the graph is directed?*  
**A:** The definition of a tree changes – we’d need to check for a single root, no cycles, and that every node is reachable from the root. The algorithm would shift to a topological sort or indegree check.

**Q3:** *How would you modify the DSU solution to also return the number of connected components?*  
**A:** Keep a counter `components = n`. Each successful union decrements it. After processing all edges, `components` holds the number of disjoint sets.

**Q4:** *Why is the edge‑count check (`edges.size() == n-1`) sufficient for the “connected” property when using DSU?*  
**A:** In an undirected graph, if there are exactly `n-1` edges and no cycles (guaranteed by DSU), the graph must be a tree, which implies connectivity. Any missing connection would force a cycle elsewhere to keep the edge count, which DSU would have caught.

---
*Feel free to copy‑paste the implementations below into LeetCode or your IDE.*
