import java.util.*;

class Solution {
    public void solve(char[][] board) {
        int n = board.length;
        if (n == 0) return;
        int m = board[0].length;
        int[][] dirs = {{1,0},{-1,0},{0,1},{0,-1}};
        
        // BFS from border O's and mark them as safe with temporary char 'E'
        for (int i = 0; i < n; i++) {
            if (board[i][0] == 'O') bfs(board, i, 0, dirs);
            if (board[i][m-1] == 'O') bfs(board, i, m-1, dirs);
        }
        for (int j = 0; j < m; j++) {
            if (board[0][j] == 'O') bfs(board, 0, j, dirs);
            if (board[n-1][j] == 'O') bfs(board, n-1, j, dirs);
        }
        // Flip the rest and restore safe cells
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (board[i][j] == 'O') board[i][j] = 'X';
                else if (board[i][j] == 'E') board[i][j] = 'O';
            }
        }
    }
    
    private void bfs(char[][] board, int si, int sj, int[][] dirs) {
        int n = board.length, m = board[0].length;
        Queue<int[]> q = new ArrayDeque<>();
        q.offer(new int[]{si, sj});
        board[si][sj] = 'E'; // mark safe
        while (!q.isEmpty()) {
            int[] cur = q.poll();
            int i = cur[0], j = cur[1];
            for (int[] d : dirs) {
                int ni = i + d[0];
                int nj = j + d[1];
                if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
                if (board[ni][nj] == 'O') {
                    board[ni][nj] = 'E';
                    q.offer(new int[]{ni, nj});
                }
            }
        }
    }
}
