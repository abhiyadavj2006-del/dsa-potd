// Day 9 — Shortest Path with at most k Nodes (Medium)
// Date: 7 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/shortest-path-with-at-most-k-nodes/1
// Approach: At most k intermediate nodes = at most k+1 edges. Bellman-Ford style DP: relax all
// edges k+1 times, each round from the previous round's distances (so a path uses at most one more
// edge per round). Time O(k·E), space O(V).

class Solution {
  public:
    int findCheapestCost(int V, vector<vector<int>>& edges, int src, int dst, int k) {
        const int INF = 1e9;
        vector<int> dist(V, INF);
        dist[src] = 0;
        // at most k intermediate nodes => at most k+1 edges
        for (int i = 0; i <= k; i++) {
            vector<int> ndist = dist;
            for (auto &e : edges) {
                int u = e[0], v = e[1], w = e[2];
                if (dist[u] != INF) ndist[v] = min(ndist[v], dist[u] + w);
            }
            dist = ndist;
        }
        return dist[dst] == INF ? -1 : dist[dst];
    }
};
