#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> dijkstra(int V, vector<vector<pair<int,int>>> &adj, int src) {

    // Min heap: {distance, node}
        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;

        vector<int> dist(V+1, INT_MAX);

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {

            int d = pq.top().first;
            int node = pq.top().second;
            pq.pop();

        // Skip outdated entries
            if (d > dist[node]) continue;

            for (auto it : adj[node]) {

                int adjNode = it.first;
                int edgeWeight = it.second;

                if (d + edgeWeight < dist[adjNode]) {

                    dist[adjNode] = d + edgeWeight;
                    pq.push({dist[adjNode], adjNode});

                }
            }
        }

        return dist;
    }
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int,int>>>adj(n+1);
        int e=times.size();

        for(int i=0;i<e;i++){
            adj[times[i][0]].push_back({times[i][1],times[i][2]});
        }
        vector<int>dist=dijkstra(n,adj,k);
        int maxi=INT_MIN;
        for(int i=1;i<n+1;i++){
            if(dist[i]==INT_MAX) return -1;
            maxi=max(maxi,dist[i]);
        }
        return maxi;
    }
};