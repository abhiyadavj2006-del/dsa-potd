// Day 2 — Count Paths Between Two Vertices (Medium)
// Date: 30 Nov 2026
// Problem: https://www.geeksforgeeks.org/problems/possible-paths-between-2-vertices-1587115620/1
// Approach: Topological sort (Kahn's algorithm) + DP in reverse topological order. dp[x] = number
// of paths from x to v; dp[v] = 1; for every other node dp[node] = sum of dp[neighbour] mod 1e9+7.
// Answer dp[u]. Time O(V+E), space O(V). (Memoised DFS would also work but recursion depth up to
// 5*10^4 risks stack overflow, so iterative topo + DP.)

class Solution {
  public:
    int countPaths(vector<vector<int>>& adj, int u, int v) {
        const int MOD = 1000000007;
        int n = adj.size();
        vector<int> indeg(n, 0);
        for (int i = 0; i < n; i++)
            for (int nb : adj[i]) indeg[nb]++;
        queue<int> q;
        for (int i = 0; i < n; i++)
            if (indeg[i] == 0) q.push(i);
        vector<int> topo;
        while (!q.empty()) {
            int node = q.front(); q.pop();
            topo.push_back(node);
            for (int nb : adj[node]) {
                if (--indeg[nb] == 0) q.push(nb);
            }
        }
        vector<long long> dp(n, 0);
        dp[v] = 1;
        for (int i = (int)topo.size() - 1; i >= 0; i--) {
            int node = topo[i];
            if (node == v) continue;
            long long sum = 0;
            for (int nb : adj[node]) sum = (sum + dp[nb]) % MOD;
            dp[node] = sum;
        }
        return (int)dp[u];
    }
};
