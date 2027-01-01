#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (auto& p : prerequisites) adj[p[1]].push_back(p[0]);
        vector<int> state(numCourses, 0); // 0=unvisited,1=visiting,2=visited
        vector<int> order;
        function<bool(int)> dfs = [&](int u) {
            if (state[u] == 1) return false; // cycle
            if (state[u] == 2) return true;  // already processed
            state[u] = 1;
            for (int v : adj[u]) {
                if (!dfs(v)) return false;
            }
            state[u] = 2;
            order.push_back(u);
            return true;
        };
        for (int i = 0; i < numCourses; ++i) {
            if (state[i] == 0) {
                if (!dfs(i)) return {};
            }
        }
        reverse(order.begin(), order.end());
        return order;
    }
};
