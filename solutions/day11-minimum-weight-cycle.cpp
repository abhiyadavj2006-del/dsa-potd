// Day 11 — Minimum Weight Cycle (Hard)
// Date: 9 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/minimum-weight-cycle/1
// Approach: For every edge (u, v, w): remove that edge and run Dijkstra from u — the shortest u→v
// path in the remaining graph plus w is the lightest cycle through that edge. Take the minimum over
// all edges. Time O(E · (E log V)), space O(V). n ≤ 100, so this is easily fast enough.

class Solution {
  public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int n = (int)adj.size();
        const int INF = 1e9;
        vector<tuple<int,int,int>> edges;
        for (int u = 0; u < n; u++) {
            for (auto &e : adj[u]) {
                int v = e[0], w = e[1];
                if (u < v) edges.push_back({u, v, w});
            }
        }
        int ans = INF;
        vector<int> dist(n);
        for (auto [u, v, w] : edges) {
            fill(dist.begin(), dist.end(), INF);
            dist[u] = 0;
            priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
            pq.push({0, u});
            while (!pq.empty()) {
                auto [d, x] = pq.top(); pq.pop();
                if (d != dist[x]) continue;
                if (x == v) break;
                for (auto &e : adj[x]) {
                    int y = e[0], wt = e[1];
                    if ((x == u && y == v) || (x == v && y == u)) continue;
                    if (dist[y] > d + wt) {
                        dist[y] = d + wt;
                        pq.push({dist[y], y});
                    }
                }
            }
            if (dist[v] != INF) ans = min(ans, dist[v] + w);
        }
        return ans;
    }
};
