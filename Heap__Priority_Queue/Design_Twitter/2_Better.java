import java.util.*;

public class Twitter {
    private static class Tweet {
        int time;
        int id;
        Tweet(int time, int id) { this.time = time; this.id = id; }
    }
    private static class Node {
        int time;
        int tweetId;
        int userId;
        int idx; // index in user's tweet list (newest at end)
        Node(int time, int tweetId, int userId, int idx) {
            this.time = time; this.tweetId = tweetId; this.userId = userId; this.idx = idx;
        }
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
        PriorityQueue<Node> maxHeap = new PriorityQueue<>((a, b) -> b.time - a.time);
        // helper to push latest tweet of a user
        BiConsumer<Integer, PriorityQueue<Node>> pushLatest = (uid, heap) -> {
            List<Tweet> list = tweets.get(uid);
            if (list != null && !list.isEmpty()) {
                int i = list.size() - 1; // newest at end
                Tweet t = list.get(i);
                heap.offer(new Node(t.time, t.id, uid, i));
            }
        };
        pushLatest.accept(userId, maxHeap);
        for (int followee : followees.getOrDefault(userId, Collections.emptySet())) {
            pushLatest.accept(followee, maxHeap);
        }
        List<Integer> res = new ArrayList<>();
        while (!maxHeap.isEmpty() && res.size() < 10) {
            Node cur = maxHeap.poll();
            res.add(cur.tweetId);
            if (cur.idx > 0) {
                int nextIdx = cur.idx - 1;
                Tweet nextTweet = tweets.get(cur.userId).get(nextIdx);
                maxHeap.offer(new Node(nextTweet.time, nextTweet.id, cur.userId, nextIdx));
            }
        }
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
