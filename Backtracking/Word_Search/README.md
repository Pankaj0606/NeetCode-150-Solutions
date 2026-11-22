# Word Search – Interview Guide

## Problem Statement
Given a 2D board of characters and a string `word`, return `true` if the word exists in the grid.
The word can be constructed from letters of sequentially adjacent cells, where **adjacent** cells are horizontally or vertically neighboring. The same cell may **not** be used more than once.

```
Input: board = [["A","B","C","E"],
                ["S","F","C","S"],
                ["A","D","E","E"]], word = "ABCCED"
Output: true
```

### Core Challenges
1. **Backtracking** – we need to explore all possible paths while respecting the *no‑reuse* rule.
2. **State management** – keep track of visited cells efficiently.
3. **Pruning** – stop exploring a branch as soon as it cannot possibly lead to a solution.
4. **Space vs. Time trade‑offs** – a naïve implementation can blow up both time (exponential) and space (extra visited matrix copies).

---

## Approaches
### 1️⃣ Brute‑Force (DFS with fresh visited copy each recursion)
* For every cell that matches `word[0]` we start a depth‑first search.
* At each recursive call we **copy** the whole `visited` matrix and mark the current cell as visited.
* This leads to `O(m·n·4^L)` time (where `L` = word length) and `O(m·n·L)` space because of the copies.

### 2️⃣ Better (DFS with in‑place marking)
* Instead of copying a `visited` matrix we **temporarily overwrite** the board cell (e.g., set it to `'#'`).
* After exploring all four directions we **restore** the original character.
* Time stays `O(m·n·4^L)` (worst case) but space drops to `O(L)` – only the recursion stack.

### 3️⃣ Optimal (DFS with early pruning & direction ordering)
* The in‑place marking from the *Better* approach is already optimal for a single word.
* We add two tiny but interview‑worthy optimizations:
  1. **Early length check** – if the total number of cells is less than `L` we return `false` immediately.
  2. **Direction ordering** – try the direction that matches the next character first (optional, but shows thought process).
* Complexity: **Time** `O(m·n·4^L)` worst‑case, **Space** `O(L)`.

---

## Transition Narrative (Brute → Optimal)
1. **Start with the obvious** – iterate over every cell and launch a DFS.
2. **Identify the bottleneck** – copying a `visited` matrix on every call is costly.
3. **Propose in‑place marking** – mutate the board temporarily; this removes the need for extra memory.
4. **Add cheap pruning** – check board size vs. word length, maybe count character frequencies to reject impossible cases early.
5. **Explain why further optimizations (e.g., Trie) are unnecessary** for a *single* word, keeping the solution simple and clean.

---

## Edge Cases Interviewers Love
| Edge case | Why it matters |
|-----------|----------------|
| `word` length = 1 | Guarantees we handle the base case without recursion. |
| Board size = 1×1 | Same as above, but also tests in‑place restore logic. |
| Repeated characters (e.g., board filled with `'A'` and word = `'AAAAA'`) | Forces the algorithm to correctly backtrack and not reuse cells. |
| Word longer than total cells | Should be rejected instantly. |
| Word requiring a “snake” path that revisits a row/column | Checks proper visited handling. |

---

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve this with BFS instead of DFS?*  
**A:** BFS would need to store the entire path state (visited cells) for each node, exploding memory. DFS with backtracking naturally fits the “use‑once” constraint.

**Q2:** *What if we have to search **multiple** words?*  
**A:** Build a **Trie** of all words and run a single DFS that walks the Trie, reporting matches on‑the‑fly – reduces the overall complexity dramatically.

**Q3:** *How would you handle a board that is mutable (e.g., you cannot change characters)?*  
**A:** Use a separate `boolean[][] visited` matrix. The time stays the same, but space becomes `O(m·n)` instead of `O(L)`.

**Q4:** *Is there a way to guarantee better than `4^L` in the worst case?*  
**A:** Not for a single arbitrary word on an arbitrary board; the problem is NP‑complete. Pruning and early checks only improve average‑case performance.

---

## TL;DR
* **Brute‑Force:** copy visited matrix → high space.
* **Better:** in‑place marking → `O(L)` space.
* **Optimal:** in‑place + cheap pruning → same asymptotic but interview‑ready.
* Be ready to discuss why a Trie is overkill for a single word and how you’d extend the solution for many words.

---

**Happy coding!**
