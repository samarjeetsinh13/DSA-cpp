# Binary Search — LeetCode 704

## 1. Problem statement
Given a sorted integer array `nums` in ascending order and an integer `target`, return its index if present, otherwise return `-1`. The required running time is O(log n).

Example: `nums = [-1,0,3,5,9,12]`, `target = 9` → `4`.

## 2. Pattern recognition and intuition
- The array is sorted, so comparing the middle element with the target lets us discard an entire half.
- The search interval shrinks monotonically.
- We need an index, not a modified array.

## 3. Final C++ implementation
```cpp
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int i = 0;
        int j = static_cast<int>(nums.size()) - 1;
        while (i <= j) {
            int mid = i + (j - i) / 2;
            if (nums[mid] == target) {
                return mid;
            } else if (nums[mid] < target) {
                i = mid + 1;
            } else {
                j = mid - 1;
            }
        }
        return -1;
    }
};
```
Your original algorithm is correct for the standard problem. The midpoint expression is changed to avoid potential integer overflow. Casting the size before subtracting one also avoids unsigned underflow for an empty array (assuming the size fits in `int`). LeetCode supplies the standard headers and namespace; standalone code needs `<vector>` and `std::vector` or an appropriate using declaration.

## 4. Dry run
`nums = [-1,0,3,5,9,12]`, `target = 9`

| i | j | mid | nums[mid] | Action |
|---|---|---|---|---|
| 0 | 5 | 2 | 3 | i = 3 |
| 3 | 5 | 4 | 9 | Return 4 |

For target `2`:

| i | j | mid | nums[mid] | Action |
|---|---|---|---|---|
| 0 | 5 | 2 | 3 | j = 1 |
| 0 | 1 | 0 | -1 | i = 1 |
| 1 | 1 | 1 | 0 | i = 2 |
| 2 | 1 | — | — | Return -1 |

## 5. Proof of correctness
**Loop invariant:** If the target exists, at least one occurrence remains within the inclusive interval `[i,j]`, unless we have already returned an index.

- Initialization: The interval contains every array index.
- Maintenance: If `nums[mid] < target`, every index at or before `mid` has a smaller value, so discard that portion. If `nums[mid] > target`, every index at or after `mid` has a larger value, so discard that portion. Equality returns a valid index.
- Termination: Each unsuccessful iteration strictly decreases the interval size. When `i > j`, the interval is empty, so the invariant implies the target is absent.

## 6. Complexity
- Best case: O(1), when the first midpoint matches.
- Worst case: O(log n), since each unsuccessful iteration leaves at most half the candidates.
- Auxiliary space: O(1), iterative implementation.
- Recurrence: T(n) = T(floor(n/2)) + O(1), giving O(log n).

## 7. Interview question 1 — Why use this approach?
**Interview-ready answer:** I use binary search because the array is sorted. A comparison with the midpoint tells me which half cannot contain the target, so I discard that half while preserving the search invariant. This reduces the search from linear to logarithmic time and requires constant extra space. In the comparison model for arbitrary sorted arrays, logarithmic worst-case search is asymptotically optimal.

## 8. Interview question 2 — Why not alternative approaches?

| Approach | Time | Extra space | Trade-off |
|---|---|---|---|
| Linear search | O(n) | O(1) | Correct even on unsorted arrays, but ignores sortedness. |
| Iterative binary search | O(log n) | O(1) | Best fit for this problem. |
| Recursive binary search | O(log n) | O(log n) | Correct, but incurs call-stack overhead. |
| Hash map | O(n) build, O(1) expected lookup | O(n) | Useful for many exact-match queries; unnecessary preprocessing for one query. |
| STL `lower_bound` on vector | O(log n) | O(1) typical | Correct with equality and end checks; custom implementation demonstrates understanding. |

Alternatives are not necessarily incorrect. They may simply fail the required complexity or involve avoidable preprocessing or memory costs.

## 9. Interview question 3 — How to handle changes?
Try each follow-up independently before reading its answer.

### A. Array is sorted in descending order
**Question:** Which boundary updates change?
**Answer:** When `nums[mid] < target`, search the left half (`j = mid - 1`). Otherwise, if greater, search the right half (`i = mid + 1`). Equality is unchanged. O(log n) time, O(1) space.

### B. Duplicates exist; return the first or last occurrence
**Question:** Why is returning immediately on equality insufficient?
**Answer:** Record `mid` as a candidate and continue left for first occurrence, or right for last occurrence. O(log n) time, O(1) space.
```cpp
int firstOccurrence(const vector<int>& a, int target) {
    int l = 0, r = static_cast<int>(a.size()) - 1, ans = -1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] >= target) {
            if (a[m] == target) ans = m;
            r = m - 1;
        } else l = m + 1;
    }
    return ans;
}
```
For last occurrence, on equality record `m` and continue right; when `a[m] < target` continue right, and when `a[m] > target` continue left.

### C. Return the insertion position when absent
**Answer:** Find the first index whose value is at least the target (`lower_bound`). Use a half-open range `[l,r)`.
```cpp
int searchInsert(const vector<int>& a, int target) {
    int l = 0, r = static_cast<int>(a.size());
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < target) l = m + 1;
        else r = m;
    }
    return l;
}
```
O(log n) time, O(1) space. May return `a.size()`.

### D. Count occurrences of the target
**Answer:** `upper_bound` finds the first element strictly greater than target; `lower_bound` finds the first element greater than or equal to target. Their index difference gives the count, including zero when absent. O(log n) time on a vector.

### E. Array is unsorted
**Answer:** Ordinary binary search is invalid because a midpoint comparison cannot rule out either half. For one query, linear search is O(n) time and O(1) space. For many queries, consider hashing or sorting value-index pairs (preserving original indices).

### F. Array is rotated but originally sorted, with distinct values
**Answer:** At least one half is sorted. Determine which half is sorted and whether the target lies within its boundary values; then keep the appropriate half. O(log n) time, O(1) space. With duplicates, ambiguous equal boundaries may require shrinking the interval one element at a time, degrading to O(n).

### G. Binary search on answer
**Question:** Can we binary search without a sorted array?
**Answer:** Yes, if a feasibility predicate over an ordered answer domain changes monotonically from false to true (or vice versa). Find the boundary using binary search. If there are M candidate answers and each feasibility check costs O(C), total time is O(C log M) for M >= 2. Examples: minimum feasible capacity and minimum feasible speed.

## 10. Edge cases
| Array | Target | Expected |
|---|---|---|
| [] | 5 | -1 |
| [5] | 5 | 0 |
| [5] | 2 | -1 |
| [1,2,3,4] | 1 | 0 |
| [1,2,3,4] | 4 | 3 |
| [1,2,3,4] | 5 | -1 |
| [-5,-2,0,7] | -2 | 1 |
| [1,2,2,2,3] | 2 | Any of 1, 2, 3 (duplicate variant) |

## 11. Important revision notes and common mistakes
- `i <= j` is necessary for an inclusive interval: when `i == j`, one candidate remains.
- `mid + 1` and `mid - 1` exclude an already checked midpoint and ensure progress.
- Avoid `(i + j) / 2` when the addition may overflow; use `i + (j-i)/2`.
- Do not mix inclusive `[l,r]` and half-open `[l,r)` boundary conventions.
- The standard problem uses distinct values; ordinary search can return any matching index when duplicates are allowed.
- Sortedness is sufficient for ordinary binary search; a monotonic predicate is the broader pattern.
- For linked lists, accessing the midpoint is not O(1), so the vector's logarithmic running time does not directly carry over.
- For an absent target, return `-1`, not the insertion position, unless requested.

## 12. 30-second interview explanation
I maintain an inclusive search interval. Because the input is sorted, comparing its middle element with the target lets me eliminate half the remaining candidates. I return the midpoint on equality, otherwise I update the appropriate boundary. If the interval becomes empty, the target does not exist. The algorithm runs in O(log n) worst-case time and O(1) auxiliary space.

## 13. Related practice problems
1. 35 — Search Insert Position
2. 34 — Find First and Last Position of Element in Sorted Array
3. 33 — Search in Rotated Sorted Array
4. 153 — Find Minimum in Rotated Sorted Array
5. 69 — Sqrt(x)
6. 875 — Koko Eating Bananas

## 14. Self-assessment
- [ ] Explain the loop invariant without looking at notes.
- [ ] Explain why `i <= j` is necessary here.
- [ ] Implement first and last occurrence independently.
- [ ] Explain why unsorted input breaks ordinary binary search.
- [ ] Distinguish binary search on indices from binary search on a monotonic answer space.

The follow-ups are documented for revision; independent answers have not yet been assessed.
