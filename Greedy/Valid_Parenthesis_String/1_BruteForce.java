class Solution {
    public boolean checkValidString(String s) {
        return dfs(s, 0, 0);
    }

    private boolean dfs(String s, int idx, int open) {
        if (open < 0) return false; // invalid prefix
        if (idx == s.length()) return open == 0;
        char c = s.charAt(idx);
        if (c == '(') return dfs(s, idx + 1, open + 1);
        if (c == ')') return dfs(s, idx + 1, open - 1);
        // c == '*': three possibilities
        return dfs(s, idx + 1, open) ||          // empty
               dfs(s, idx + 1, open + 1) ||      // '('
               dfs(s, idx + 1, open - 1);        // ')'
    }
}
