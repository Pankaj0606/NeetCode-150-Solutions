import java.util.*;

class Solution {
    public int lastStoneWeight(int[] stones) {
        TreeMap<Integer, Integer> map = new TreeMap<>();
        for (int s : stones) {
            map.put(s, map.getOrDefault(s, 0) + 1);
        }
        while (map.size() > 1) {
            int a = map.lastKey();
            decrement(map, a);
            int b = map.lastKey();
            decrement(map, b);
            if (a != b) {
                int diff = a - b;
                map.put(diff, map.getOrDefault(diff, 0) + 1);
            }
        }
        return map.isEmpty() ? 0 : map.firstKey();
    }
    private void decrement(TreeMap<Integer, Integer> map, int key) {
        int cnt = map.get(key);
        if (cnt == 1) map.remove(key);
        else map.put(key, cnt - 1);
    }
}
