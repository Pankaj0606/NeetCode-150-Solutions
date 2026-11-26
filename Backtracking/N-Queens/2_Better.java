import java.util.*;
class Solution {
    public List<List<String>> solveNQueens(int n) {
        List<List<String>> res = new ArrayList<>();
        char[][] board = new char[n][n];
        for (int i = 0; i < n; i++) Arrays.fill(board[i], '.');
        boolean[] col = new boolean[n];
        boolean[] diag1 = new boolean[2 * n]; // row+col
        boolean[] diag2 = new boolean[2 * n]; // row-col+n
        backtrack(0, n, board, col, diag1, diag2, res);
        return res;
    }
    private void backtrack(int row, int n, char[][] board, boolean[] col, boolean[] diag1, boolean[] diag2, List<List<String>> res) {
        if (row == n) {
            List<String> sol = new ArrayList<>();
            for (char[] r : board) sol.add(new String(r));
            res.add(sol);
            return;
        }
        for (int c = 0; c < n; c++) {
            if (col[c] || diag1[row + c] || diag2[row - c + n]) continue;
            board[row][c] = 'Q';
            col[c] = diag1[row + c] = diag2[row - c + n] = true;
            backtrack(row + 1, n, board, col, diag1, diag2, res);
            board[row][c] = '.';
            col[c] = diag1[row + c] = diag2[row - c + n] = false;
        }
    }
}
