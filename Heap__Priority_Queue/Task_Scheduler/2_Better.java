import java.util.*;

class Solution {
    public int leastInterval(char[] tasks, int n) {
        Map<Character, Integer> freq = new HashMap<>();
        for (char t : tasks) {
            freq.put(t, freq.getOrDefault(t, 0) + 1);
        }
        PriorityQueue<Integer> pq = new PriorityQueue<>(Collections.reverseOrder());
        for (int cnt : freq.values()) pq.offer(cnt);
        int time = 0;
        while (!pq.isEmpty()) {
            List<Integer> temp = new ArrayList<>();
            int slots = n + 1;
            for (int i = 0; i < slots; ++i) {
                if (!pq.isEmpty()) {
                    int cnt = pq.poll();
                    if (--cnt > 0) temp.add(cnt);
                }
                ++time; // each slot consumes time (task or idle)
                if (pq.isEmpty() && temp.isEmpty()) {
                    // finished early, no need for remaining idle slots
                    break;
                }
            }
            for (int cnt : temp) pq.offer(cnt);
        }
        return time;
    }
}
