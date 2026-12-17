# Gas Station Problem

## Problem Statement
You are given two integer arrays `gas` and `cost` of length `n`. Starting at a gas station `i`, you fill up `gas[i]` liters of gasoline, then travel to the next station `(i + 1) % n` consuming `cost[i]` liters. Return the starting gas station's index if you can travel around the circuit once in the clockwise direction, otherwise return `-1`. If there exists a solution, it is guaranteed to be unique.

## Core Challenges
* **Circular nature** – the route wraps around, so indices must be handled modulo `n`.
* **Feasibility check** – you must guarantee that the total gas is at least the total cost; otherwise no solution exists.
* **Finding the correct start** – a naïve check of every start leads to O(n²) time, which is too slow for large inputs.

## Approaches
### 1️⃣ Brute‑Force (O(n²) time, O(1) space)
For each possible start index, simulate the trip. If at any point the tank becomes negative, this start is invalid. Continue until a valid start is found or all have been tried.

**Pros**: Simple, easy to explain.
**Cons**: Quadratic time – will time‑out for `n` up to 10⁵.

### 2️⃣ Better / Intermediate Optimization (O(n) time, O(1) space)
* Keep a running `tank` that represents the current fuel balance while scanning stations linearly.
* If `tank` drops below zero at station `i`, any start between the previous candidate and `i` cannot work, so we move the candidate start to `i + 1` and reset `tank`.
* Simultaneously accumulate a `total` balance. After the loop, if `total < 0` there is no solution.

This is the classic greedy solution that runs in a single pass.

**Pros**: Linear time, constant extra space, easy to implement.
**Cons**: Requires the insight that a failure at `i` invalidates all starts before `i`.

### 3️⃣ Optimal / Greedy (O(n) time, O(1) space)
The “better” approach *is* the optimal greedy solution. For completeness we present it as a separate implementation that first checks the global feasibility (`sum(gas) >= sum(cost)`) and then performs the same single‑pass greedy scan.

**Pros**: Same optimal complexity, explicit feasibility check makes the reasoning clearer.
**Cons**: None – this is the best you can do.

## Complexity Analysis
| Approach | Time Complexity | Space Complexity |
|----------|----------------|-----------------|
| Brute‑Force | O(n²) | O(1) |
| Better / Intermediate | O(n) | O(1) |
| Optimal Greedy | O(n) | O(1) |

## How to Explain the Transition in an Interview
1. **Start with the brute‑force** – show the simulation for each start, point out the O(n²) blow‑up.
2. **Identify the bottleneck** – the repeated work when the tank goes negative.
3. **Introduce the cumulative sum idea** – while scanning, keep track of the current surplus. When it becomes negative, you know *none* of the stations you have passed can be a valid start because you would have run out of gas before reaching the failure point.
4. **Reset and move the candidate** – set the next station as the new start and reset the tank. This eliminates the need to re‑evaluate earlier stations.
5. **Add the global feasibility check** – if total gas < total cost, no start works, and you can return `-1` immediately.
6. **Conclude with the greedy proof** – argue that the algorithm visits each station at most twice (once in the cumulative scan, once implicitly when resetting), yielding O(n).

## Edge Cases Interviewers Love to Test
| Edge case | Why it matters |
|-----------|----------------|
| `gas = [0]`, `cost = [0]` | Minimal input, answer should be `0`.
| `gas = [5,1,2,3,4]`, `cost = [4,4,1,5,1]` | Valid start is not the first index.
| `gas = [2,3,4]`, `cost = [3,4,3]` | No possible start – total gas < total cost.
| Large `n` (10⁵) with alternating large/small values | Ensures O(n) solution passes time limits.
| All stations have exactly enough gas (`gas[i] == cost[i]`) | Any index works; algorithm should return `0`.

## Mock Interview Follow‑up Q&As
**Q1:** *Can we solve this problem with binary search?*  
**A:** Not directly, because the feasibility condition is not monotonic with respect to the start index. Greedy works because of the circular cumulative‑sum property.

**Q2:** *What if the car’s tank has a maximum capacity?*  
**A:** The problem becomes a variant of the “capped gas station” problem and the simple greedy no longer guarantees optimality; we would need DP or more complex state tracking.

**Q3:** *How would you modify the solution to return **all** possible starting indices?*  
**A:** After confirming `total >= 0`, we can compute the prefix‑sum array of `gas[i] - cost[i]`. Any index where the minimum prefix sum in the next `n` elements equals the global minimum is a valid start. This can be done in O(n) with a deque (sliding‑window minimum).

**Q4:** *Why does resetting the start to `i+1` work when `tank` becomes negative?*  
**A:** Because the sum from the previous candidate start to `i` is negative, any start inside that segment would have an even smaller tank when reaching `i`. Hence none of them can be feasible, and the next possible start is `i+1`.
