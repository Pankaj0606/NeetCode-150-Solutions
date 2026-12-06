import java.util.*;

class Solution {
    public int[][] insert(int[][] intervals, int[] newInterval) {
        // 1. Append new interval to a list
        List<int[]> list = new ArrayList<>();
        for (int[] iv : intervals) list.add(iv);
        list.add(newInterval);
        // 2. Sort by start
        list.sort(Comparator.comparingInt(a -> a[0]));
        // 3. Merge
        List<int[]> merged = new ArrayList<>();
        for (int[] cur : list) {
            if (merged.isEmpty() || merged.get(merged.size() - 1)[1] < cur[0]) {
                merged.add(cur);
            } else {
                merged.get(merged.size() - 1)[1] = Math.max(merged.get(merged.size() - 1)[1], cur[1]);
            }
        }
        return merged.toArray(new int[merged.size()][]);
    }
}
