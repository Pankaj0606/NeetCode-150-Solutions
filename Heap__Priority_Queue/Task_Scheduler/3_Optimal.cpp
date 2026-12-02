#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        if(n == 0) return tasks.size();
        int cnt[26] = {0};
        for(char c: tasks) ++cnt[c - 'A'];
        int maxFreq = 0;
        for(int i = 0; i < 26; ++i) maxFreq = max(maxFreq, cnt[i]);
        int maxCount = 0;
        for(int i = 0; i < 26; ++i) if(cnt[i] == maxFreq) ++maxCount;
        int partCount = maxFreq - 1;
        int partLength = n - (maxCount - 1);
        int emptySlots = partCount * partLength;
        int availableTasks = tasks.size() - maxFreq * maxCount;
        int idles = max(0, emptySlots - availableTasks);
        return tasks.size() + idles;
    }
};
