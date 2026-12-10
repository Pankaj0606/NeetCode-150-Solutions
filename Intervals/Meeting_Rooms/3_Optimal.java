import java.util.*;

class Solution {
    // Optimal solution – same as the "better" one (sort + linear scan)
    public boolean canAttendMeetings(int[][] intervals) {
        if (intervals.length <= 1) return true;
        Arrays.sort(intervals, (a, b) -> Integer.compare(a[0], b[0]));
        int prevEnd = intervals[0][1];
        for (int i = 1; i < intervals.length; i++) {
            if (prevEnd > intervals[i][0])
                return false;
            prevEnd = intervals[i][1];
        }
        return true;
    }
}
