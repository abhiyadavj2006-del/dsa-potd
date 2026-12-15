// Day 8 — Ancestor Nodes in DAG (Medium)
// Date: 6 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/ancestor-nodes-in-dag/1
// Approach: Topological sort (Kahn's algorithm), then propagate ancestor bitsets along edges in
// topo order: for edge u→v, ancestors[v] |= ancestors[u] ∪ {u}. Collecting set bits in ascending
// index order gives each vertex's ancestors sorted. Time O(V^2/wordsize + E), space
// O(V^2/wordsize).

class Solution {
  public:
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {
        int n = (int)adj.size();
        vector<int> indeg(n, 0);
        for (int u = 0; u < n; u++)
            for (int v : adj[u]) indeg[v]++;
        queue<int> q;
        for (int i = 0; i < n; i++)
            if (indeg[i] == 0) q.push(i);
        vector<int> topo;
        topo.reserve(n);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            topo.push_back(u);
            for (int v : adj[u]) {
                if (--indeg[v] == 0) q.push(v);
            }
        }
        const int MAXN = 1005;
        vector< bitset<MAXN> > anc(n);
        for (int u : topo) {
            for (int v : adj[u]) {
                anc[v] |= anc[u];
                anc[v].set(u);
            }
        }
        vector<vector<int>> ans(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                if (anc[i].test(j)) ans[i].push_back(j);
        }
        return ans;
    }
};
