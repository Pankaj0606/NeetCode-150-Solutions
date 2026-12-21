import java.util.HashSet;
import java.util.Set;

class Solution {
    public boolean checkValidString(String s) {
        Set<Integer> cur = new HashSet<>();
        cur.add(0); // start with 0 open '(' count
        for (char c : s.toCharArray()) {
            Set<Integer> nxt = new HashSet<>();
            for (int open : cur) {
                if (c == '(') {
                    nxt.add(open + 1);
                } else if (c == ')') {
                    if (open > 0) nxt.add(open - 1);
                } else { // '*'
                    // empty
                    nxt.add(open);
                    // as '('
                    nxt.add(open + 1);
                    // as ')'
                    if (open > 0) nxt.add(open - 1);
                }
            }
            if (nxt.isEmpty()) return false; // no feasible state
            cur = nxt;
        }
        return cur.contains(0);
    }
}
