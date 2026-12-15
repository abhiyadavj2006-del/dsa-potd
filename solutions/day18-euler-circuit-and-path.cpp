// Day 18 — Euler Circuit and Path (Medium)
// Date: 16 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/euler-circuit-and-path/1
// Approach: BFS from the first vertex with non-zero degree to confirm all vertices with
// edges lie in one connected component (isolated vertices ignored; disconnected -> 0).
// Then count odd-degree vertices: 0 odd -> Eulerian circuit (2), exactly 2 odd ->
// Eulerian path (1), otherwise neither (0). No edges at all -> 2.
// Complexity: Time O(V+E), Space O(V).

class Solution {
  public:
    int isEulerCircuit(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> degree(n, 0);
        int start = -1;
        for (int i = 0; i < n; i++) {
            degree[i] = (int)adj[i].size();
            if (degree[i] > 0 && start == -1) start = i;
        }
        if (start == -1) return 2;
        vector<char> visited(n, 0);
        queue<int> q;
        q.push(start);
        visited[start] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (v >= 0 && v < n && !visited[v]) {
                    visited[v] = 1;
                    q.push(v);
                }
            }
        }
        for (int i = 0; i < n; i++) {
            if (degree[i] > 0 && !visited[i]) return 0;
        }
        int odd = 0;
        for (int d : degree) if (d % 2 != 0) odd++;
        if (odd == 0) return 2;
        if (odd == 2) return 1;
        return 0;
    }
};
