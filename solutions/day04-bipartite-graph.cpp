// Day 4 — Bipartite Graph (Medium)
// Date: 2 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/bipartite-graph/1
// Approach: BFS 2-colouring over every component: colour the start vertex 0, give each uncoloured
// neighbour the opposite colour; if a neighbour already has the same colour as the current vertex,
// the graph is not bipartite. Iterative BFS avoids recursion-depth risk at V up to 5×10^4. Time
// O(V+E), space O(V).

class Solution {
  public:
    bool isBipartite(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> color(n, -1);
        for (int start = 0; start < n; start++) {
            if (color[start] != -1) continue;
            color[start] = 0;
            queue<int> q;
            q.push(start);
            while (!q.empty()) {
                int node = q.front(); q.pop();
                for (int nb : adj[node]) {
                    if (color[nb] == -1) {
                        color[nb] = color[node] ^ 1;
                        q.push(nb);
                    } else if (color[nb] == color[node]) {
                        return false;
                    }
                }
            }
        }
        return true;
    }
};
