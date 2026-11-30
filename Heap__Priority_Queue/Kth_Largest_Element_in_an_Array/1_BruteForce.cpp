#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kthLargestElement(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end(), greater<int>());
        return nums[k-1];
    }
};
