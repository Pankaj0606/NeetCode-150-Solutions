import java.util.*;

class Solution {
    public int leastInterval(char[] tasks, int n) {
        if (n == 0) return tasks.length;
        int[] cnt = new int[26];
        for (char c : tasks) cnt[c - 'A']++;
        int maxFreq = 0;
        for (int c : cnt) maxFreq = Math.max(maxFreq, c);
        int maxCount = 0;
        for (int c : cnt) if (c == maxFreq) maxCount++;
        int partCount = maxFreq - 1;
        int partLength = n - (maxCount - 1);
        int emptySlots = partCount * partLength;
        int availableTasks = tasks.length - maxFreq * maxCount;
        int idles = Math.max(0, emptySlots - availableTasks);
        return tasks.length + idles;
    }
}
