#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool dfs(int node, const vector<vector<int>>& adj, vector<int>& visiting) {
        if (visiting[node] == 1) return false; // cycle detected
        if (visiting[node] == 2) return true;  // already processed in this run
        visiting[node] = 1; // mark as in current path
        for (int nei : adj[node]) {
            if (!dfs(nei, adj, visiting)) return false;
        }
        visiting[node] = 2; // finished for this start node
        return true;
    }

    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (auto& p : prerequisites) adj[p[1]].push_back(p[0]);
        // Brute‑force: start a fresh DFS from every node
        for (int i = 0; i < numCourses; ++i) {
            vector<int> visiting(numCourses, 0);
            if (!dfs(i, adj, visiting)) return false;
        }
        return true;
    }
};
