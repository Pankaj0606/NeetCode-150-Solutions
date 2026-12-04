#include <bits/stdc++.h>
using namespace std;

class Twitter {
public:
    Twitter() : timestamp(0) {}

    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({timestamp++, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        struct Node {
            int time;
            int tweetId;
            int userId;
            int idx; // index in the user's tweet vector (from newest to oldest)
            bool operator<(const Node& other) const { return time < other.time; } // max‑heap
        };
        priority_queue<Node> pq;
        // helper to push the latest tweet of a user if exists
        auto pushLatest = [&](int uid) {
            const auto &vec = tweets[uid];
            if (!vec.empty()) {
                int i = (int)vec.size() - 1; // newest is at back
                pq.push({vec[i].first, vec[i].second, uid, i});
            }
        };
        // self
        pushLatest(userId);
        // followees
        for (int followee : followees[userId]) pushLatest(followee);
        vector<int> res;
        while (!pq.empty() && (int)res.size() < 10) {
            Node cur = pq.top(); pq.pop();
            res.push_back(cur.tweetId);
            if (cur.idx > 0) {
                int nextIdx = cur.idx - 1;
                const auto &vec = tweets[cur.userId];
                pq.push({vec[nextIdx].first, vec[nextIdx].second, cur.userId, nextIdx});
            }
        }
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
