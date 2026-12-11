# Meeting Rooms II

## Problem Statement
Given an array of meeting time intervals `intervals` where `intervals[i] = [start_i, end_i]`, determine the **minimum number of conference rooms** required so that all meetings can take place without overlap.

### Core Challenges
1. **Overlap Detection** – We must know how many meetings are happening at the same time.
2. **Efficient Aggregation** – A naïve O(n²) scan works but does not scale.
3. **Edge Cases** – Zero‑length meetings, meetings that start exactly when another ends, and large time ranges.

---

## Approaches
### 1️⃣ Brute‑Force (O(n²) time, O(1) extra space)
For each interval we count how many other intervals overlap with it and keep the maximum count + 1.
```text
for each i:
    overlap = 0
    for each j != i:
        if intervals[j].start < intervals[i].end && intervals[j].end > intervals[i].start:
            overlap++
    answer = max(answer, overlap + 1)
```
*Time*: O(n²) – two nested loops.
*Space*: O(1).

### 2️⃣ Two‑Pointer Sweep (O(n log n) time, O(n) space)
Separate start times and end times, sort both arrays, then walk through the start array.
- If the next meeting starts **before** the earliest ending meeting finishes, we need a new room.
- Otherwise we can reuse a room and move the end pointer.
```text
sort(starts)
sort(ends)
rooms = 0, endPtr = 0
for each start in starts:
    if start < ends[endPtr]: rooms++
    else: endPtr++
```
*Time*: O(n log n) for sorting.
*Space*: O(n) for the two auxiliary arrays.

### 3️⃣ Min‑Heap (Optimal) (O(n log n) time, O(n) space)
Sort intervals by start time. Maintain a min‑heap of end times of ongoing meetings.
- If the current meeting starts **after or at** the earliest ending meeting, pop the heap (room becomes free).
- Push the current meeting’s end time.
- The heap size at any moment equals the rooms in use; the final size is the answer.
*Time*: O(n log n) – sorting + heap operations.
*Space*: O(n) – heap stores at most all end times.

---

## Interview Narrative: From Brute‑Force to Optimal
1. **Start with the obvious** – explain the O(n²) scan to show you understand overlap detection.
2. **Identify the bottleneck** – the double loop is the pain point; we need to avoid comparing every pair.
3. **Introduce ordering** – sorting start and end times lets us reason about “what is the next event?”.
4. **Two‑pointer sweep** – a classic “meeting‑rooms” pattern; discuss why `start < end` means a new room.
5. **Push further with a heap** – when intervals are not uniformly spaced, a heap gives the exact earliest finishing meeting, leading to the cleanest code and the same asymptotic bound.
6. **Conclude** – both the sweep‑line and heap are optimal; choose the one you’re most comfortable with.

---

## Edge Cases Interviewers Love
| Case | Reason it’s tricky | Expected handling |
|------|--------------------|-------------------|
| `[]` (no meetings) | Empty input should return 0. | Return 0 immediately. |
| Single meeting | Minimum rooms is 1. | Works with any approach. |
| Meetings that touch (`[1,2]`, `[2,3]`) | End equals next start – no overlap. | Use `<` (strict) when comparing start vs. end. |
| Large time values (e.g., 10⁹) | Prevent overflow and avoid bucket‑array tricks. | Use sorting / heap, not direct indexing. |
| All meetings overlap | Answer equals `n`. | Brute‑force will hit the worst case; heap will grow to `n`. |

---

## Mock Interview Follow‑up Q&A
**Q1:** *Can we solve this in O(n) time?*  
**A:** Not with arbitrary intervals because we need to order events; sorting gives a lower bound of O(n log n) for comparison‑based models.

**Q2:** *What if meetings are given as a stream?*  
**A:** Use a min‑heap to keep track of ongoing meetings; each new interval is processed in O(log k) where `k` is current rooms.

**Q3:** *How would you modify the solution to also return the schedule of rooms?*  
**A:** Keep a map from room‑id to its latest end time; when a meeting can reuse a room (heap top ≤ start) assign that room, otherwise create a new one.

**Q4:** *Is there a way to avoid extra O(n) space?*  
**A:** The two‑pointer method still needs two auxiliary arrays (O(n)). In‑place sorting of the original intervals and then using two indices on the same array can reduce extra space to O(1) beyond the input, but readability suffers.

---

**Bottom line:** Master the progression from brute‑force to the sweep‑line and heap solutions, articulate the trade‑offs, and be ready to discuss edge cases and extensions.
