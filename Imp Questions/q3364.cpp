#include <iostream>
#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    int minimumSumSubarray(vector<int>& nums, int l, int r) {

        vector<int> presum(nums.size()+1,0);
        long long sum = 0;
        for (int i=1; i <= nums.size(); i++)
        {
            sum+=nums[i];
            presum[i] = sum;
        }

        sum = 0;
        long long result = INT_MAX;
        
        for (int i = 1; i <= nums.size(); i++)
        {
            for (int len = l; len <= r && i+len-1<=nums.size(); len++)
            {
                int j = i+len-1;
                sum = presum[j] - presum[i-1];
                if(sum > 0) {
                    result = min(result,sum);
                }
            }
        }
        return (int)result;
    }
};

int main() {

    

    return 0;
}