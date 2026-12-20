import java.util.*;

class Solution {
    public List<Integer> partitionLabels(String s) {
        List<Integer> ans = new ArrayList<>();
        int n = s.length();
        int i = 0;
        while (i < n) {
            int end = i;
            // Quadratic expansion: for each character in the current window, scan the rest of the string
            for (int j = i; j <= end; ++j) {
                for (int k = j; k < n; ++k) {
                    if (s.charAt(k) == s.charAt(j)) {
                        end = Math.max(end, k);
                    }
                }
            }
            ans.add(end - i + 1);
            i = end + 1;
        }
        return ans;
    }
}
