import java.util.*;
class Solution {
    public int maxAreaOfIsland(int[][] grid) {
        int rows = grid.length;
        if (rows == 0) return 0;
        int cols = grid[0].length;
        boolean[][] visited = new boolean[rows][cols];
        int maxArea = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    int area = dfs(grid, i, j, visited);
                    maxArea = Math.max(maxArea, area);
                }
            }
        }
        return maxArea;
    }
    private int dfs(int[][] grid, int r, int c, boolean[][] visited) {
        int rows = grid.length;
        int cols = grid[0].length;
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
}
