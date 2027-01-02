#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        if (n == 0) return false;
        if ((int)edges.size() != n - 1) return false; // quick reject
        // Build adjacency matrix
        vector<vector<int>> adj(n, vector<int>(n, 0));
        for (auto &e : edges) {
            int u = e[0], v = e[1];
            adj[u][v] = adj[v][u] = 1;
        }
        vector<int> visited(n, 0);
        function<bool(int,int)> dfs = [&](int node, int parent) -> bool {
            visited[node] = 1;
            for (int nei = 0; nei < n; ++nei) {
                if (!adj[node][nei]) continue;
                if (!visited[nei]) {
                    if (!dfs(nei, node)) return false;
                } else if (nei != parent) {
                    // visited neighbor that is not the parent -> cycle
                    return false;
                }
            }
            return true;
        };
        if (!dfs(0, -1)) return false;
        // ensure connectivity
        for (int i = 0; i < n; ++i) if (!visited[i]) return false;
        return true;
    }
};
