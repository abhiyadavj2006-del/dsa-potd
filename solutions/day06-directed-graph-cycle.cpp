// Day 6 — Directed Graph Cycle (Medium)
// Date: 4 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/detect-cycle-in-a-directed-graph/1
// Approach: Kahn's algorithm (topological sort): compute indegree of every vertex, queue all
// zero-indegree vertices, repeatedly remove a vertex and decrement its neighbours' indegrees. If
// every vertex gets processed, the graph is acyclic; any vertex left unprocessed is part of (or
// downstream of) a cycle — including self-loops, which keep their own indegree at 1. Iterative, so
// no recursion-depth risk at V = 10^5. Time O(V+E), space O(V).

class Solution {
  public:
    bool isCyclic(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> indeg(n, 0);
        for (int u = 0; u < n; u++)
            for (int v : adj[u]) indeg[v]++;
        queue<int> q;
        for (int i = 0; i < n; i++)
            if (indeg[i] == 0) q.push(i);
        int processed = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            processed++;
            for (int v : adj[u]) {
                if (--indeg[v] == 0) q.push(v);
            }
        }
        return processed != n;
    }
};
