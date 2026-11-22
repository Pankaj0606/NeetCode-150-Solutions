import java.util.*;

class Solution {
    private int rows, cols;
    public boolean exist(char[][] board, String word) {
        rows = board.length;
        cols = board[0].length;
        if (word.length() > rows * cols) return false; // early prune
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j] == word.charAt(0) && dfs(board, word, 0, i, j))
                    return true;
            }
        }
        return false;
    }

    private boolean dfs(char[][] board, String word, int idx, int r, int c) {
        if (idx == word.length()) return true;
        if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
        if (board[r][c] != word.charAt(idx)) return false;
        char saved = board[r][c];
        board[r][c] = '#'; // mark visited
        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            if (dfs(board, word, idx + 1, r + dr[d], c + dc[d])) {
                board[r][c] = saved;
                return true;
            }
        }
        board[r][c] = saved; // restore
        return false;
    }
}
