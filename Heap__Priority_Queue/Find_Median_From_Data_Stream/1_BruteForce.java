import java.util.*;

public class MedianFinder {
    private List<Integer> nums;
    public MedianFinder() {
        nums = new ArrayList<>();
    }
    public void addNum(int num) {
        nums.add(num);
    }
    public double findMedian() {
        List<Integer> copy = new ArrayList<>(nums);
        Collections.sort(copy);
        int n = copy.size();
        if (n % 2 == 1) return copy.get(n/2);
        return (copy.get(n/2 - 1) + copy.get(n/2)) / 2.0;
    }
}
