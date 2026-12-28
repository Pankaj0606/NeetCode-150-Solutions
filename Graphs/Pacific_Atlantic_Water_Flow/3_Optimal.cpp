#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        if (heights.empty() || heights[0].empty()) return {};
        int m = heights.size(), n = heights[0].size();
        vector<vector<bool>> pac(m, vector<bool>(n, false));
        vector<vector<bool>> atl(m, vector<bool>(n, false));
        queue<pair<int,int>> q;
        // Pacific BFS init
        for (int i = 0; i < m; ++i) {
            q.emplace(i, 0); pac[i][0] = true;
        }
        for (int j = 1; j < n; ++j) {
            q.emplace(0, j); pac[0][j] = true;
        }
        bfs(heights, pac, q);
        // Atlantic BFS init
        while (!q.empty()) q.pop();
        for (int i = 0; i < m; ++i) {
            q.emplace(i, n-1); atl[i][n-1] = true;
        }
        for (int j = 0; j < n-1; ++j) {
            q.emplace(m-1, j); atl[m-1][j] = true;
        }
        bfs(heights, atl, q);
        // Intersection
        vector<vector<int>> ans;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (pac[i][j] && atl[i][j]) ans.push_back({i, j});
            }
        }
        return ans;
    }
private:
    const vector<int> dirs = {0, 1, 0, -1, 0};
    void bfs(const vector<vector<int>>& h, vector<vector<bool>>& visited,
             queue<pair<int,int>>& q) {
        int m = h.size(), n = h[0].size();
        while (!q.empty()) {
            auto [x, y] = q.front(); q.pop();
            for (int k = 0; k < 4; ++k) {
                int nx = x + dirs[k];
                int ny = y + dirs[k+1];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                if (visited[nx][ny]) continue;
                if (h[nx][ny] < h[x][y]) continue; // can only move uphill or equal
                visited[nx][ny] = true;
                q.emplace(nx, ny);
            }
        }
    }
};
