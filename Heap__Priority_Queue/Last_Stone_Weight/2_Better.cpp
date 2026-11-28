#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        multiset<int> ms(stones.begin(), stones.end());
        while (ms.size() > 1) {
            auto it1 = prev(ms.end()); // largest
            int a = *it1;
            ms.erase(it1);
            auto it2 = prev(ms.end()); // second largest
            int b = *it2;
            ms.erase(it2);
            if (a != b) ms.insert(a - b);
        }
        return ms.empty() ? 0 : *ms.begin();
    }
};
