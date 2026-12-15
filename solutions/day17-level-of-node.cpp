// Day 17 — Level of Node (Medium)
// Date: 15 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/level-of-nodes-1587115620/1
// Approach: BFS from vertex 0 (unweighted graph → first reach is minimum edges). Distance array
// initialised -1; return dist[x] when popped, else -1. Time O(V+E), space O(V).

class Solution {
  public:
    int nodeLevel(vector<vector<int>>& adj, int x) {
        int n = adj.size();
        if (x < 0 || x >= n) return -1;
        vector<int> dist(n, -1);
        queue<int> q;
        dist[0] = 0;
        q.push(0);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u == x) return dist[u];
            for (int v : adj[u]) {
                if (v >= 0 && v < n && dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
        return dist[x];
    }
};
