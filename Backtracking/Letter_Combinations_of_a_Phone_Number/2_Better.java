import java.util.*;
class Solution {
    private static final String[] MAP = {"abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"};
    public List<String> letterCombinations(String digits) {
        List<String> ans = new ArrayList<>();
        if (digits == null || digits.isEmpty()) return ans;
        StringBuilder cur = new StringBuilder();
        dfs(0, digits, cur, ans);
        return ans;
    }
    private void dfs(int idx, String digits, StringBuilder cur, List<String> ans) {
        if (idx == digits.length()) {
            ans.add(cur.toString());
            return;
        }
        String letters = MAP[digits.charAt(idx) - '2'];
        for (char c : letters.toCharArray()) {
            cur.append(c);
            dfs(idx + 1, digits, cur, ans);
            cur.deleteCharAt(cur.length() - 1); // backtrack
        }
    }
}
