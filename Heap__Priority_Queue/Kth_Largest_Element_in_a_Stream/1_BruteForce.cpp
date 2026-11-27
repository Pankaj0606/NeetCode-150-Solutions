#include <bits/stdc++.h>
using namespace std;

class KthLargest {
    int k;
    vector<int> stream; // store all numbers
public:
    KthLargest(int k, vector<int>& nums) : k(k) {
        stream = nums;
    }
    int add(int val) {
        stream.push_back(val);
        // sort descending each time
        sort(stream.begin(), stream.end(), greater<int>());
        return stream[k-1];
    }
};
