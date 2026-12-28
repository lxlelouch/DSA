#include <iostream>
#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff (n,0);

        for (int i = 0; i < n; i++)
        {
            int v = lights[i];
            if(v == 0) continue;
            int start = max(0, i - v);
            int end = min(n - 1, i + v);
            
            diff[start]++;
            if(end != n-1) diff[end+1]--;
        }

        int presum = 0;

        for (int i = 0; i < n; i++)
        {
            presum += diff[i];
            diff[i] = presum <= 0 ? 0 : 1;
        }

        int ans = 0;
        int i =0;
        while (i < n)
        {
            if(!diff[i]) {
                ans++;
                i+=3;
            }
            else i++;
        }
        
        return ans;
    }
};

int main() {

    

    return 0;
}