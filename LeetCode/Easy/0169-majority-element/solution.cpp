#include <vector>
using namespace std;

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int count = 0;
        int ele;
        int n = nums.size();
        for(int i = 0;i < n; i++){
            if(count==0){
                ele = nums[i];
            }
            if(nums[i] == ele) count++;
            else count--;
        }       
        int count1 = 0;
        for(int i = 0;i < n; i++){
            if(ele == nums[i]){
                count1++;
            }
        }
        if(count1>n/2){
            return ele;
        }
        return -1;
    }
};