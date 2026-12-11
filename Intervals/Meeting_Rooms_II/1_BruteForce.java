class Solution {
    public int minMeetingRooms(int[][] intervals) {
        int n = intervals.length;
        int rooms = 0;
        for (int i = 0; i < n; i++) {
            int overlap = 0;
            for (int j = 0; j < n; j++) {
                if (i == j) continue;
                if (intervals[j][0] < intervals[i][1] && intervals[j][1] > intervals[i][0])
                    overlap++;
            }
            rooms = Math.max(rooms, overlap + 1);
        }
        return rooms;
    }
}
