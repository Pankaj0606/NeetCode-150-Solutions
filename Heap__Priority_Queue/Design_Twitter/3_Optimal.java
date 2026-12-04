import java.util.*;

public class Twitter {
    private static class Tweet {
        int time;
        int id;
        Tweet(int time, int id) { this.time = time; this.id = id; }
    }
    private int timestamp;
    private Map<Integer, List<Tweet>> tweets;
    private Map<Integer, Set<Integer>> followees;

    public Twitter() {
        timestamp = 0;
        tweets = new HashMap<>();
        followees = new HashMap<>();
    }

    public void postTweet(int userId, int tweetId) {
        tweets.computeIfAbsent(userId, k -> new ArrayList<>()).add(new Tweet(timestamp++, tweetId));
    }

    public List<Integer> getNewsFeed(int userId) {
        // min‑heap of size at most 10 (smallest time on top)
        PriorityQueue<Tweet> minHeap = new PriorityQueue<>(Comparator.comparingInt(t -> t.time));
        // helper to consider tweets of a user
        Consumer<Integer> consider = uid -> {
            List<Tweet> list = tweets.get(uid);
            if (list == null) return;
            for (int i = list.size() - 1; i >= 0; i--) { // newest to oldest
                Tweet t = list.get(i);
                if (minHeap.size() < 10) {
                    minHeap.offer(t);
                } else if (t.time > minHeap.peek().time) {
                    minHeap.poll();
                    minHeap.offer(t);
                } else {
                    // older than the smallest in heap, can break early
                    break;
                }
            }
        };
        consider.accept(userId);
        for (int followee : followees.getOrDefault(userId, Collections.emptySet())) {
            consider.accept(followee);
        }
        // extract and sort descending
        List<Integer> res = new ArrayList<>();
        while (!minHeap.isEmpty()) {
            res.add(minHeap.poll().id);
        }
        Collections.reverse(res);
        return res;
    }

    public void follow(int followerId, int followeeId) {
        if (followerId == followeeId) return;
        followees.computeIfAbsent(followerId, k -> new HashSet<>()).add(followeeId);
    }

    public void unfollow(int followerId, int followeeId) {
        if (followerId == followeeId) return;
        Set<Integer> set = followees.get(followerId);
        if (set != null) set.remove(followeeId);
    }
}
