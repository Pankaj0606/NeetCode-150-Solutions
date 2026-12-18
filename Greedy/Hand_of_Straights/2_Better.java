import java.util.*;

class Solution {
    public boolean isNStraightHand(int[] hand, int groupSize) {
        if (groupSize == 1) return true;
        if (hand.length % groupSize != 0) return false;
        Arrays.sort(hand);
        TreeMap<Integer,Integer> freq = new TreeMap<>();
        for (int v : hand) freq.put(v, freq.getOrDefault(v,0)+1);
        for (int start : new ArrayList<>(freq.keySet())) {
            int cnt = freq.get(start);
            if (cnt == 0) continue;
            for (int i = 0; i < groupSize; i++) {
                int val = start + i;
                Integer cur = freq.get(val);
                if (cur == null || cur < cnt) return false;
                if (cur == cnt) freq.remove(val);
                else freq.put(val, cur - cnt);
            }
        }
        return true;
    }
}
