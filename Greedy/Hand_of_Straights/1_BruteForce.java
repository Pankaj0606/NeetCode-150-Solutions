import java.util.*;

class Solution {
    public boolean isNStraightHand(int[] hand, int groupSize) {
        if (groupSize == 1) return true;
        if (hand.length % groupSize != 0) return false;
        Arrays.sort(hand);
        Map<Integer,Integer> freq = new HashMap<>();
        for (int v : hand) freq.put(v, freq.getOrDefault(v,0)+1);
        return backtrack(freq, groupSize);
    }
    private boolean backtrack(Map<Integer,Integer> freq, int groupSize) {
        if (freq.isEmpty()) return true;
        int start = Collections.min(freq.keySet());
        int cnt = freq.get(start);
        for (int i = 0; i < groupSize; i++) {
            int val = start + i;
            Integer cur = freq.get(val);
            if (cur == null || cur < cnt) return false;
            if (cur == cnt) freq.remove(val);
            else freq.put(val, cur - cnt);
        }
        return backtrack(freq, groupSize);
    }
}
