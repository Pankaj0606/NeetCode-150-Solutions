import java.util.*;

class Solution {
    private long dist(int[] p) {
        return 1L * p[0] * p[0] + 1L * p[1] * p[1];
    }

    public int[][] kClosest(int[][] points, int k) {
        int n = points.length;
        if (k >= n) return points;
        quickSelect(points, 0, n - 1, k);
        return Arrays.copyOfRange(points, 0, k);
    }

    private void quickSelect(int[][] pts, int left, int right, int k) {
        if (left >= right) return;
        int pivotIdx = partition(pts, left, right);
        int leftSize = pivotIdx - left + 1; // number of elements <= pivot
        if (k < leftSize) {
            quickSelect(pts, left, pivotIdx - 1, k);
        } else if (k > leftSize) {
            quickSelect(pts, pivotIdx + 1, right, k - leftSize);
        } // else exactly k elements are on the left side
    }

    private int partition(int[][] pts, int left, int right) {
        // Random pivot to avoid worst‑case
        int pivotIdx = left + new Random().nextInt(right - left + 1);
        swap(pts, pivotIdx, right);
        long pivotDist = dist(pts[right]);
        int storeIdx = left;
        for (int i = left; i < right; i++) {
            if (dist(pts[i]) <= pivotDist) {
                swap(pts, storeIdx, i);
                storeIdx++;
            }
        }
        swap(pts, storeIdx, right);
        return storeIdx;
    }

    private void swap(int[][] arr, int i, int j) {
        int[] tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}
