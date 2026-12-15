// Day 7 — Count Strongly Connected Components (Medium)
// Date: 5 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/strongly-connected-components-kosarajus-algo/1
// Approach: Kosaraju's algorithm: (1) DFS on the graph, recording vertices in finish order; (2) DFS
// on the reversed graph, processing vertices in reverse finish order — each DFS tree is one SCC.
// Fully iterative, so no recursion-depth risk at V = 10^5. Time O(V+E), space O(V+E).

class Solution {
  public:
    int countSCC(vector<vector<int>>& adj) {
        int n = (int)adj.size();
        if (n == 0) return 0;
        vector<char> vis(n, 0);
        vector<int> order;
        order.reserve(n);
        for (int s = 0; s < n; s++) {
            if (vis[s]) continue;
            vector<pair<int,int>> st;
            st.emplace_back(s, 0);
            vis[s] = 1;
            while (!st.empty()) {
                int u = st.back().first;
                int &i = st.back().second;
                if (i < (int)adj[u].size()) {
                    int v = adj[u][i++];
                    if (!vis[v]) {
                        vis[v] = 1;
                        st.emplace_back(v, 0);
                    }
                } else {
                    order.push_back(u);
                    st.pop_back();
                }
            }
        }
        vector<vector<int>> radj(n);
        for (int u = 0; u < n; u++)
            for (int v : adj[u]) radj[v].push_back(u);
        fill(vis.begin(), vis.end(), 0);
        int scc = 0;
        vector<int> stack;
        for (int idx = n - 1; idx >= 0; idx--) {
            int s = order[idx];
            if (vis[s]) continue;
            scc++;
            stack.clear();
            stack.push_back(s);
            vis[s] = 1;
            while (!stack.empty()) {
                int u = stack.back(); stack.pop_back();
                for (int v : radj[u]) {
                    if (!vis[v]) {
                        vis[v] = 1;
                        stack.push_back(v);
                    }
                }
            }
        }
        return scc;
    }
};
