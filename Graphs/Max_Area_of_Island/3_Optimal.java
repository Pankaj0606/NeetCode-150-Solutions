import java.util.*;
class Solution {
    public int maxAreaOfIsland(int[][] grid) {
        int rows = grid.length;
        if (rows == 0) return 0;
        int cols = grid[0].length;
        int maxArea = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 1) {
                    int area = dfs(grid, i, j);
                    maxArea = Math.max(maxArea, area);
                }
            }
        }
        return maxArea;
    }
    private int dfs(int[][] grid, int r, int c) {
        int rows = grid.length;
        int cols = grid[0].length;
        if (r < 0 || c < 0 || r >= rows || c >= cols || grid[r][c] == 0) return 0;
        grid[r][c] = 0; // mark visited in‑place
        int cnt = 1;
        cnt += dfs(grid, r + 1, c);
        cnt += dfs(grid, r - 1, c);
        cnt += dfs(grid, r, c + 1);
        cnt += dfs(grid, r, c - 1);
        return cnt;
    }
}
