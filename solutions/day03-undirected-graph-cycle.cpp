// Day 3 — Undirected Graph Cycle (Medium)
// Date: 1 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1
// Approach: BFS with parent tracking, run over every component. A visited neighbour that is not the
// parent means a back edge → cycle. Iterative BFS avoids recursion-depth risk at V up to 5×10^4.
// Time O(V+E), space O(V).

class Solution {
  public:
    bool isCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> visited(n, 0);
        for (int start = 0; start < n; start++) {
            if (visited[start]) continue;
            queue<pair<int,int>> q;
            visited[start] = 1;
            q.push({start, -1});
            while (!q.empty()) {
                auto [node, parent] = q.front(); q.pop();
                for (int nb : adj[node]) {
                    if (!visited[nb]) {
                        visited[nb] = 1;
                        q.push({nb, node});
                    } else if (nb != parent) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
};
