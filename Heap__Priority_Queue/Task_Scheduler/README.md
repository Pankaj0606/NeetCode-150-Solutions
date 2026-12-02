# Task Scheduler – Interview Guide

## Problem Statement
You are given a char array `tasks`, where each element represents a CPU task. The CPU can execute **one** task per unit of time. Identical tasks must be separated by at least `n` units of time (the *cool‑down* period). If the CPU is idle because no task can be executed, it still consumes one unit of time.

Return the **minimum** number of time units required to finish all tasks.

### Core Challenges
1. **Balancing high‑frequency tasks** – the most frequent task dictates the overall shape of the schedule.
2. **Handling idle slots** – we may need to insert idle periods when no task is eligible.
3. **Choosing the right data structure** – a naïve approach quickly becomes O(N²); a heap gives O(N log k) and a counting‑array gives O(N).

---

## Approaches
### 1️⃣ Brute‑Force (Greedy with Re‑Sorting) – `O(N²)` time, `O(1)` extra space
* Count frequencies.
* Repeatedly sort the frequency list (size ≤ 26) and schedule the first `n+1` tasks (or idle) each round.
* Continue until all frequencies drop to zero.

**Why it works:** Sorting each round guarantees we always pick the currently most frequent tasks, but the repeated sort makes it quadratic in the number of rounds.

### 2️⃣ Better (Heap / Priority Queue) – `O(N log k)` time, `O(k)` space
* `k` = number of distinct tasks (≤ 26).
* Push all frequencies into a max‑heap.
* In each cycle of length `n+1`:
  * Pop the top element, execute it (decrease count).
  * Store any still‑positive counts in a temporary list.
  * After the cycle, push the temporary list back into the heap.
* If the heap becomes empty before the cycle ends, the remaining slots are idle.

**Why it works:** The heap always gives the task with the highest remaining count in `O(log k)`. The cycle length guarantees the cool‑down constraint.

### 3️⃣ Optimal (Counting + Math) – `O(N)` time, `O(1)` space
* Count frequencies using an array of size 26.
* Let `maxFreq` be the highest frequency and `maxCount` the number of tasks that have this frequency.
* The ideal schedule length is:
  ```
  (maxFreq - 1) * (n + 1) + maxCount
  ```
* The answer is the **maximum** between this formula and the total number of tasks (because we can always schedule without idle if tasks are enough to fill the gaps).

**Why it works:** The most frequent tasks create `maxFreq‑1` full blocks of size `n+1`. The `maxCount` tasks occupy the last block. Any extra tasks can be placed into idle slots, eliminating them when possible.

---

## Transitioning in an Interview
1. **Start with the obvious:** “If we always pick the most frequent task, we can sort the frequencies each round.” Explain the O(N²) cost.
2. **Identify the bottleneck:** The repeated sorting of a small list. Suggest a data structure that gives *max* in logarithmic time – a heap.
3. **Push further:** Notice the frequency range is bounded (26 letters). We can replace the heap with a fixed‑size counting array and derive a direct formula, achieving O(N).
4. **Summarize:** Brute → Heap → Counting‑Formula, each step reduces time/space while preserving correctness.

---

## Edge Cases Interviewers Love
| Edge case | Why it matters | Expected behaviour |
|-----------|----------------|--------------------|
| `n = 0` | No cool‑down, answer = `tasks.size()` | Direct return of `tasks.size()` |
| All tasks identical | Largest possible idle time | `(tasks.size() - 1) * (n + 1) + 1` |
| Many distinct tasks, small `n` | No idle slots needed | Answer = `tasks.size()` |
| `tasks` length = 1 | Trivial base case | `1` |
| `n` larger than number of distinct tasks | Forces many idle slots | Formula handles it correctly |

---

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve the problem without extra space?*  
**A:** The optimal O(N) solution uses a fixed‑size array of 26 integers, which is O(1) extra space relative to input size.

**Q2:** *What if tasks are not limited to 26 letters?*  
**A:** The heap solution works for any alphabet size (`k` distinct tasks) with `O(N log k)` time and `O(k)` space. The counting‑formula can be adapted by using a hash‑map to find `maxFreq` and `maxCount`.

**Q3:** *How would you modify the algorithm to also output the actual schedule (including idle slots)?*  
**A:** Use the heap approach and build a vector of chars/`'_'` for idle during each cycle. The brute‑force version already constructs the schedule implicitly.

**Q4:** *Is the greedy choice (always pick the most frequent available task) provably optimal?*  
**A:** Yes. By Hall’s theorem / exchange argument: any optimal schedule can be transformed to one that schedules a highest‑frequency task as early as possible without increasing the total length.

---

**Happy coding!**
