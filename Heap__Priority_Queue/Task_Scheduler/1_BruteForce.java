import java.util.*;

class Solution {
    public int leastInterval(char[] tasks, int n) {
        Map<Character, Integer> freq = new HashMap<>();
        for (char t : tasks) {
            freq.put(t, freq.getOrDefault(t, 0) + 1);
        }
        List<int[]> list = new ArrayList<>(); // [count, task]
        for (Map.Entry<Character, Integer> e : freq.entrySet()) {
            list.add(new int[]{e.getValue(), e.getKey()});
        }
        int time = 0;
        while (!list.isEmpty()) {
            // sort descending by remaining count each round (brute force)
            list.sort((a, b) -> b[0] - a[0]);
            List<int[]> next = new ArrayList<>();
            int i = 0;
            for (int slot = 0; slot <= n; ++slot) {
                if (i < list.size()) {
                    int[] cur = list.get(i);
                    cur[0]--;
                    if (cur[0] > 0) next.add(cur);
                    ++i;
                }
                ++time; // task or idle consumes time
                if (i >= list.size() && next.isEmpty()) {
                    // all work done
                    break;
                }
            }
            list = next;
        }
        return time;
    }
}
