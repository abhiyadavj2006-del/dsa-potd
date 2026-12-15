// Day 14 — Minimum Height Roots (Medium)
// Date: 12 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/minimum-height-roots/1
// Approach: Leaf peeling (topological trimming): repeatedly remove all current leaves layer by
// layer until at most 2 nodes remain — those are the tree's center(s), i.e. the minimum-height
// roots. Time O(V), space O(V).

class Solution {
  public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int n = (int)adj.size();
        if (n == 1) return {0};
        vector<int> degree(n);
        queue<int> q;
        for (int i = 0; i < n; i++) {
            degree[i] = (int)adj[i].size();
            if (degree[i] == 1) q.push(i);
        }
        int remaining = n;
        while (remaining > 2) {
            int sz = (int)q.size();
            remaining -= sz;
            for (int i = 0; i < sz; i++) {
                int u = q.front(); q.pop();
                for (int v : adj[u]) {
                    if (--degree[v] == 1) q.push(v);
                }
            }
        }
        vector<int> ans;
        while (!q.empty()) { ans.push_back(q.front()); q.pop(); }
        sort(ans.begin(), ans.end());
        return ans;
    }
};
