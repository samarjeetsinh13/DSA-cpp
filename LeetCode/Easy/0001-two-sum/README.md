1. Two Sum — LeetCode
Pattern: Hashing / Complement lookup
Language: C++
Difficulty: Easy
Problem statement
Given an integer array nums and an integer target, return the indices of two distinct elements whose sum equals target. Exactly one solution is guaranteed in the standard problem. Return the indices in any order.

Example: nums = [3, 2, 4], target = 6 → [1, 2].
1. Why did I choose this approach?
Instead of checking every pair, rearrange the equation:

nums[i] + nums[j] = target → nums[j] = target - nums[i].

For each element, calculate its complement and look it up in an unordered_map that stores previously visited values and their original indices. This eliminates the inner loop and preserves the indices. Lookup and insertion take O(1) average time.
Final implementation
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> mp;
        for (int i = 0; i < nums.size(); ++i) {
            int complement = target - nums[i];
            auto it = mp.find(complement);
            if (it != mp.end()) {
                return {it->second, i};
            }
            mp[nums[i]] = i;
        }
        return {};
    }
};
LeetCode supplies the surrounding environment. For standalone C++, include <vector> and <unordered_map> and qualify STL names with std::.
Dry run
Index	Element	Complement	Map before lookup	Action
0	3	3	empty	Insert 3 → 0
1	2	4	3 → 0	Insert 2 → 1
2	4	2	3 → 0, 2 → 1	Return [1, 2]


Correctness (loop invariant)
Before processing index i, the map contains a representative index for each distinct value in the prefix [0, i). If the complement is found, its stored index is strictly smaller than i, so the two indices are distinct and their values sum to the target. Otherwise, inserting the current value maintains the invariant. For any valid pair p < q, when q is visited, the value at p is already represented in the map, unless a valid pair has already been returned. Therefore a valid pair is found whenever one exists.

Time: O(n) average; O(n²) worst case if hash collisions make operations linear.
Auxiliary space: O(n). The two-index output uses O(1) space.
2. Why not alternative approaches?
Approach	Time	Auxiliary space	Trade-off
Brute force	O(n²)	O(1)	Correct, but checks up to n(n−1)/2 pairs; can exceed time limit.
Complement + linear search	O(n²)	O(1)	Rearranging the equation alone does not remove the nested search.
Ordered map	O(n log n)	O(n)	Correct; balanced-tree operations take O(log n), but sorted keys are unnecessary.
Sort indexed pairs + two pointers	O(n log n)	O(n)	Correct; preserve original indices in pairs before sorting.
Sort indexed pairs + binary search	O(n log n)	O(n)	Correct, but each search is logarithmic and sorting costs time.
unordered_set alone	O(n) average	O(n)	Detects complements but does not directly retain their original indices.
unordered_map	O(n) average	O(n)	Direct complement lookup and index retrieval without sorting.


The alternatives are not inherently incorrect; they have different trade-offs. If extra memory is forbidden and the input must remain unchanged, brute force remains a valid option. Hashing is preferable here because the array is unsorted, original indices are required, and extra memory is allowed. A linear scan is asymptotically optimal in the worst-case input-inspection sense; hashing achieves linear expected time, not guaranteed linear worst-case time.
3. How do I handle changes in the problem?
Follow-up A: What if the array is already sorted?
Use two pointers, one at each end. If the sum is too small, move the left pointer right; if too large, move the right pointer left. Return when equal. Sorted order justifies discarding the corresponding endpoint. O(n) time, O(1) auxiliary space. Convert to one-based indices only if the variant requires them.
Follow-up B: What if duplicates are allowed?
The original problem already permits duplicates. No algorithm change is needed for finding one pair. For [3, 3], target 6, the first 3 is stored and the second finds it. Search before insertion to avoid using the same index twice.
Follow-up C: What if all distinct index pairs are required?
Store a list of previous indices for each value (unordered_map<int, vector<int>>). For each current index, output every previous index matching its complement, then append the current index to its value's list. Expected O(n + k) time for k output pairs, O(n) auxiliary space excluding output, which costs O(k). Each index pair appears once.
Follow-up D: What if only the number of valid pairs is required?
Store frequencies instead of indices. At each element x, add the previous frequency of target - x to the answer, then increment the frequency of x. Expected O(n) time, O(n) space. Use long long for the count if necessary.
Follow-up E: What if no solution is guaranteed?
The final return {}; handles this case. Adapt the return value to the required interface.
Follow-up F: What if numbers can be negative or zero?
No change is needed: complement arithmetic and hashing work for negative and zero keys too. If constraints permit integer overflow, compute complements with long long and use a compatible map key type.
Follow-up G: What if elements arrive as a stream?
Keep the map between arrivals. For a fixed target, check the complement before storing each new element. Expected O(1) work per arrival and O(n) accumulated storage. If a sliding window is required, also evict expired indices; one representative per value may no longer suffice.
Important interview notes
- Check before inserting: inserting first can return the same index twice. For [3, 2, 4], target 6, inserting the first 3 before lookup incorrectly returns [0, 0].
- mp.find(key) != mp.end() checks existence without inserting a missing key. mp[key] inserts a default value if the key is absent; do not use it alone for membership checks.
- The iterator from find() lets us retrieve the index without a second lookup.
- unordered_map has average O(1) lookup, unlike map, which has O(log n) lookup.
- Preserve original indices when sorting is used.
- Distinguish unique index pairs from unique value pairs in follow-up problems.
- Space–time trade-off: spend O(n) extra memory to avoid O(n²) repeated searching.
Edge cases
Input	Target	Expected indices
[3, 3]	6	[0, 1]
[3, 2, 4]	6	[1, 2]
[-3, 4, 3, 90]	0	[0, 2]
[0, 0]	0	[0, 1]
[1, 2, 3, 9]	12	[2, 3]
[1, 2]	10	[] (no-solution variant)


30-second interview explanation
I first considered checking every pair, which requires quadratic time. Rearranging the sum equation shows that each element needs exactly one complement value. I use a hash map to store previously seen values and their original indices, so I can find that complement in constant average time. I check before inserting to ensure distinct indices. This gives O(n) average time and O(n) auxiliary space. If the input is sorted, two pointers can achieve linear time with constant extra space.
Related practice
- Two Sum II — Input Array Is Sorted
- 3Sum
- Subarray Sum Equals K
- Contains Duplicate
Revision status
The approach and variants are documented for revision. Follow-up answers are reference solutions; independent mastery of the follow-ups has not yet been assessed.