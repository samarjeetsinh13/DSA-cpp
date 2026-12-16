# Maximum Subarray — Kadane's Algorithm

**LeetCode 53 | C++ | Dynamic Programming / Greedy | Interview Notes**

## 1. Problem statement

Given a non-empty integer array `nums`, find the contiguous, non-empty subarray with the largest sum and return that sum.

```text
Input:  [-2, 1, -3, 4, -1, 2, 1, -5, 4]
Output: 6
Best subarray: [4, -1, 2, 1]
Indices: 3 to 6 (zero-based)
```

A subarray must be contiguous. We cannot skip `-1` to obtain `[4, 2, 1]`, because that would be a subsequence. Each array index can be used only once in a subarray.

## 2. Brute-force approach

### Basic brute force — O(n³)

Generate every possible pair of starting and ending indices. For each pair, traverse the selected subarray to calculate its sum.

```cpp
int maxSubArray(vector<int>& nums) {
    int best = nums[0];
    int n = nums.size();
    for (int start = 0; start < n; ++start) {
        for (int end = start; end < n; ++end) {
            int sum = 0;
            for (int i = start; i <= end; ++i) {
                sum += nums[i];
            }
            best = max(best, sum);
        }
    }
    return best;
}
```

There are `n(n+1)/2` possible non-empty subarrays. Calculating each sum independently takes up to O(n) time.

- Time: **O(n³)**
- Auxiliary space: **O(1)**

### Optimized brute force — O(n²)

Instead of recalculating the sum, reuse it when extending the ending index. Reset the sum only when moving to a new starting index.

```cpp
int maxSubArray(vector<int>& nums) {
    int best = nums[0];
    int n = nums.size();
    for (int start = 0; start < n; ++start) {
        int sum = 0;
        for (int end = start; end < n; ++end) {
            sum += nums[end];
            best = max(best, sum);
        }
    }
    return best;
}
```

- Time: **O(n²)**
- Auxiliary space: **O(1)**

Both approaches are correct, but they examine every subarray. Kadane's algorithm avoids that repeated work.

## 3. Optimal approach — Kadane's algorithm

### Why do we use this approach?

At every index, we have two choices:

1. Extend the current subarray by including the current element.
2. Start a new subarray at the current element.

If the previous running sum is negative, adding it to a future subarray can only reduce that future subarray's sum. Therefore, discarding a negative prefix never prevents us from achieving the maximum sum.

For example:

- `[4, -1, 5]`: keep the negative element because the running sum remains positive; the answer is 8.
- `[4, -10, 5]`: discard the negative running sum after `-10`; the answer is 5.

We discard a **negative running sum**, not every negative element.

### Dynamic programming recurrence

Let `endingHere[i]` be the maximum sum of a non-empty subarray ending exactly at index `i`.

```text
endingHere[0] = nums[0]
endingHere[i] = max(nums[i], endingHere[i-1] + nums[i])
answer = max(endingHere[i]) over all i
```

Only the previous state is required, so a DP array is unnecessary. The reset-to-zero implementation below is equivalent for computing the maximum, provided we update the maximum before resetting the running sum.

### LeetCode submission — return only the sum

```cpp
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        long long sum = 0, max_sum = LLONG_MIN;
        for (int x : nums) {
            sum += x;
            max_sum = max(max_sum, sum);
            if (sum < 0) sum = 0;
        }
        return static_cast<int>(max_sum);
    }
};
```

Required standard headers outside LeetCode: `<vector>`, `<algorithm>`, `<climits>`. The cast is safe under the original LeetCode constraints; use a `long long` return type for larger sums.

## 4. Dry run with index tracking

| i | nums[i] | Sum before reset | Best sum | Current start | Best range | Sum after reset |
|---:|---:|---:|---:|---:|:---:|---:|
| 0 | -2 | -2 | -2 | 0 | [0,0] | 0 |
| 1 | 1 | 1 | 1 | 1 | [1,1] | 1 |
| 2 | -3 | -2 | 1 | 1 | [1,1] | 0 |
| 3 | 4 | 4 | 4 | 3 | [3,3] | 4 |
| 4 | -1 | 3 | 4 | 3 | [3,3] | 3 |
| 5 | 2 | 5 | 5 | 3 | [3,5] | 5 |
| 6 | 1 | 6 | 6 | 3 | [3,6] | 6 |
| 7 | -5 | 1 | 6 | 3 | [3,6] | 1 |
| 8 | 4 | 5 | 6 | 3 | [3,6] | 5 |

## 5. My original implementation (submitted for review)

The following is the supplied code, preserved for learning reference. It is **not** the final portable solution.

```cpp
#include <iostream>
#include <vector>
#include <climits>
using namespace std;
int maxSubArray(vector<int>& nums) {
    long long sum = 0, max_sum = LONG_MIN;
    int n = nums.size();
    int start = -1;
    int end = -1;
    for(int i = 0; i<n; i++){
        if(sum == 0) start = i;
        sum += nums[i];
        if(sum>max_sum) {
            max_sum = sum;
            start = start;
            end = i;
        }
        if(sum<0) sum = 0;
    }
    int arr[(end-start)+1] = {0};
    int j = start;
    for(int i = 0;i<=(end-start);i++){
        arr[i] = nums[j];
        j++;
    }
    for(int i = 0; i < (end-start+1); i++){
        cout << arr[i] << " ";
    }
    return max_sum;   
}
int main(){
    vector<int> nums = {-2,1,-3,4,-1,2,1,-5,4};
    maxSubArray(nums);
}
```

### Necessary corrections

| Original code | Problem | Correction |
|---|---|---|
| `start = start;` | Does nothing; the candidate start can overwrite the best start later. | Save `ansStart = start` when the best sum improves. |
| `int arr[(end-start)+1] = {0};` | Variable-length arrays are not standard C++. | Use a vector, or print directly. |
| `LONG_MIN` | Minimum of `long`, which is not necessarily `long long`. | Use `LLONG_MIN`. |
| `maxSubArray(nums);` | Computes but does not display the returned sum. | Store and print the return value if desired. |

Your final copying and printing loops have the correct inclusive length **when the starting and ending indices are correct**. For `nums = {5, -10, 2, 1}`, however, the original tracking ends with `start = 2` and `end = 0` instead of preserving `[0,0]`.

## 6. Corrected solution — maximum sum and subarray printing

```cpp
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

long long maxSubArray(const vector<int>& nums) {
    long long sum = 0, max_sum = LLONG_MIN;
    int n = nums.size();
    int start = 0;
    int ansStart = 0, end = 0;

    for (int i = 0; i < n; i++) {
        if (sum == 0) start = i;
        sum += nums[i];

        if (sum > max_sum) {
            max_sum = sum;
            ansStart = start;
            end = i;
        }

        if (sum < 0) sum = 0;
    }

    cout << "Maximum subarray: ";
    for (int i = ansStart; i <= end; i++) {
        cout << nums[i] << " ";
    }
    cout << '\n';
    return max_sum;
}

int main() {
    vector<int> nums = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    long long answer = maxSubArray(nums);
    cout << "Maximum sum: " << answer << '\n';
}
```

```text
Maximum subarray: 4 -1 2 1
Maximum sum: 6
```

The function assumes a non-empty input, as in the original problem.

### Alternative: store the subarray using your copying method

Replace the direct printing loop with this block if you need to save the selected elements for later use:

```cpp
int length = end - ansStart + 1;
vector<int> arr(length);
int j = ansStart;
for (int i = 0; i < length; i++) {
    arr[i] = nums[j];
    j++;
}
for (int x : arr) {
    cout << x << " ";
}
```

Alternatively, `vector<int> arr(nums.begin() + ansStart, nums.begin() + end + 1);` copies the same range. The second iterator is exclusive.

For a subarray of length `k`, direct printing uses O(k) time and O(1) auxiliary space; copying uses O(k) time and O(k) extra space. Both retain O(n) overall time.

## 7. Why alternative approaches are unsuitable or less efficient

| Approach | Time | Auxiliary space | Assessment |
|---|---|---|---|
| Basic brute force | O(n³) | O(1) | Correct, but repeatedly calculates sums. |
| Optimized brute force | O(n²) | O(1) | Correct, but still checks all subarrays. |
| Prefix sums + all index pairs | O(n²) | O(n) | Correct; constant-time range sums, but quadratic enumeration. |
| Prefix sum + minimum prefix so far | O(n) | O(1) | Correct, equally optimal alternative. |
| Divide and conquer (classic) | O(n log n) | O(log n) | Correct, but more work and recursive stack space. |
| DP with a full array | O(n) | O(n) | Correct, but previous state alone is sufficient. |
| Kadane's algorithm | O(n) | O(1) | Optimal and simple for a single maximum-subarray query. |

The divide-and-conquer bound refers to the classic implementation that scans the crossing subarray at each recursion level. An aggregate-based divide-and-conquer implementation can also achieve O(n) time.

**Sorting:** destroys original positions and contiguity. For `[4, -100, 5]`, sorting makes `4` and `5` adjacent, incorrectly suggesting a sum of 9 instead of 5.

**Choosing all positive elements:** skips intermediate negative elements, solving a different problem.

**Ordinary sliding window:** no fixed window length exists, and negative values break the monotonic behavior needed by common variable-size sliding-window strategies. Specialized variants can use other techniques.

**Your initial two-pointer approach:** keeping the right boundary fixed while incrementing the left boundary checks only suffixes, not all subarrays. Two pointers can calculate a selected subarray sum correctly, but that does not solve the problem of selecting the optimal boundaries.

### Why is O(n) optimal?

In the general case, every input element must be inspected: an unexamined element could be large enough to change the answer. Thus the worst-case lower bound is Ω(n), which Kadane's algorithm matches.

## 8. Changed constraints — interview follow-ups

| Variation | How to adapt | Complexity |
|---|---|---|
| All elements negative | Initialize best to `LLONG_MIN` or the first element. Update best before resetting sum. | O(n) time, O(1) space |
| One element | Same algorithm; the element itself is the answer. | O(1) |
| Empty subarray allowed | Initialize best to 0; an empty subarray may win. | O(n), O(1) |
| Empty input allowed, but non-empty result required | Return an optional result or report invalid input; do not print invalid indices. | O(1) empty check |
| Return indices | Maintain candidate start, best start and best end. | O(n), O(1) |
| Return actual elements | Copy the best range into a vector. | O(n) time, O(k) output storage |
| Maximum sum of exactly k elements | Fixed-size sliding window; add the entering element, subtract the leaving one. | O(n), O(1) |
| Maximum sum with length at least k | Use prefix sums and track the smallest eligible prefix. | O(n), O(1) with rolling prefix sums |
| Length between L and R | Prefix sums with a monotonic deque of eligible prefix indices. | O(n), O(n) |
| Circular array | Compute maximum and minimum subarray sums plus total; compare normal best with total minus minimum. Handle all-negative arrays separately. | O(n), O(1) |
| Maximum product instead of sum | Track both maximum and minimum products ending at each index because a negative multiplier can swap their roles. | O(n), O(1) |
| Frequent point updates and range queries | Segment tree storing total, best prefix, best suffix and best subarray sum. | O(n) build, O(log n) update/query, O(n) space |
| Larger numerical constraints | Use a sufficiently wide type for running sum, best sum and return value. | Same asymptotic complexity |

### Tie-breaking

The corrected code returns one valid maximum subarray. With `sum == 0`, it may start a new candidate even when extending a zero-sum prefix would also be optimal. Strict `sum > max_sum` keeps the first recorded best result on equal sums.

If an interviewer asks for the longest or earliest-starting maximum subarray, preserve zero-sum prefixes by restarting only after a negative sum (or setting the candidate start to `i+1` during the negative reset). Compare equal-sum candidates explicitly using the requested tie rule. For shortest maximum subarray, restarting on zero is useful, but still compare lengths on ties.

### Edge-case tests

| Input | Maximum sum | One valid best subarray |
|---|---:|---|
| `[-2,1,-3,4,-1,2,1,-5,4]` | 6 | `[4,-1,2,1]` |
| `[-5,-2,-8]` | -2 | `[-2]` |
| `[5,-10,2,1]` | 5 | `[5]` |
| `[1,2,3]` | 6 | `[1,2,3]` |
| `[0,0,0]` | 0 | `[0]` |
| `[-7]` | -7 | `[-7]` |
| `[4,-1,5]` | 8 | `[4,-1,5]` |
| `[4,-10,5]` | 5 | `[5]` |

## 9. Interview-ready explanation

> I initially considered checking all contiguous subarrays, which takes O(n³) with repeated sum calculations. Reusing the running sum reduces this to O(n²), but it still examines every possible range. I chose Kadane's algorithm because a negative prefix cannot improve any future subarray. At each index, I extend the current candidate, update the global maximum, and discard the running sum if it becomes negative. Updating the maximum before resetting also handles all-negative inputs. To return the actual subarray, I separately track the candidate start and the best starting and ending indices. This gives O(n) time and O(1) auxiliary space, which is optimal for the original problem.

**Key takeaway:** Discard negative accumulated sums, not individual negative elements. Preserve the best range separately from the current candidate range.
