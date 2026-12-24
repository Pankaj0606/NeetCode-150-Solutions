# Clone Graph – Interview Guide

## Problem Statement
Given a reference to a node in a **connected undirected graph**, return a deep copy (clone) of the graph. Each node contains an integer `val` and a list of its neighbors.

```
class Node {
    public int val;
    public List<Node> neighbors;
    public Node() { val = 0; neighbors = new ArrayList<>(); }
    public Node(int _val) { val = _val; neighbors = new ArrayList<>(); }
    public Node(int _val, ArrayList<Node> _neighbors) { val = _val; neighbors = _neighbors; }
}
```

The graph may contain cycles and self‑loops. The clone must have **exactly** the same structure but with **new** node objects.

## Core Challenges
1. **Handling cycles** – naive recursion can revisit nodes infinitely.
2. **Preserving node identity** – each original node must map to **one** cloned node.
3. **Choosing traversal order** – DFS, BFS, or a two‑pass approach all work; interviewers love to discuss trade‑offs.
4. **Space vs. time** – we need `O(N + E)` time, but can we reduce auxiliary space?

---

## Approaches
### 1️⃣ Brute‑Force (Recursive DFS)
*Idea*: Recursively clone a node and its neighbors. Use a hash‑map (`original -> clone`) to break cycles.

**C++**
```cpp
class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> mp;
        return dfs(node, mp);
    }
private:
    Node* dfs(Node* node, unordered_map<Node*, Node*>& mp) {
        if (mp.count(node)) return mp[node];
        Node* copy = new Node(node->val);
        mp[node] = copy;
        for (Node* nei : node->neighbors) {
            copy->neighbors.push_back(dfs(nei, mp));
        }
        return copy;
    }
};
```

**Java**
```java
class Solution {
    private Map<Node, Node> visited = new HashMap<>();
    public Node cloneGraph(Node node) {
        if (node == null) return null;
        return dfs(node);
    }
    private Node dfs(Node node) {
        if (visited.containsKey(node)) return visited.get(node);
        Node copy = new Node(node.val);
        visited.put(node, copy);
        for (Node nei : node.neighbors) {
            copy.neighbors.add(dfs(nei));
        }
        return copy;
    }
}
```

**Complexities**
- Time: `O(N + E)` – each node/edge visited once.
- Space: `O(N)` for the map + recursion stack (`O(N)` in worst case).

---

### 2️⃣ Better (Iterative BFS)
*Idea*: Use a queue to traverse level‑by‑level. Clone nodes on‑the‑fly and fill neighbor lists immediately.

**C++**
```cpp
class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> mp;
        queue<Node*> q;
        q.push(node);
        mp[node] = new Node(node->val);
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            for (Node* nei : cur->neighbors) {
                if (!mp.count(nei)) {
                    mp[nei] = new Node(nei->val);
                    q.push(nei);
                }
                mp[cur]->neighbors.push_back(mp[nei]);
            }
        }
        return mp[node];
    }
};
```

**Java**
```java
class Solution {
    public Node cloneGraph(Node node) {
        if (node == null) return null;
        Map<Node, Node> map = new HashMap<>();
        Queue<Node> q = new LinkedList<>();
        q.offer(node);
        map.put(node, new Node(node.val));
        while (!q.isEmpty()) {
            Node cur = q.poll();
            for (Node nei : cur.neighbors) {
                if (!map.containsKey(nei)) {
                    map.put(nei, new Node(nei.val));
                    q.offer(nei);
                }
                map.get(cur).neighbors.add(map.get(nei));
            }
        }
        return map.get(node);
    }
}
```

**Complexities**
- Time: `O(N + E)` – same as DFS.
- Space: `O(N)` for the map + queue (`O(N)` in worst case).

---

### 3️⃣ Optimal (Two‑Pass BFS)
*Idea*: First pass clones **only** the nodes (no neighbor wiring). Second pass iterates over the original nodes and wires the cloned neighbor lists. This separates node creation from edge wiring, making the inner loop a simple `O(1)` lookup and keeping the algorithm easy to reason about.

**C++**
```cpp
class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> mp;
        // First pass – clone nodes
        queue<Node*> q;
        q.push(node);
        mp[node] = new Node(node->val);
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            for (Node* nei : cur->neighbors) {
                if (!mp.count(nei)) {
                    mp[nei] = new Node(nei->val);
                    q.push(nei);
                }
            }
        }
        // Second pass – copy edges
        for (auto& p : mp) {
            Node* orig = p.first;
            Node* copy = p.second;
            for (Node* nei : orig->neighbors) {
                copy->neighbors.push_back(mp[nei]);
            }
        }
        return mp[node];
    }
};
```

**Java**
```java
class Solution {
    public Node cloneGraph(Node node) {
        if (node == null) return null;
        Map<Node, Node> map = new HashMap<>();
        Queue<Node> q = new LinkedList<>();
        q.offer(node);
        map.put(node, new Node(node.val));
        // First pass – clone nodes
        while (!q.isEmpty()) {
            Node cur = q.poll();
            for (Node nei : cur.neighbors) {
                if (!map.containsKey(nei)) {
                    map.put(nei, new Node(nei.val));
                    q.offer(nei);
                }
            }
        }
        // Second pass – copy edges
        for (Node orig : map.keySet()) {
            Node copy = map.get(orig);
            for (Node nei : orig.neighbors) {
                copy.neighbors.add(map.get(nei));
            }
        }
        return map.get(node);
    }
}
```

**Complexities**
- Time: `O(N + E)` – two linear passes.
- Space: `O(N)` – map + queue (first pass) + negligible extra list during second pass.

---

## From Brute‑Force to Optimal – How to Explain in an Interview
1. **Start with the obvious recursive solution** – it shows you understand graph traversal and the need for a visited map.
2. **Identify its drawbacks** – recursion depth can hit stack limits on large graphs; also, mixing node creation and neighbor wiring makes reasoning harder.
3. **Propose an iterative BFS** – eliminates recursion, still `O(N+E)`, but now you can discuss queue size and early detection of visited nodes.
4. **Take it a step further** – separate *node* cloning from *edge* wiring. This clarifies that each original node maps to exactly one clone before any edges are processed, which is a clean way to avoid subtle bugs (e.g., duplicate neighbor entries).
5. **Conclude with optimality** – all three approaches are `O(N+E)` time, but the two‑pass version has the smallest constant factor and is the most interview‑friendly because it cleanly isolates concerns.

---

## Edge Cases Interviewers Love
| Edge case | Why it matters | Expected handling |
|-----------|----------------|-------------------|
| `null` input | Empty graph | Return `null` immediately |
| Single node with no neighbors | Minimal non‑empty graph | Clone node, empty neighbor list |
| Self‑loop (`node.neighbors` contains itself) | Cycle of length 1 | Map must contain the node before recursing/adding neighbor |
| Disconnected components (though problem guarantees connectivity) | Tests if you rely on connectivity | Your BFS/DFS will naturally stop after the component; returning the clone of the start node is still correct |
| Large dense graph (≈`N^2` edges) | Stress test for time/space | Ensure algorithm stays `O(N+E)` and uses hashmap for `O(1)` look‑ups |

---

## Mock Interview Follow‑up Q&As
**Q1:** *Can we solve this without extra space?*  
**A:** Not without breaking the `O(N+E)` time guarantee. We need a way to remember which original node maps to which clone; that requires `O(N)` auxiliary storage (hash map or array indexed by node id).

**Q2:** *What if the node values are not unique?*  
**A:** The algorithm must not rely on `val` as a key. We use the node **reference** (pointer/object) as the map key, which is guaranteed to be unique.

**Q3:** *How would you adapt the solution for a directed graph?*  
**A:** The same code works; we just follow the `neighbors` list as given. The clone will preserve direction because we only copy outgoing edges.

**Q4:** *Can we use Union‑Find here?*  
**A:** Union‑Find is useful for connectivity queries, not for cloning structures. It wouldn't give us the deep‑copy semantics we need.

---

## TL;DR
- Use a hashmap (`original → clone`) to break cycles.
- DFS (recursive) is simple; BFS (iterative) avoids stack overflow.
- Two‑pass BFS cleanly separates node creation from edge wiring and is the most interview‑ready solution.
- All approaches run in `O(N+E)` time and `O(N)` space.
