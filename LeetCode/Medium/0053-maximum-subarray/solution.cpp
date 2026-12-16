#include <vector>
#include <climits>
using namespace std;

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        long long sum = 0, max_sum = LONG_MIN;
        int n = nums.size();
        for(int i = 0; i<n; i++){
            sum += nums[i];
            if(sum>max_sum) {
                max_sum = sum;
            }
            if(sum<0) sum = 0;
        }
        return max_sum;
    }
};