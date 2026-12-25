import java.util.*;

public class Solution {
    public int numIslandsWithTreasure(char[][] grid) {
        if (grid == null || grid.length == 0) return 0;
        int m = grid.length, n = grid[0].length;
        boolean[][] visited = new boolean[m][n];
        int islands = 0;
        int[] dr = {1,-1,0,0};
        int[] dc = {0,0,1,-1};
        Deque<int[]> stack = new ArrayDeque<>();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (!visited[i][j] && (grid[i][j] == 'L' || grid[i][j] == 'T')) {
                    boolean hasTreasure = false;
                    stack.push(new int[]{i,j});
                    while (!stack.isEmpty()) {
                        int[] cur = stack.pop();
                        int r = cur[0], c = cur[1];
                        if (r < 0 || r >= m || c < 0 || c >= n) continue;
                        if (visited[r][c]) continue;
                        if (grid[r][c] == 'W') continue;
                        visited[r][c] = true;
                        if (grid[r][c] == 'T') hasTreasure = true;
                        for (int d = 0; d < 4; d++) {
                            stack.push(new int[]{r + dr[d], c + dc[d]});
                        }
                    }
                    if (hasTreasure) islands++;
                }
            }
        }
        return islands;
    }
}
