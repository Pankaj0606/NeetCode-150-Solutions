#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        return helper(nums, 0, static_cast<int>(nums.size()) - 1);
    }
private:
    int helper(const vector<int>& nums, int l, int r) {
        if (l == r) return nums[l];
        int m = l + (r - l) / 2;
        int leftAns = helper(nums, l, m);
        int rightAns = helper(nums, m + 1, r);
        // max crossing left side
        int leftCross = INT_MIN, sum = 0;
        for (int i = m; i >= l; --i) {
            sum += nums[i];
            leftCross = max(leftCross, sum);
        }
        // max crossing right side
        int rightCross = INT_MIN;
        sum = 0;
        for (int i = m + 1; i <= r; ++i) {
            sum += nums[i];
            rightCross = max(rightCross, sum);
        }
        int crossAns = leftCross + rightCross;
        return max({leftAns, rightAns, crossAns});
    }
};
