// Day 10 — Minimum Spanning Tree (Medium)
// Date: 8 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/minimum-spanning-tree/1
// Approach: Prim's algorithm with a min-heap: start from node 0, repeatedly add the cheapest edge
// connecting the growing MST to an unvisited vertex. Time O(E log V), space O(V).

class Solution {
  public:
    int primMST(vector<vector<vector<int>>>& adj) {
        int V = (int)adj.size();
        vector<int> vis(V, 0);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        pq.push({0, 0});
        int total = 0;
        while (!pq.empty()) {
            auto [w, u] = pq.top(); pq.pop();
            if (vis[u]) continue;
            vis[u] = 1;
            total += w;
            for (auto &e : adj[u]) {
                int v = e[0], wt = e[1];
                if (!vis[v]) pq.push({wt, v});
            }
        }
        return total;
    }
};
