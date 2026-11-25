# Letter Combinations of a Phone Number

## Problem Statement
Given a string containing digits from **2-9** inclusive, return all possible letter combinations that the number could represent. The mapping of digits to letters is the same as on the telephone buttons:
```
2 -> abc
3 -> def
4 -> ghi
5 -> jkl
6 -> mno
7 -> pqrs
8 -> tuv
9 -> wxyz
```
Return the answer in **any order**.

### Core Challenges
1. **Variable branching factor** – digits `7` and `9` map to 4 letters, others map to 3.
2. **Exponential output size** – for `n` digits the answer size is `∏_{i=1}^{n} letters(d_i)` (max `4^n`).
3. **Choosing a representation** – recursive backtracking vs. iterative BFS vs. naive string concatenation each step.
4. **Edge‑case handling** – empty input, digits containing `0`/`1` (which map to no letters) – LeetCode guarantees only `2‑9`.

---

## Approaches
### 1️⃣ Brute‑Force (Recursive with New String on Every Call)
```cpp
vector<string> backtrack(string digits, int idx, string path) {
    if (idx == digits.size()) return {path};
    vector<string> res;
    for (char c : mapping[digits[idx] - '2']) {
        auto sub = backtrack(digits, idx + 1, path + c); // creates a new string each recursion
        res.insert(res.end(), sub.begin(), sub.end());
    }
    return res;
}
```
* **Time:** `O(4^n * n)` – every combination is built, and each concatenation copies `O(n)` characters.
* **Space:** `O(4^n * n)` for the result + recursion stack `O(n)`.
* **Why it’s *brute*?** The repeated allocation of `path + c` makes it the least efficient among the three.

---
### 2️⃣ Better (Classic Backtracking with In‑Place Mutation)
```cpp
void dfs(int idx, const string& digits, string& cur, vector<string>& ans) {
    if (idx == digits.size()) { ans.push_back(cur); return; }
    for (char c : mapping[digits[idx] - '2']) {
        cur.push_back(c);
        dfs(idx + 1, digits, cur, ans);
        cur.pop_back(); // backtrack without extra allocation
    }
}
```
* **Time:** `O(4^n * n)` – each combination is still visited, but we avoid the extra `O(n)` copy per step.
* **Space:** `O(4^n * n)` for output + `O(n)` recursion stack.
* **Improvement:** Mutating a single `string` reduces heap churn and is the pattern interviewers love to see.

---
### 3️⃣ Optimal (Iterative BFS / Queue Building)
```cpp
vector<string> bfs(const string& digits) {
    vector<string> ans = {""};
    for (char d : digits) {
        vector<string> next;
        const string& letters = mapping[d - '2'];
        for (const string& prefix : ans) {
            for (char c : letters) {
                next.push_back(prefix + c);
            }
        }
        ans.swap(next);
    }
    return ans;
}
```
* **Time:** `O(4^n * n)` – same asymptotic bound (you cannot beat the output size), but we avoid recursion overhead and keep the algorithm cache‑friendly.
* **Space:** `O(4^n * n)` for the result + `O(4^{n-1} * n)` temporary vector (which is at most the size of the final answer).
* **Why “optimal”?** In practice it runs faster on large inputs because it uses simple loops and pre‑allocates only what is needed.

---
## Transition Narrative (Interview Flow)
1. **Start with the brute‑force idea** – “For each digit, try every possible letter and build strings recursively.”
2. **Identify the inefficiency** – each recursive call creates a brand‑new string (`path + c`). This leads to many allocations.
3. **Introduce backtracking** – keep a mutable `StringBuilder`/`std::string`, push a character, recurse, then pop. This eliminates the per‑call copy.
4. **Discuss recursion limits** – depth is at most 10 (LeetCode constraint), but some interviewers may still ask for an iterative solution.
5. **Present the BFS/queue version** – “We can treat the problem as a level‑order traversal of a 4‑ary tree.” This shows you can think both recursively and iteratively.
6. **Conclude with complexity** – all three are `O(4^n * n)` time because you must generate every combination; the differences are constant‑factor optimizations.

---
## Edge‑Cases Interviewers Love
| Input | Expected Output | Reason |
|-------|----------------|--------|
| `""` | `[]` (or `[]` in C++/Java) | No digits → no combinations.
| `"2"` | `["a","b","c"]` | Single digit, smallest non‑empty case.
| `"23"` | 9 combos | Verifies handling of two‑digit branching.
| `"79"` | 16 combos | Checks the 4‑letter mapping on both digits.
| Very long string (e.g., 10 digits) | `4^10 = 1,048,576` combos | Tests memory limits and confirms you’re not using exponential extra space beyond the result.

---
## Mock Interview Follow‑up Q&A
**Q1.** *Can we reduce the time complexity below `O(4^n)`?*  
**A:** No. The output itself can be `4^n` strings, so any algorithm must at least touch each character of each output, giving a lower bound of `Ω(4^n * n)`.

**Q2.** *What if the input may contain `0` or `1`?*  
**A:** Those digits map to an empty set. The cleanest handling is to return an empty vector immediately if any such digit appears, because no valid letter can be formed.

**Q3.** *How would you parallelize this?*  
**A:** The tree is naturally divisible – each child of the root can be processed independently. Spawn a thread for each first‑level letter (max 4 threads) and run the backtracking inside each thread.

**Q4.** *Can we generate the combinations in lexicographic order without sorting afterwards?*  
**A:** Yes. Both the recursive backtracking and the BFS approach iterate letters in the order they appear in the mapping, which yields lexicographic order because we always expand the leftmost digit first.

---
## Summary
* All three implementations share the same asymptotic complexity – you cannot beat the output size.
* The **brute‑force** version is conceptually simple but wasteful due to string copies.
* The **backtracking** version is the go‑to interview answer: clear, constant‑space recursion, and easy to explain.
* The **iterative BFS** version removes recursion overhead and is often the fastest in practice.
* Knowing the trade‑offs and being able to articulate the progression demonstrates strong problem‑solving maturity.
