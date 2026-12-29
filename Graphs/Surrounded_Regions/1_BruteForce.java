import java.util.*;

class Solution {
    public void solve(char[][] board) {
        int n = board.length;
        if (n == 0) return;
        int m = board[0].length;
        boolean[][] visited = new boolean[n][m];
        int[][] dirs = {{1,0},{-1,0},{0,1},{0,-1}};
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (!visited[i][j] && board[i][j] == 'O') {
                    bfs(board, visited, i, j, n, m, dirs);
                }
            }
        }
    }
    
    private void bfs(char[][] board, boolean[][] visited, int si, int sj, int n, int m, int[][] dirs) {
        Queue<int[]> q = new ArrayDeque<>();
        List<int[]> region = new ArrayList<>();
        boolean touchesBorder = false;
        q.offer(new int[]{si, sj});
        visited[si][sj] = true;
        region.add(new int[]{si, sj});
        if (si == 0 || si == n-1 || sj == 0 || sj == m-1) touchesBorder = true;
        while (!q.isEmpty()) {
            int[] cur = q.poll();
            int i = cur[0], j = cur[1];
            for (int[] d : dirs) {
                int ni = i + d[0];
                int nj = j + d[1];
                if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
                if (!visited[ni][nj] && board[ni][nj] == 'O') {
                    visited[ni][nj] = true;
                    q.offer(new int[]{ni, nj});
                    region.add(new int[]{ni, nj});
                    if (ni == 0 || ni == n-1 || nj == 0 || nj == m-1) touchesBorder = true;
                }
            }
        }
        if (!touchesBorder) {
            for (int[] cell : region) {
                board[cell[0]][cell[1]] = 'X';
            }
        }
    }
}
