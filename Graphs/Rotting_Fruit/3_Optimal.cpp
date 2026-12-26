#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        queue<tuple<int,int,int>> q; // row, col, minute
        int fresh = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 2) q.emplace(r, c, 0);
                else if (grid[r][c] == 1) ++fresh;
            }
        }
        int answer = 0;
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        while (!q.empty()) {
            auto [r, c, t] = q.front(); q.pop();
            answer = max(answer, t);
            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k];
                int nc = c + dc[k];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    q.emplace(nr, nc, t + 1);
                }
            }
        }
        return fresh ? -1 : answer;
    }
};
