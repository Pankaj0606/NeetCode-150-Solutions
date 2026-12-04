#include <bits/stdc++.h>
using namespace std;

class Twitter {
public:
    Twitter() : timestamp(0) {}

    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({timestamp++, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        // min‑heap of size at most 10 (smallest timestamp at top)
        struct MinNode {
            int time;
            int tweetId;
            bool operator>(const MinNode& other) const { return time > other.time; }
        };
        priority_queue<MinNode, vector<MinNode>, greater<MinNode>> minHeap;
        auto consider = [&](int uid) {
            const auto &vec = tweets[uid];
            // iterate from newest to oldest, stop early when possible
            for (int i = (int)vec.size() - 1; i >= 0; --i) {
                const auto &p = vec[i];
                if ((int)minHeap.size() < 10) {
                    minHeap.push({p.first, p.second});
                } else if (p.first > minHeap.top().time) {
                    minHeap.pop();
                    minHeap.push({p.first, p.second});
                } else {
                    // remaining tweets are older than the smallest in heap
                    break;
                }
            }
        };
        consider(userId);
        for (int followee : followees[userId]) consider(followee);
        // extract heap into vector sorted descending
        vector<int> res;
        while (!minHeap.empty()) {
            res.push_back(minHeap.top().tweetId);
            minHeap.pop();
        }
        reverse(res.begin(), res.end()); // now most recent first
        return res;
    }

    void follow(int followerId, int followeeId) {
        if (followerId == followeeId) return;
        followees[followerId].insert(followeeId);
    }

    void unfollow(int followerId, int followeeId) {
        if (followerId == followeeId) return;
        followees[followerId].erase(followeeId);
    }

private:
    int timestamp;
    unordered_map<int, vector<pair<int,int>>> tweets; // userId -> list of (timestamp, tweetId)
    unordered_map<int, unordered_set<int>> followees; // followerId -> set of followeeIds
};
