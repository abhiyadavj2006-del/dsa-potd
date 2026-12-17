// Day 20 — Shortest Path from Source to Destination (Medium)
// Date: 18 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/shortest-path-in-weighted-undirected-graph/1
// Approach: Run Dijkstra from src and from dest to get shortest distances from
// both ends. If dest is unreachable, return {-1}. Otherwise walk from src,
// at each step picking the smallest neighbour that still lies on a shortest
// path (distSrc[cur] + w + distDest[next] equals the total shortest distance
// and distSrc[next] == distSrc[cur] + w) — this greedy choice gives the
// lexicographically smallest shortest path.
// Complexity: Time O((V + E) log V), Space O(V).

class Solution {
  public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {
        int V = adj.size();
        const long long INF = 4e18;
        auto dijkstra = [&](int start) {
            vector<long long> dist(V + 1, INF);
            priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
            dist[start] = 0;
            pq.push({0, start});
            while (!pq.empty()) {
                auto [d, u] = pq.top(); pq.pop();
                if (d != dist[u]) continue;
                for (auto &e : adj[u - 1]) {
                    int v = e[0];
                    long long nd = d + e[1];
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        pq.push({nd, v});
                    }
                }
            }
            return dist;
        };
        vector<long long> distSrc = dijkstra(src);
        if (distSrc[dest] == INF) return {-1};
        vector<long long> distDest = dijkstra(dest);
        long long total = distSrc[dest];
        vector<int> path;
        int cur = src;
        path.push_back(cur);
        while (cur != dest) {
            int best = -1;
            for (auto &e : adj[cur - 1]) {
                int v = e[0];
                long long w = e[1];
                if (distSrc[cur] + w + distDest[v] == total &&
                    distSrc[v] == distSrc[cur] + w) {
                    if (best == -1 || v < best) best = v;
                }
            }
            if (best == -1) return {-1};
            cur = best;
            path.push_back(cur);
        }
        return path;
    }
};
