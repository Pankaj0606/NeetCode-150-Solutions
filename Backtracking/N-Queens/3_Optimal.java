import java.util.*;
class Solution {
    public List<List<String>> solveNQueens(int n) {
        List<List<String>> res = new ArrayList<>();
        char[][] board = new char[n][n];
        for (int i = 0; i < n; i++) Arrays.fill(board[i], '.');
        solve(0, 0, 0, 0, n, board, res);
        return res;
    }
    private void solve(int row, int cols, int d1, int d2, int n, char[][] board, List<List<String>> res) {
        if (row == n) {
            List<String> sol = new ArrayList<>();
            for (char[] r : board) sol.add(new String(r));
            res.add(sol);
            return;
        }
        int available = ((1 << n) - 1) & ~(cols | d1 | d2);
        while (available != 0) {
            int bit = available & -available; // lowest set bit
            int col = Integer.numberOfTrailingZeros(bit);
            board[row][col] = 'Q';
            solve(row + 1, cols | bit, (d1 | bit) << 1, (d2 | bit) >> 1, n, board, res);
            board[row][col] = '.';
            available &= available - 1; // clear lowest set bit
        }
    }
}
