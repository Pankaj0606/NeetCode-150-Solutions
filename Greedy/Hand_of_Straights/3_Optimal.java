import java.util.*;

class Solution {
    public boolean isNStraightHand(int[] hand, int groupSize) {
        if (groupSize == 1) return true;
        if (hand.length % groupSize != 0) return false;
        Arrays.sort(hand);
        Map<Integer,Integer> need = new HashMap<>(); // how many groups expect this value next
        for (int v : hand) {
            int cnt = need.getOrDefault(v, 0);
            if (cnt > 0) {
                // extend existing group
                need.put(v, cnt - 1);
                need.put(v + 1, need.getOrDefault(v + 1, 0) + 1);
            } else {
                // start a new group
                for (int i = 1; i < groupSize; i++) {
                    need.put(v + i, need.getOrDefault(v + i, 0) + 1);
                }
            }
        }
        // verify all needs are satisfied
        for (int remaining : need.values()) {
            if (remaining != 0) return false;
        }
        return true;
    }
}
