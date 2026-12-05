#include <bits/stdc++.h>
using namespace std;

class MedianFinder {
public:
    vector<int> sorted;
    MedianFinder() {}
    void addNum(int num) {
        // binary search for insertion point
        auto it = lower_bound(sorted.begin(), sorted.end(), num);
        sorted.insert(it, num); // O(N) shift but keeps list sorted
    }
    double findMedian() {
        int n = sorted.size();
        if (n % 2 == 1) return sorted[n/2];
        return (sorted[n/2 - 1] + sorted[n/2]) / 2.0;
    }
};
