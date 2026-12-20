import java.util.*;

class Solution {
    public List<Integer> partitionLabels(String s) {
        List<Integer> answer = new ArrayList<>();
        List<Integer> current = new ArrayList<>();
        backtrack(s, 0, current, answer);
        return answer; // first valid partition found
    }

    private int lastPos(String s, char c) {
        for (int i = s.length() - 1; i >= 0; --i) {
            if (s.charAt(i) == c) return i;
        }
        return -1;
    }

    private void backtrack(String s, int idx, List<Integer> cur, List<Integer> res) {
        if (!res.isEmpty()) return; // stop after first solution
        if (idx == s.length()) {
            res.addAll(cur);
            return;
        }
        Set<Character> seen = new HashSet<>();
        int maxLast = -1;
        for (int i = idx; i < s.length(); ++i) {
            char ch = s.charAt(i);
            seen.add(ch);
            maxLast = Math.max(maxLast, lastPos(s, ch));
            if (i == maxLast) {
                cur.add(i - idx + 1);
                backtrack(s, i + 1, cur, res);
                cur.remove(cur.size() - 1);
            }
        }
    }
}
