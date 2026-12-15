// Day 12 — Shortest Cycle (Hard)
// Date: 10 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/shortest-cycle/1
// Approach: BFS from every vertex s. In the BFS tree, when an edge (u, v) leads to an
// already-visited vertex v that is not u's parent, it closes a cycle through s of length dist[u] +
// dist[v] + 1. Take the minimum over all edges and all sources; if none found, return -1. Time
// O(V·(V+E)), space O(V). n ≤ 10^3, so this is easily fast enough.

class Solution {
  public:
    int shortCycle(vector<vector<int>>& adj) {
        int n = (int)adj.size();
        const int INF = 1e9;
        int ans = INF;
        vector<int> dist(n), parent(n);
        queue<int> q;
        for (int s = 0; s < n; s++) {
            fill(dist.begin(), dist.end(), -1);
            fill(parent.begin(), parent.end(), -1);
            while (!q.empty()) q.pop();
            dist[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (int v : adj[u]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        parent[v] = u;
                        q.push(v);
                    } else if (parent[u] != v) {
                        ans = min(ans, dist[u] + dist[v] + 1);
                    }
                }
            }
        }
        return ans == INF ? -1 : ans;
    }
};
