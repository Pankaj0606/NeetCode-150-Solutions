#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool dfs(int node, const vector<vector<int>>& adj, vector<int>& visited, vector<int>& onPath) {
        if (onPath[node]) return false;          // back‑edge -> cycle
        if (visited[node]) return true;          // already safe
        onPath[node] = 1;
        for (int nei : adj[node]) {
            if (!dfs(nei, adj, visited, onPath)) return false;
        }
        onPath[node] = 0;
        visited[node] = 1;                      // mark as safe
        return true;
    }

    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (auto& p : prerequisites) adj[p[1]].push_back(p[0]);
        vector<int> visited(numCourses, 0), onPath(numCourses, 0);
        for (int i = 0; i < numCourses; ++i) {
            if (!dfs(i, adj, visited, onPath)) return false;
        }
        return true;
    }
};
