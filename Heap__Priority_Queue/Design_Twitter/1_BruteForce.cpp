#include <bits/stdc++.h>
using namespace std;

class Twitter {
public:
    /** Initialize your data structure here. */
    Twitter() : timestamp(0) {}

    /** Compose a new tweet. */
    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({timestamp++, tweetId});
    }

    /** Retrieve the 10 most recent tweet ids in the user's news feed. */
    vector<int> getNewsFeed(int userId) {
        vector<pair<int,int>> all; // (timestamp, tweetId)
        // include self
        if (tweets.count(userId)) {
            all.insert(all.end(), tweets[userId].begin(), tweets[userId].end());
        }
        // include followees
        for (int followee : followees[userId]) {
            if (tweets.count(followee)) {
                all.insert(all.end(), tweets[followee].begin(), tweets[followee].end());
            }
        }
        // sort descending by timestamp
        sort(all.begin(), all.end(), [](const auto &a, const auto &b){ return a.first > b.first; });
        vector<int> res;
        for (int i = 0; i < (int)all.size() && i < 10; ++i) {
            res.push_back(all[i].second);
        }
        return res;
    }

    /** Follower follows a followee. */
    void follow(int followerId, int followeeId) {
        if (followerId == followeeId) return; // cannot follow self
        followees[followerId].insert(followeeId);
    }

    /** Follower unfollows a followee. */
    void unfollow(int followerId, int followeeId) {
        if (followerId == followeeId) return;
        followees[followerId].erase(followeeId);
    }

private:
    int timestamp;
    unordered_map<int, vector<pair<int,int>>> tweets; // userId -> list of (timestamp, tweetId)
    unordered_map<int, unordered_set<int>> followees; // followerId -> set of followeeIds
};
