#include <bits/stdc++.h>
using namespace std;

class MedianFinder {
private:
    // max‑heap for lower half
    priority_queue<int> lower;
    // min‑heap for upper half
    priority_queue<int, vector<int>, greater<int>> higher;
public:
    MedianFinder() {}
    void addNum(int num) {
        if (lower.empty() || num <= lower.top())
            lower.push(num);
        else
            higher.push(num);
        // Rebalance so that sizes differ by at most 1
        if (lower.size() > higher.size() + 1) {
            higher.push(lower.top());
            lower.pop();
        } else if (higher.size() > lower.size() + 1) {
            lower.push(higher.top());
            higher.pop();
        }
    }
    double findMedian() {
        if (lower.size() == higher.size()) {
            if (lower.empty()) return 0; // no elements case
            return (lower.top() + higher.top()) / 2.0;
        } else if (lower.size() > higher.size()) {
            return lower.top();
        } else {
            return higher.top();
        }
    }
};
