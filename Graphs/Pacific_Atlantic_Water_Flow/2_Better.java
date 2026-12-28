import java.util.*;

class Solution {
    private static final int[] DIRS = {0, 1, 0, -1, 0};
    private int m, n;
    private int[][] memoPac; // 0 unknown, 1 reachable, -1 not reachable
    private int[][] memoAtl;
    public List<List<Integer>> pacificAtlantic(int[][] heights) {
        m = heights.length; n = heights[0].length;
        memoPac = new int[m][n];
        memoAtl = new int[m][n];
        List<List<Integer>> ans = new ArrayList<>();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (canReach(heights, i, j, true) && canReach(heights, i, j, false))
                    ans.add(Arrays.asList(i, j));
            }
        }
        return ans;
    }
    private boolean canReach(int[][] h, int x, int y, boolean pacific) {
        int[][] memo = pacific ? memoPac : memoAtl;
        if (memo[x][y] != 0) return memo[x][y] == 1;
        if (pacific && (x == 0 || y == 0)) return memo[x][y] = 1, true;
        if (!pacific && (x == m - 1 || y == n - 1)) return memo[x][y] = 1, true;
        for (int k = 0; k < 4; k++) {
            int nx = x + DIRS[k];
            int ny = y + DIRS[k + 1];
            if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
            if (h[nx][ny] > h[x][y]) continue; // downhill only
            if (canReach(h, nx, ny, pacific)) return memo[x][y] = 1, true;
        }
        memo[x][y] = -1;
        return false;
    }
}
