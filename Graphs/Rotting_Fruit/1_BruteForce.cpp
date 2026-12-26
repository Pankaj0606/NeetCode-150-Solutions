#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        int minutes = 0;
        bool changed = true;
        while (changed) {
            changed = false;
            vector<vector<int>> copy = grid; // snapshot for this minute
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    if (grid[r][c] == 2) {
                        const int dr[4] = {-1, 1, 0, 0};
                        const int dc[4] = {0, 0, -1, 1};
                        for (int k = 0; k < 4; ++k) {
                            int nr = r + dr[k];
                            int nc = c + dc[k];
                            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                                copy[nr][nc] = 2;
                                changed = true;
                            }
                        }
                    }
                }
            }
            if (changed) {
                ++minutes;
                grid.swap(copy);
            }
        }
        for (auto &row : grid) {
            for (int v : row) {
                if (v == 1) return -1;
            }
        }
        return minutes;
    }
};
