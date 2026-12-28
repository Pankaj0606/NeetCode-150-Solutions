#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        if (heights.empty() || heights[0].empty()) return {};
        int m = heights.size(), n = heights[0].size();
        vector<vector<int>> ans;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                vector<vector<bool>> vis(m, vector<bool>(n, false));
                bool pac = dfs(heights, i, j, vis, true);
                fill(vis.begin(), vis.end(), vector<bool>(n, false));
                bool atl = dfs(heights, i, j, vis, false);
                if (pac && atl) ans.push_back({i, j});
            }
        }
        return ans;
    }
private:
    const vector<int> dirs = {0, 1, 0, -1, 0};
    bool dfs(const vector<vector<int>>& h, int x, int y,
             vector<vector<bool>>& vis, bool pacific) {
        int m = h.size(), n = h[0].size();
        if (pacific && (x == 0 || y == 0)) return true;
        if (!pacific && (x == m - 1 || y == n - 1)) return true;
        vis[x][y] = true;
        for (int k = 0; k < 4; ++k) {
            int nx = x + dirs[k];
            int ny = y + dirs[k + 1];
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            if (vis[nx][ny]) continue;
            if (h[nx][ny] > h[x][y]) continue; // can only flow downhill or equal
            if (dfs(h, nx, ny, vis, pacific)) return true;
        }
        return false;
    }
};
