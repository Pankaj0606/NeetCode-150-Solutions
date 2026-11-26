# N-Queens Problem

## Problem Statement
Place `n` queens on an `n×n` chessboard such that no two queens attack each other. Return all distinct solutions where each solution is a list of strings representing the board (`'Q'` for a queen, `'.'` for empty).

## Core Challenges
* Exponential search space – naive enumeration is `O(n^n)`.
* Need to enforce three constraints: **column**, **major diagonal**, **minor diagonal**.
* Interviewers love to see how you prune the search space and how you reason about bit‑level optimizations.

---

## Approaches
### 1️⃣ Brute‑Force (Worst‑Case)
* Generate every possible placement (`n` choices per row → `n^n` configurations).
* After a full board is built, validate the three constraints.
* **Time:** `O(n^n * n)` (validation scans `O(n^2)` per board). **Space:** `O(n^2)` for storing results + `O(n)` recursion stack.

### 2️⃣ Backtracking with Early Pruning (Intermediate)
* Place queens row‑by‑row.
* Keep three boolean arrays: `col[n]`, `diag1[2n]` (row+col), `diag2[2n]` (row‑col+n).
* Before recursing, check if the current column/diagonals are free → prune invalid branches early.
* **Time:** Roughly `O(n!)` (much smaller than `n^n`). **Space:** `O(n)` for helper arrays + recursion stack.

### 3️⃣ Bitmask Backtracking (Optimal)
* Represent columns and diagonals as integers (bit masks). For `n ≤ 32` a single `int`/`long` suffices.
* At each recursion compute `available = (~(cols|diag1|diag2)) & ((1<<n)-1)`.
* Iterate over set bits using `p = available & -available` (lowest‑bit trick).
* **Time:** `O(n!)` with a very low constant factor; practically the fastest for `n ≤ 14` (LeetCode limit).
* **Space:** `O(n)` recursion depth, only a few integers.

---

## Interview Narrative: From Brute‑Force to Optimal
1. **Start with the obvious:** “Try every placement and filter at the end.” Show the brute‑force code – it’s simple and demonstrates understanding of the constraints.
2. **Identify the bottleneck:** The validation after a full board is costly. Explain that we can reject invalid partial boards early.
3. **Introduce helper structures:** Columns and diagonals can be tracked while building the board, turning the validation into `O(1)` per placement.
4. **Push further – bit manipulation:** Since the helper structures are just boolean flags, they map naturally to bits. Bitmasking reduces memory and speeds up the inner loop dramatically.
5. **Wrap up:** Mention trade‑offs (bitmask works up to 32‑bit ints, but the algorithmic idea extends to 64‑bit or arbitrary‑precision if needed).

---

## Edge Cases Interviewers Love
| n | Reason |
|---|--------|
| `1` | Trivial – single solution `[["Q"]]`.
| `2` or `3` | No solution – candidate must return empty list, not `null`.
| `4` | First non‑trivial board; good to verify diagonal logic.
| Large `n` (e.g., `14`) | Tests efficiency of the optimal bitmask solution.

---

## Mock Interview Follow‑up Q&A
**Q1:** *Why does the backtracking solution have `O(n!)` time complexity?*  
**A:** We place one queen per row. The first row has `n` choices, the second at most `n‑1` (one column is taken), the third at most `n‑2`, etc. Multiplying gives `n!`. Pruning may reduce the actual count, but the worst‑case bound remains `n!`.

**Q2:** *Can we solve N‑Queens for `n > 32` with bitmasking?*  
**A:** Yes, by using `long` (`64` bits) up to `n=64` or `java.math.BigInteger` for arbitrary `n`. The core idea – treat each column/diagonal as a bit – stays the same.

**Q3:** *How would you modify the algorithm to count solutions instead of enumerating them?*  
**A:** Replace the result‑building step with a simple counter increment when `row == n`. This saves memory and speeds up the optimal version.

**Q4:** *Is there a known closed‑form formula for the number of solutions?*  
**A:** No closed‑form is known; the sequence is known (OEIS A000170) and must be computed algorithmically.

---

## Summary
* Start with brute‑force to show baseline understanding.
* Refine to classic backtracking with column/diagonal arrays – the go‑to interview solution.
* Push further with bitmasking for the fastest, most elegant implementation.
* Be ready to discuss edge cases, complexity, and extensions (count‑only, larger `n`).
