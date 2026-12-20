#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> partitionLabels(string s) {
        vector<int> ans;
        int n = s.size();
        int i = 0;
        while (i < n) {
            int end = i;
            // Expand the window by scanning the remainder each time to find farthest last occurrence.
            for (int j = i; j <= end; ++j) {
                for (int k = j; k < n; ++k) {
                    if (s[k] == s[j]) {
                        end = max(end, k);
                    }
                }
            }
            ans.push_back(end - i + 1);
            i = end + 1;
        }
        return ans;
    }
};
