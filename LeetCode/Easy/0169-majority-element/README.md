# Majority Element — Boyer–Moore Voting Algorithm

## Problem
Find the element that appears strictly more than `n / 2` times. This implementation also handles the case where no majority exists, returning `-1`.

## Optimal solution (C++)

```cpp
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int count = 0;
        int ele = 0;

        // Phase 1: Select a candidate
        for (int x : nums) {
            if (count == 0) {
                ele = x;
            }
            if (x == ele) count++;
            else count--;
        }

        // Phase 2: Verify the candidate
        int count1 = 0;
        for (int x : nums) {
            if (x == ele) count1++;
        }

        if (count1 > nums.size() / 2) return ele;
        return -1;
    }
};
```

## 1. Why use this approach?

The core idea is **pairwise cancellation**. Cancel two different elements whenever possible. Since the majority element occurs more often than all other elements combined, it cannot be completely eliminated.

- `ele` stores the current candidate.
- `count` stores unmatched votes, not the actual frequency.
- When `count == 0`, select a new candidate.
- Matching elements increase the count; different elements decrease it.
- A second pass verifies the candidate when a majority is not guaranteed.

### Correctness

Let `M` be the majority frequency and `n` the array length. Since `M > n/2`, we have `M > n-M`. Even if every non-majority element cancels a majority element, at least `2M-n > 0` majority elements remain. The algorithm maintains a residual group of identical elements after removing unequal pairs, so its final candidate must be the majority if one exists.

### Dry run

Input: `[2, 2, 1, 1, 1, 2, 2]`

| Current element | Candidate | Count | Action |
|---|---|---|---|
| 2 | 2 | 1 | Select candidate |
| 2 | 2 | 2 | Add vote |
| 1 | 2 | 1 | Cancel vote |
| 1 | 2 | 0 | Cancel vote |
| 1 | 1 | 1 | Select candidate |
| 2 | 1 | 0 | Cancel vote |
| 2 | 2 | 1 | Select candidate |

Verification: `2` occurs 4 times, and `4 > 7/2` (integer division). Return `2`.

## 2. Why are alternative approaches less suitable?

| Approach | Time | Auxiliary space | Limitation |
|---|---|---|---|
| Brute force counting | O(n²) | O(1) | Repeated scans |
| Sorting | O(n log n) | Depends on sorting algorithm | Slower; in-place sorting changes input |
| unordered_map | O(n) average, O(n²) worst case | O(n) | Stores frequencies of distinct elements |
| Boyer–Moore | O(n) worst case | O(1) | Finds only a candidate without verification |

The hash map approach is valid and useful when all frequencies are needed. Boyer–Moore is preferable when only the strict majority is required.

## 3. How to handle changed constraints?

- **Majority guaranteed (LeetCode 169):** Remove the verification pass and return `ele` directly. Input is nonempty under the problem constraints.
- **Majority not guaranteed:** Keep the verification pass, as in the solution above.
- **Empty input:** This implementation returns `-1`.
- **Negative numbers allowed:** Voting still works. If `-1` is a valid majority and absence must be distinguishable, use `std::optional<int>` (C++17) or a separate success flag instead of a sentinel.
- **Elements appearing more than n/3 times:** At most two such elements can exist. Think about maintaining two candidates and two counters, cancelling groups of three distinct elements, then verifying both candidates.
- **Exactly n/2 occurrences:** The strict-majority guarantee no longer applies; ordinary Boyer–Moore may miss qualifying elements. Consider frequency counting or an appropriately generalized voting approach.

## Implementation mistakes to remember

1. Use `count == 0`, not `count = 0`.
2. Use `nums[i] == ele`, not `nums[i] = ele`.
3. Do not set `count = 1` when selecting a candidate if the same iteration also increments it. This double-counts the current element.
4. Initialize the candidate to avoid reading an uninitialized variable.
5. The voting counter is not the actual frequency; verification requires a fresh counter.

## Complexity

- Candidate selection: O(n)
- Verification: O(n)
- Total time: O(n) + O(n) = **O(n)**
- Auxiliary space: **O(1)**

## Interview-ready explanation

I use Boyer–Moore because a strict majority appears more often than all remaining elements combined. By cancelling pairs of different elements, the majority must survive. I maintain a candidate and a counter, replacing the candidate whenever the counter reaches zero. If existence is not guaranteed, I verify the candidate in a second pass. This gives linear time and constant auxiliary space.
