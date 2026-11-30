#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kthLargestElement(vector<int>& nums, int k) {
        int target = nums.size() - k;
        return quickSelect(nums, 0, nums.size() - 1, target);
    }
private:
    int quickSelect(vector<int>& a, int left, int right, int idx) {
        if (left == right) return a[left];
        int pivot = a[left + rand() % (right - left + 1)];
        int l = left, r = right;
        while (l <= r) {
            while (a[l] < pivot) l++;
            while (a[r] > pivot) r--;
            if (l <= r) swap(a[l++], a[r--]);
        }
        if (idx <= r) return quickSelect(a, left, r, idx);
        if (idx >= l) return quickSelect(a, l, right, idx);
        return a[idx];
    }
};
