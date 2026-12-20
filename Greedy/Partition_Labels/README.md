# Partition Labels – Interview Guide

## Problem Statement
Given a string `S` of lowercase English letters, partition it into as many parts as possible so that each letter appears in **exactly one** part. Return a list of integers representing the size of each part.

**Example**
```
Input:  "ababcbacadefegdeffgaba"
Output: [9,7,8]
Explanation: The partition is "ababcbaca", "defegde", "ffgaba".
```

## Core Challenges
1. **Global character constraints** – a character may appear far apart; the whole interval between its first and last occurrence must stay in the same partition.
2. **Finding the maximal number of partitions** – we must cut **as early as possible** while still respecting the above constraint.
3. **Balancing clarity and optimality** – interviewers love to see a clear progression from a naïve exponential solution to the linear‑time greedy solution.

---

## Approaches
### 1️⃣ Brute‑Force (Exponential)
*Idea*: Try every possible way to cut the string, verify the “no‑duplicate‑across‑parts” rule, and return the first valid partition.
*Implementation*: Recursive back‑tracking that, for each start index, tries every end index that could close a part (checking the condition on‑the‑fly). The verification itself may scan the whole string, leading to **O(2ⁿ·n)** time.
*Space*: Call‑stack depth `O(n)` plus temporary containers.

### 2️⃣ Better / Intermediate (Quadratic)
*Idea*: For each new part, scan forward to find the farthest last occurrence of any character seen so far. This is the classic “extend‑the‑window” idea but we recompute the last occurrence by scanning the remainder of the string each time.
*Implementation*: Two nested loops – outer loop starts a new part, inner loop expands the current part by looking at every character from the current start to the current end and updating `end = max(end, lastPos(ch))` where `lastPos(ch)` is obtained by a linear scan of the whole string.
*Complexity*: **O(n²)** time, **O(1)** extra space.

### 3️⃣ Optimal (Linear Greedy)
*Idea*: Pre‑compute the **last index** of every character (26 letters). Then make a single pass, maintaining a running `end` that is the farthest last‑occurrence of any character seen in the current window. When the current index reaches `end`, we can safely cut.
*Implementation*: 
1. Build `last[26]` in one pass.
2. Iterate `i` from `0` to `n‑1`, update `end = max(end, last[s[i]-'a'])`.
3. When `i == end`, record `end‑start+1` and move `start = i+1`.
*Complexity*: **O(n)** time, **O(1)** extra space.

---

## Explaining the Transition in an Interview
1. **Start with the definition** – “We need each character confined to a single part.”
2. **Brute‑Force** – Show the exponential back‑tracking to prove you understand the exhaustive search space.
3. **Identify the bottleneck** – The repeated global scans for “last occurrence”.
4. **Introduce pre‑processing** – Explain that the last occurrence of each character is static, so we can compute it once.
5. **Greedy justification** – As we sweep, the moment we have seen all characters whose last occurrence lies inside the current window, we can close the partition – no future character can force us to extend it.
6. **Conclude with optimal code** – Highlight O(n) time and O(1) space.

---

## Edge Cases Interviewers Love
| Edge case | Why it matters |
|-----------|----------------|
| Empty string `""` | Should return `[]` – handles base case. |
| All identical characters, e.g., `"aaaa"` | Only one partition, size = length. |
| All unique characters, e.g., `"abcd"` | Every character can be its own partition. |
| Long string (10⁵) with repeating patterns | Proves your solution is truly linear and fits constraints. |
| Characters with far‑apart occurrences, e.g., `"abca"` | Forces the algorithm to extend the window correctly. |

---

## Mock Interview Follow‑up Q&As
**Q1:** *Can we solve this with a stack?*  
**A:** A stack isn’t natural here because we need the *global* last occurrence, not a LIFO relationship. The greedy window approach is simpler and optimal.

**Q2:** *What if the alphabet size isn’t fixed (e.g., Unicode)?*  
**A:** Use a hash map (`unordered_map<char,int>` in C++ or `Map<Character,Integer>` in Java) to store last positions. Complexity stays O(n) but space becomes O(k) where `k` is the number of distinct characters.

**Q3:** *How would you modify the algorithm to also return the actual substrings, not just lengths?*  
**A:** Keep the start index of each partition; when we cut, `s.substr(start, end-start+1)` gives the substring. The logic for cutting remains unchanged.

**Q4:** *Is the greedy choice always optimal? Why can we’t get a larger number of partitions by delaying a cut?*  
**A:** The greedy cut occurs exactly when the current window already contains the last occurrence of every character inside it. Any later cut would merge this window with the next one, reducing the total number of parts. Hence cutting at the earliest possible point maximizes the count.

---

## TL;DR
* Brute‑Force: exponential back‑tracking – good for demonstrating thought process.
* Better: O(n²) window expansion with on‑the‑fly last‑position scans.
* Optimal: O(n) greedy using pre‑computed last indices.
* Remember to discuss edge cases and justify why the greedy cut is optimal.
