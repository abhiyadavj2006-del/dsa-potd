// Day 13 — Graph Diameter (Medium)
// Date: 11 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/diameter-of-a-graph/1
// Approach: Two BFS passes (tree diameter): BFS from any node (0) — the farthest node is one end of
// a diameter; BFS from that end — the farthest distance is the diameter. Time O(V+E), space O(V).

class Solution {
  public:
    int diameter(vector<vector<int>>& adj) {
        int n = (int)adj.size();
        auto bfs = [&](int src) {
            vector<int> dist(n, -1);
            queue<int> q;
            dist[src] = 0;
            q.push(src);
            int far = src;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                far = u;
                for (int v : adj[u]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        q.push(v);
                    }
                }
            }
            return pair<vector<int>, int>(dist, far);
        };
        auto r1 = bfs(0);
        auto r2 = bfs(r1.second);
        int ans = 0;
        for (int d : r2.first) ans = max(ans, d);
        return ans;
    }
};
