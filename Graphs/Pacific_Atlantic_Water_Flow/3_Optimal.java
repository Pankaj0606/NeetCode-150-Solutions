import java.util.*;

class Solution {
    private static final int[] DIRS = {0, 1, 0, -1, 0};
    public List<List<Integer>> pacificAtlantic(int[][] heights) {
        int m = heights.length, n = heights[0].length;
        boolean[][] pac = new boolean[m][n];
        boolean[][] atl = new boolean[m][n];
        Queue<int[]> q = new ArrayDeque<>();
        // Pacific init
        for (int i = 0; i < m; i++) { q.offer(new int[]{i, 0}); pac[i][0] = true; }
        for (int j = 1; j < n; j++) { q.offer(new int[]{0, j}); pac[0][j] = true; }
        bfs(heights, pac, q);
        // Atlantic init
        q.clear();
        for (int i = 0; i < m; i++) { q.offer(new int[]{i, n - 1}); atl[i][n - 1] = true; }
        for (int j = 0; j < n - 1; j++) { q.offer(new int[]{m - 1, j}); atl[m - 1][j] = true; }
        bfs(heights, atl, q);
        List<List<Integer>> ans = new ArrayList<>();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (pac[i][j] && atl[i][j]) ans.add(Arrays.asList(i, j));
            }
        }
        return ans;
    }
    private void bfs(int[][] h, boolean[][] visited, Queue<int[]> q) {
        int m = h.length, n = h[0].length;
        while (!q.isEmpty()) {
            int[] cur = q.poll();
            int x = cur[0], y = cur[1];
            for (int k = 0; k < 4; k++) {
                int nx = x + DIRS[k];
                int ny = y + DIRS[k + 1];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                if (visited[nx][ny]) continue;
                if (h[nx][ny] < h[x][y]) continue; // can only move uphill or equal
                visited[nx][ny] = true;
                q.offer(new int[]{nx, ny});
            }
        }
    }
}
