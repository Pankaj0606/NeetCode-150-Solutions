# Maximum Subarray (Greedy)

## Problem Statement & Core Challenges
Given an integer array `nums`, find the **contiguous subarray** (containing at least one number) which has the largest sum and return its sum.

*Why is this tricky?*
- The subarray must be **contiguous** – you cannot pick arbitrary elements.
- A naïve solution checks every possible subarray, leading to O(n²) time, which is too slow for large inputs.
- The optimal solution relies on the insight that a subarray with a negative running sum can never be part of the maximum‑sum subarray.

## Approaches
### 1️⃣ Brute‑Force (O(n²) time, O(1) space)
Iterate over every start index `i` and extend to every end index `j`, accumulating the sum on the fly.

### 2️⃣ Divide & Conquer (O(n log n) time, O(log n) space)
Recursively solve the left half and right half. The answer is the maximum of:
- best subarray entirely in the left half
- best subarray entirely in the right half
- best subarray crossing the middle (computed by scanning outward from the middle).

### 3️⃣ Kadane’s Algorithm – Optimal (O(n) time, O(1) space)
Maintain a **current sum** (`cur`) that is the maximum sum of a subarray ending at the current index. If `cur` becomes negative, reset it to the current element. Track the global maximum (`best`).

## Complexity Summary
| Approach | Time | Space |
|----------|------|-------|
| Brute‑Force | O(n²) | O(1) |
| Divide & Conquer | O(n log n) | O(log n) (recursion stack) |
| Kadane (Optimal) | O(n) | O(1) |

## Interview Narrative: From Brute‑Force to Optimal
1. **Start with the obvious** – enumerate all subarrays. This shows you understand the problem definition.
2. **Identify the bottleneck** – O(n²) is too slow for `n` up to 10⁵.
3. **Look for overlapping sub‑problems** – the maximum subarray ending at `i` depends only on the maximum subarray ending at `i‑1`.
4. **Derive the recurrence**: `cur = max(nums[i], cur + nums[i])`.
5. **Explain Kadane** – it greedily discards any prefix with a negative contribution, guaranteeing linear time.
6. **Optionally discuss divide‑and‑conquer** as a middle ground that still improves over brute‑force but is more complex than Kadane.

## Edge Cases Interviewers Love
- All negative numbers (e.g., `[-3, -1, -2]`) – answer is the largest (least negative) element.
- Single‑element array.
- Large positive numbers causing potential overflow in languages without built‑in big integers (use `long long`/`long`).
- Mixed large positive and negative values where the optimal subarray is in the middle.

## Mock Interview Follow‑up Q&As
**Q1:** *Can we modify Kadane to also return the start and end indices of the subarray?*  
**A:** Yes. Keep track of a temporary start index when you reset `cur` and update global start/end when you update `best`.

**Q2:** *What if the problem asked for the maximum product subarray instead of sum?*  
**A:** The product version requires tracking both max and min products because a negative number can turn a small min into a large max.

**Q3:** *How would you adapt the solution for a circular array (subarray may wrap around)?*  
**A:** Compute the standard max subarray (Kadane). Also compute total sum minus the minimum subarray (which gives the max wrap‑around sum). The answer is the max of those two, handling the all‑negative case separately.

**Q4:** *Is there a DP formulation?*  
**A:** Yes. `dp[i] = max(nums[i], dp[i‑1] + nums[i])`. Kadane is essentially the space‑optimized DP.

---
*Prepared by a Staff Software Engineer & Senior Technical Interviewer at a FAANG company.*
