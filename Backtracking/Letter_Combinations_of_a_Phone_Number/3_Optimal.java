import java.util.*;
class Solution {
    private static final String[] MAP = {"abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"};
    public List<String> letterCombinations(String digits) {
        List<String> ans = new ArrayList<>();
        if (digits == null || digits.isEmpty()) return ans;
        ans.add("");
        for (char d : digits.toCharArray()) {
            String letters = MAP[d - '2'];
            List<String> next = new ArrayList<>(ans.size() * letters.length());
            for (String prefix : ans) {
                for (char c : letters.toCharArray()) {
                    next.add(prefix + c);
                }
            }
            ans = next;
        }
        return ans;
    }
}
