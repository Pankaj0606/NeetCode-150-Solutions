#include <bits/stdc++.h>
using namespace std;

class MedianFinder {
public:
    vector<int> nums;
    MedianFinder() {}
    void addNum(int num) {
        nums.push_back(num);
    }
    double findMedian() {
        vector<int> copy = nums; // sort a copy to keep addNum O(1)
        sort(copy.begin(), copy.end());
        int n = copy.size();
        if (n % 2 == 1) return copy[n/2];
        return (copy[n/2 - 1] + copy[n/2]) / 2.0;
    }
};
