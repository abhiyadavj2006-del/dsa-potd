// Day 1 — Minimum Edges Between Two Vertices (Easy)
// Date: 29 Nov 2026
// Problem: https://www.geeksforgeeks.org/problems/minimum-number-of-edges-between-two-vertices/1
// Approach: BFS from u (unweighted graph → BFS gives shortest path in edges). Keep a distance
// array, return dist[v] when reached, else -1. Time O(V+E), space O(V).

class Solution {
public:
    int minEdges(vector<vector<int>>& adj, int u, int v) {
        int n = adj.size();
        vector<int> dist(n, -1);
        queue<int> q;
        dist[u] = 0;
        q.push(u);
        while (!q.empty()) {
            int node = q.front(); q.pop();
            if (node == v) return dist[node];
            for (int nb : adj[node]) {
                if (dist[nb] == -1) {
                    dist[nb] = dist[node] + 1;
                    q.push(nb);
                }
            }
        }
        return -1;
    }
};
