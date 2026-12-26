import java.util.*;
class Solution {
    public int orangesRotting(int[][] grid) {
        int rows = grid.length;
        int cols = grid[0].length;
        int minutes = 0;
        boolean changed = true;
        while (changed) {
            changed = false;
            int[][] copy = new int[rows][cols];
            for (int r = 0; r < rows; r++)
                copy[r] = grid[r].clone();
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    if (grid[r][c] == 2) {
                        int[] dr = {-1, 1, 0, 0};
                        int[] dc = {0, 0, -1, 1};
                        for (int k = 0; k < 4; k++) {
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
                minutes++;
                grid = copy;
            }
        }
        for (int[] row : grid) {
            for (int v : row) {
                if (v == 1) return -1;
            }
        }
        return minutes;
    }
}
