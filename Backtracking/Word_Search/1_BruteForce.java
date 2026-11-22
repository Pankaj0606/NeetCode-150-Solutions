import java.util.*;

class Solution {
    public boolean exist(char[][] board, String word) {
        int m = board.length;
        int n = board[0].length;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == word.charAt(0)) {
                    boolean[][] visited = new boolean[m][n];
                    if (dfs(board, word, 0, i, j, visited))
                        return true;
                }
            }
        }
        return false;
    }

    private boolean dfs(char[][] board, String word, int idx, int r, int c, boolean[][] visited) {
        if (idx == word.length()) return true;
        int m = board.length;
        int n = board[0].length;
        if (r < 0 || r >= m || c < 0 || c >= n) return false;
        if (visited[r][c] || board[r][c] != word.charAt(idx)) return false;
        // copy visited for next recursion (brute‑force style)
        visited[r][c] = true;
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            if (dfs(board, word, idx + 1, r + dr[d], c + dc[d], visited))
                return true;
        }
        return false;
    }
}
