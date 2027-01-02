#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        if (n == 0) return false;
        if ((int)edges.size() != n - 1) return false; // edge count condition
        // Build adjacency list
        vector<vector<int>> adj(n);
        for (auto &e : edges) {
            int u = e[0], v = e[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int> visited(n, 0);
        function<bool(int,int)> dfs = [&](int node, int parent) -> bool {
            visited[node] = 1;
            for (int nei : adj[node]) {
                if (!visited[nei]) {
                    if (!dfs(nei, node)) return false;
                } else if (nei != parent) {
                    return false; // found a cycle
                }
            }
            return true;
        };
        if (!dfs(0, -1)) return false;
        // connectivity check
        for (int i = 0; i < n; ++i) if (!visited[i]) return false;
        return true;
    }
};
