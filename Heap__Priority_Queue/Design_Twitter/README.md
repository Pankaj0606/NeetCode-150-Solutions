# Design Twitter – Interview Guide

## Problem Statement
Design a simplified version of Twitter. Implement the following functionalities:

1. **postTweet(userId, tweetId)** – Compose a new tweet.
2. **getNewsFeed(userId)** – Retrieve the 10 most recent tweet IDs in the user's news feed. Each item in the news feed must be posted by **the user herself** or **by users she follows**. Tweets must be ordered from most recent to least recent.
3. **follow(followerId, followeeId)** – The follower starts following the followee.
4. **unfollow(followerId, followeeId)** – The follower stops following the followee. (A user cannot unfollow herself.)

The system should support a large number of users and tweets while keeping the operations efficient.

---

## Core Challenges
- **Merging multiple tweet streams** (the user’s own tweets + tweets of all followees) while keeping only the most recent 10.
- **Balancing time vs. space** – storing timestamps, follow relationships, and possibly pre‑computed structures.
- **Handling edge cases** such as self‑follow, duplicate follows, and users with no tweets.

---

## Approaches
We present three progressive solutions for **both C++ and Java**.

### 1️⃣ Brute‑Force Approach
**Idea** – Keep a list of all tweets per user. For `getNewsFeed`, collect *all* tweets from the user and every followee, sort them by timestamp, and return the first 10.

**Complexities**
- `postTweet` – **O(1)**
- `follow / unfollow` – **O(1)**
- `getNewsFeed` – **O(T log T)** where *T* is the total number of tweets from the user + followees.
- **Space** – O(total tweets + follow relationships)

**Why it’s a baseline** – It’s simple, easy to code, and demonstrates the core data structures (hash maps for follows, vectors for tweets).

---

### 2️⃣ Better (Intermediate) Approach – Heap Merge
**Idea** – Each user stores her tweets in a **vector ordered by decreasing timestamp**. For `getNewsFeed` we perform a *k‑way merge* using a **max‑heap** (priority queue) where *k* = number of followees + 1.

Steps for `getNewsFeed`:
1. Push the most recent tweet of each relevant user onto the heap (key = timestamp).
2. Repeatedly pop the top tweet, add its `tweetId` to the result, and push the next older tweet from the same user.
3. Stop after extracting 10 tweets.

**Complexities**
- `postTweet` – **O(1)**
- `follow / unfollow` – **O(1)**
- `getNewsFeed` – **O(10 · log k)** (effectively O(log k) because we stop after 10 pops)
- **Space** – O(k) for the heap.

**Why it’s better** – We never sort the whole combined list; we only look at the most promising candidates, giving a huge speed‑up when a user follows many active accounts.

---

### 3️⃣ Optimal Approach – Bounded Min‑Heap (size = 10)
**Idea** – Instead of a max‑heap that may contain many entries, maintain a **min‑heap of size at most 10** while scanning the tweet streams. For each tweet we encounter (still iterating over each followee’s list), we:
- Insert it into the heap if the heap has < 10 elements.
- Otherwise, compare with the smallest (root). If the new tweet is newer, pop the root and insert the new tweet.

Because each user’s tweet list is already sorted, we can stop scanning a list once its current tweet is older than the smallest element in the heap.

**Complexities**
- `postTweet` – **O(1)**
- `follow / unfollow` – **O(1)**
- `getNewsFeed` – **O(k · log 10) ≈ O(k)** (k = number of followees + 1)
- **Space** – O(10) for the heap + O(k) for pointers.

**Why it’s optimal** – The heap never grows beyond 10, guaranteeing deterministic, tiny memory usage and linear time in the number of followees, which is the theoretical lower bound for this problem.

---

## Transitioning From Brute‑Force to Optimal in an Interview
1. **Start with the obvious** – Explain the naïve collection‑and‑sort method. Show you understand the baseline.
2. **Identify the bottleneck** – Sorting *all* tweets is costly; the real work is merging *k* sorted streams.
3. **Introduce a heap** – A max‑heap lets you merge efficiently (k‑way merge). Mention that you only need the top 10, so you can stop early.
4. **Refine further** – Point out that the heap can be bounded to size 10, turning the algorithm into a bounded min‑heap scan, which reduces both time and auxiliary space.
5. **Discuss trade‑offs** – Mention constant‑factor overhead of heap operations vs. simplicity, and why the bounded heap is usually preferred in production.

---

## Edge Cases Interviewers Love to Test
| Edge case | Why it matters | Expected handling |
|-----------|----------------|-------------------|
| User follows no one (including herself) | `getNewsFeed` should still return her own tweets. | Initialise follow set with the user itself or treat self‑tweets separately. |
| Unfollow a non‑existent relationship | Should be a no‑op, not an error. | Guard with `if (followees[follower].count(followee)) …`. |
| Re‑following the same user multiple times | Should not create duplicate entries. | Use a `unordered_set`/`HashSet` for followees. |
| Posting a huge number of tweets (e.g., 10⁶) | Guarantees your data structures scale. | Store only timestamp + id; never copy whole vectors. |
| Getting news feed when there are fewer than 10 tweets total | Return whatever is available. | Stop when heap empties or result size reaches 10. |

---

## Mock Interview Follow‑up Q&A
**Q1:** *Can we improve `postTweet` to be O(log n) instead of O(1)?*  
**A:** Not necessary – O(1) is already optimal. Making it slower would only complicate the design.

**Q2:** *What if we need to support “delete tweet” operation?*  
**A:** We would need a secondary map from `tweetId` to its owner and timestamp, and lazily skip deleted tweets during `getNewsFeed` (or use a balanced BST per user). This adds O(log m) overhead where *m* is tweets per user.

**Q3:** *How would you scale this design to billions of users and tweets?*  
**A:** Move data to distributed stores: user‑follow graph in a key‑value store, tweets in a time‑ordered log (e.g., Kafka). Use sharding by userId, and pre‑compute fan‑out caches for high‑traffic users.

**Q4:** *Why do we store timestamps instead of using the tweetId order?*  
**A:** Tweet IDs are not guaranteed to be monotonic across users. A global, ever‑increasing timestamp gives a total order needed for correct merging.

---

## Summary
- **Brute‑Force** – simple but O(T log T).
- **Heap Merge** – O(10 log k) by merging k sorted streams.
- **Bounded Min‑Heap** – O(k) time, O(1) extra space, the practical optimal solution.

Armed with these three implementations and the interview narrative, you can confidently tackle the “Design Twitter” problem in any FAANG interview.

---

*Happy coding!*
