class Solution {
    public boolean checkValidString(String s) {
        int low = 0, high = 0; // min and max possible open '(' count
        for (char c : s.toCharArray()) {
            if (c == '(') {
                low++;
                high++;
            } else if (c == ')') {
                low--;
                high--;
            } else { // '*'
                low--;   // treat as ')'
                high++;  // treat as '('
            }
            if (high < 0) return false; // too many ')'
            low = Math.max(low, 0); // we can discard extra ')'
        }
        return low == 0;
    }
}
