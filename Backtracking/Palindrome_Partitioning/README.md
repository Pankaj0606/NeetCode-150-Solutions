# Palindrome Partitioning – Interview Guide

## Problem Statement
Given a string `s`, partition `s` such that every substring of the partition is a palindrome. Return **all** possible palindrome partitioning of `s`.

**Example**
```
Input: "aab"
Output: [["a","a","b"],["aa","b"]]
```

## Core Challenges
1. **Enumerating all partitions** – the solution space is exponential (≈ 2ⁿ).  
2. **Palindrome checking** – naïvely checking each substring costs O(n) and can dominate the runtime.  
3. **Balancing readability and performance** – interviewers love to see a clean back‑tracking skeleton that you then optimise.

---
## Approaches
### 1️⃣ Brute‑Force Backtracking (O(n·2ⁿ) time, O(n) extra space)
* Generate every possible cut‑set via recursion.
* For each candidate substring call a **linear** `isPalindrome` check.
* No preprocessing – the palindrome test is repeated many times.

### 2️⃣ Backtracking + Pre‑computed Palindrome DP (O(n·2ⁿ) time, O(n²) space)
* Pre‑compute a `dp[i][j]` table where `dp[i][j]` is true iff `s[i..j]` is a palindrome.
* The back‑track now queries `dp` in O(1), eliminating the repeated O(n) scans.
* Still exponential because we must enumerate all partitions, but the constant factor drops dramatically.

### 3️⃣ Optimal Backtracking (same asymptotic bound, best practical performance)
* The DP‑backtrack from approach 2 is already optimal for this problem – you cannot beat the 2ⁿ enumeration requirement.
* Minor tweaks that interviewers appreciate:
  * Build the DP table **once** (O(n²)).
  * Pass the current path by reference and backtrack in‑place to avoid extra copies.
  * Use `reserve` on vectors (C++) or `ArrayList` pre‑allocation (Java) to shave a few nanoseconds.

---
## Complexity Summary
| Approach | Time Complexity | Space Complexity |
|----------|----------------|-----------------|
| Brute‑Force | O(n·2ⁿ) (palindrome check O(n) per node) | O(n) recursion stack + O(n) for current path |
| DP‑Backtrack (Better) | O(n·2ⁿ) (DP lookup O(1)) | O(n²) DP table + O(n) recursion |
| Optimal (DP‑Backtrack) | O(n·2ⁿ) (tight constant) | O(n²) DP + O(n) recursion |

---
## How to Walk the Interviewer Through the Evolution
1. **Start with the obvious** – “I’ll generate every cut‑set and test each piece for palindrome.” Write the back‑track skeleton and a helper `isPalindrome`.
2. **Identify the bottleneck** – the palindrome test runs O(n) for every substring, leading to O(n²·2ⁿ) in practice.
3. **Introduce DP** – pre‑compute all palindrome substrings in O(n²) once, then the back‑track becomes O(1) per check.
4. **Explain optimality** – the exponential factor is unavoidable because the output size itself is exponential. The DP‑backtrack therefore matches the lower bound.
5. **Optional micro‑optimisations** – mention `reserve`, iterative DP fill order, and avoiding string copies.

---
## Edge‑Case Checklist (Interviewers love these)
| Edge case | Why it matters |
|-----------|----------------|
| Empty string `""` | Should return `[[]]` (one partition with zero parts). |
| All characters identical, e.g., `"aaaa"` | Maximum number of partitions – tests exponential blow‑up handling. |
| No palindrome longer than 1, e.g., `"abcde"` | Forces the algorithm to return only single‑character partitions. |
| Long string (≈ 20‑30 chars) with mixed palindromes | Checks both DP correctness and back‑track pruning. |
| Non‑ASCII / Unicode characters | Ensure `isPalindrome` works on any `char` (C++) or `char`/`String` (Java). |

---
## Mock Interview Follow‑up Q&A
**Q1.** *Can we use memoisation to avoid recomputing the same sub‑problems?*  
**A:** The back‑track already re‑uses the DP table for palindrome checks. Memoising the *list of partitions* for a given start index would require storing huge result sets and does not improve asymptotic complexity; it also adds overhead.

**Q2.** *What if we only needed the **minimum** number of cuts?*  
**A:** That becomes the classic “Palindrome Partitioning II” problem, solvable in O(n²) DP without enumeration.

**Q3.** *How would you adapt the solution for streaming input where the string is not fully known upfront?*  
**A:** You’d need an online palindrome detection structure (e.g., Palindromic Tree/Eertree) combined with incremental back‑tracking, which is far more complex and beyond the scope of this problem.

**Q4.** *Is there a way to parallelise the enumeration?*  
**A:** Yes – each top‑level cut can be processed in a separate thread because sub‑problems are independent. Care must be taken to merge results thread‑safely.

---
## TL;DR
*Start with plain back‑tracking, spot the O(n) palindrome check, replace it with an O(1) DP lookup, and you have the optimal solution for this exponential‑output problem.*

---
---
