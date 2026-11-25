import java.util.*;
class Solution {
    private static final String[] MAP = {"abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"};
    public List<String> letterCombinations(String digits) {
        if (digits == null || digits.isEmpty()) return new ArrayList<>();
        return backtrack(digits, 0, "");
    }
    private List<String> backtrack(String digits, int idx, String path) {
        if (idx == digits.length()) {
            return Collections.singletonList(path);
        }
        List<String> res = new ArrayList<>();
        String letters = MAP[digits.charAt(idx) - '2'];
        for (char c : letters.toCharArray()) {
            List<String> sub = backtrack(digits, idx + 1, path + c); // new string each call
            res.addAll(sub);
        }
        return res;
    }
}
