import java.util.*;

class Solution {
    private static final int[] DIRS = {0, 1, 0, -1, 0};
    public List<List<Integer>> pacificAtlantic(int[][] heights) {
        int m = heights.length, n = heights[0].length;
        List<List<Integer>> ans = new ArrayList<>();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                boolean[][] vis = new boolean[m][n];
                boolean pac = dfs(heights, i, j, vis, true);
                vis = new boolean[m][n];
                boolean atl = dfs(heights, i, j, vis, false);
                if (pac && atl) ans.add(Arrays.asList(i, j));
            }
        }
        return ans;
    }
    private boolean dfs(int[][] h, int x, int y, boolean[][] vis, boolean pacific) {
        int m = h.length, n = h[0].length;
        if (pacific && (x == 0 || y == 0)) return true;
        if (!pacific && (x == m - 1 || y == n - 1)) return true;
        vis[x][y] = true;
        for (int k = 0; k < 4; k++) {
            int nx = x + DIRS[k];
            int ny = y + DIRS[k + 1];
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            if (vis[nx][ny]) continue;
            if (h[nx][ny] > h[x][y]) continue; // must flow downhill or equal
            if (dfs(h, nx, ny, vis, pacific)) return true;
        }
        return false;
    }
}
