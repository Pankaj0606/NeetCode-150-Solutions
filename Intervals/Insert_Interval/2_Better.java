import java.util.*;

class Solution {
    public int[][] insert(int[][] intervals, int[] newInterval) {
        // Find insertion index using binary search on start times
        int lo = 0, hi = intervals.length;
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (intervals[mid][0] < newInterval[0]) lo = mid + 1; else hi = mid;
        }
        // Build a new list with newInterval inserted
        List<int[]> list = new ArrayList<>(intervals.length + 1);
        for (int i = 0; i < lo; i++) list.add(intervals[i]);
        list.add(newInterval);
        for (int i = lo; i < intervals.length; i++) list.add(intervals[i]);
        // Merge in one pass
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
