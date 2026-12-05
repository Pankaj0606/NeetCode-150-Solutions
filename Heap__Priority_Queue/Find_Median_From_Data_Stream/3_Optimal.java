import java.util.*;

public class MedianFinder {
    // max‑heap for lower half
    private PriorityQueue<Integer> lower;
    // min‑heap for upper half
    private PriorityQueue<Integer> higher;
    public MedianFinder() {
        lower = new PriorityQueue<>(Collections.reverseOrder());
        higher = new PriorityQueue<>();
    }
    public void addNum(int num) {
        if (lower.isEmpty() || num <= lower.peek()) {
            lower.offer(num);
        } else {
            higher.offer(num);
        }
        // Rebalance sizes
        if (lower.size() > higher.size() + 1) {
            higher.offer(lower.poll());
        } else if (higher.size() > lower.size() + 1) {
            lower.offer(higher.poll());
        }
    }
    public double findMedian() {
        if (lower.size() == higher.size()) {
            if (lower.isEmpty()) return 0; // no elements case
            return (lower.peek() + higher.peek()) / 2.0;
        } else if (lower.size() > higher.size()) {
            return lower.peek();
        } else {
            return higher.peek();
        }
    }
}
