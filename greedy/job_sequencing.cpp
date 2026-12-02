#include<bits/stdc++.h>
using namespace std;

class Compare {
  public:
    bool operator()(const vector<int>& a, const vector<int>& b) {
        return a[2] > b[2];
    }
};

class Solution {  
  public:
    vector<int> JobScheduling(vector<vector<int>>& Jobs) { 
        int n = Jobs.size();
        sort(Jobs.begin(), Jobs.end(), Compare());

        int maxDeadline = 0;
        for (int i = 0; i < n; i++) {
            maxDeadline = max(maxDeadline, Jobs[i][1]);
        }
        
        vector<int> slot(maxDeadline + 1, -1);
        int numJobs = 0;
        int totalProfit = 0;

        for (int i = 0; i < n; i++) {
            for (int j = Jobs[i][1]; j >= 1; j--) {
                if (slot[j] == -1) {
                    slot[j] = Jobs[i][0];
                    totalProfit += Jobs[i][2];
                    numJobs++;
                    break;
                }
            }
        }
        
        return {numJobs, totalProfit};
    } 
};