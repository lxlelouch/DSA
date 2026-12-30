#include <iostream>
#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        int n = nums.size();
        
        unordered_map<int,int> mp;
        for (auto& it : nums) mp[it]++;


        vector<int> v[n+1];
        // vector is for freq i ->> val1, val2;

        for (auto& it : mp) {
            v[it.second].push_back(it.first);
        }

        vector<int> ans;

        for (int i = n; i > 0; i--)
        {
            for (auto& it : v[i]) {
                ans.push_back(it);
                if(ans.size() == k) return ans;
            }
        }
        return ans;
    }
};

int main() {

    

    return 0;
}