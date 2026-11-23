import java.util.*;

class Solution {
    public List<List<String>> partition(String s) {
        int n = s.length();
        // DP table: dp[i][j] == true if s[i..j] is palindrome
        boolean[][] dp = new boolean[n][n];
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i; j < n; j++) {
                dp[i][j] = (s.charAt(i) == s.charAt(j)) && (j - i < 2 || dp[i + 1][j - 1]);
            }
        }
        List<List<String>> ans = new ArrayList<>();
        List<String> cur = new ArrayList<>();
        dfs(s, 0, dp, cur, ans);
        return ans;
    }

    private void dfs(String s, int idx, boolean[][] dp,
                     List<String> cur, List<List<String>> ans) {
        if (idx == s.length()) {
            ans.add(new ArrayList<>(cur));
            return;
        }
        for (int end = idx; end < s.length(); end++) {
            if (dp[idx][end]) {
                cur.add(s.substring(idx, end + 1));
                dfs(s, end + 1, dp, cur, ans);
                cur.remove(cur.size() - 1);
            }
        }
    }
}
