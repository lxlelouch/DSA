#include <iostream>
#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    vector<int> arrayRankTransform(vector<int>& arr) {
        int n = arr.size();
        priority_queue< pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>> > pq;

        for (int i = 0; i < n; i++)
        {
            pq.push({arr[i],i});
        }
        
        int rank = 0;
        int prev = INT_MIN;
        while (!pq.empty())
        {
            auto it = pq.top();
            pq.pop();

            if(it.first != prev) {
                arr[it.second] = ++rank;
            }
            else {
                arr[it.second] = rank;
            }

            prev = it.first;
        }
        return arr;
    }
};

int main()
{

    return 0;
}