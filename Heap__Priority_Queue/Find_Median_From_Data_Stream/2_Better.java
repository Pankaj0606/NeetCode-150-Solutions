import java.util.*;

public class MedianFinder {
    private List<Integer> sorted;
    public MedianFinder() {
        sorted = new ArrayList<>();
    }
    public void addNum(int num) {
        int idx = Collections.binarySearch(sorted, num);
        if (idx < 0) idx = -idx - 1; // insertion point
        sorted.add(idx, num); // O(N) shift but keeps list sorted
    }
    public double findMedian() {
        int n = sorted.size();
        if (n % 2 == 1) return sorted.get(n/2);
        return (sorted.get(n/2 - 1) + sorted.get(n/2)) / 2.0;
    }
}
