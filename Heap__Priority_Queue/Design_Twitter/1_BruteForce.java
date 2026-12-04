import java.util.*;

public class Twitter {
    private static class Tweet {
        int time;
        int id;
        Tweet(int time, int id) { this.time = time; this.id = id; }
    }
    private int timestamp;
    private Map<Integer, List<Tweet>> tweets; // userId -> list of tweets
    private Map<Integer, Set<Integer>> followees; // followerId -> set of followeeIds

    /** Initialize your data structure here. */
    public Twitter() {
        timestamp = 0;
        tweets = new HashMap<>();
        followees = new HashMap<>();
    }

    /** Compose a new tweet. */
    public void postTweet(int userId, int tweetId) {
        tweets.computeIfAbsent(userId, k -> new ArrayList<>()).add(new Tweet(timestamp++, tweetId));
    }

    /** Retrieve the 10 most recent tweet ids in the user's news feed. */
    public List<Integer> getNewsFeed(int userId) {
        List<Tweet> all = new ArrayList<>();
        // self tweets
        List<Tweet> self = tweets.get(userId);
        if (self != null) all.addAll(self);
        // followees' tweets
        Set<Integer> follows = followees.getOrDefault(userId, Collections.emptySet());
        for (int followee : follows) {
            List<Tweet> ft = tweets.get(followee);
            if (ft != null) all.addAll(ft);
        }
        // sort by time descending
        all.sort((a, b) -> b.time - a.time);
        List<Integer> res = new ArrayList<>();
        for (int i = 0; i < Math.min(10, all.size()); i++) {
            res.add(all.get(i).id);
        }
        return res;
    }

    /** Follower follows a followee. */
    public void follow(int followerId, int followeeId) {
        if (followerId == followeeId) return;
        followees.computeIfAbsent(followerId, k -> new HashSet<>()).add(followeeId);
    }

    /** Follower unfollows a followee. */
    public void unfollow(int followerId, int followeeId) {
        if (followerId == followeeId) return;
        Set<Integer> set = followees.get(followerId);
        if (set != null) set.remove(followeeId);
    }
}
