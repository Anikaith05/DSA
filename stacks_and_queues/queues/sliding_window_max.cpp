#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n=nums.size();
        deque<int>dq;
        vector<int>answer;

        dq.push_back(0);
        for(int i=1;i<k;i++){
            while(!dq.empty()&&nums[dq.back()]<nums[i]){
                dq.pop_back();
            }
            dq.push_back(i);
        }
        answer.push_back(nums[dq.front()]);

        for(int i=k;i<n;i++){
            while(!dq.empty()&&nums[dq.back()]<nums[i]){
                dq.pop_back();
            }
            dq.push_back(i);
            if(i-k+1>dq.front()){
                dq.pop_front();
            }
            answer.push_back(nums[dq.front()]);
        }

        return answer;
    }
};