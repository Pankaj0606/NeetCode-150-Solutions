#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int rows = grid.size();
        if (rows == 0) return 0;
        int cols = grid[0].size();
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        int maxArea = 0;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    int area = dfs(grid, i, j, visited);
                    maxArea = max(maxArea, area);
                }
            }
        }
        return maxArea;
    }
private:
    int dfs(const vector<vector<int>>& grid, int r, int c, vector<vector<bool>>& visited) {
        int rows = grid.size();
        int cols = grid[0].size();
        if (r < 0 || c < 0 || r >= rows || c >= cols) return 0;
        if (grid[r][c] == 0 || visited[r][c]) return 0;
        visited[r][c] = true;
        int cnt = 1;
        cnt += dfs(grid, r + 1, c, visited);
        cnt += dfs(grid, r - 1, c, visited);
        cnt += dfs(grid, r, c + 1, visited);
        cnt += dfs(grid, r, c - 1, visited);
        return cnt;
    }
};
