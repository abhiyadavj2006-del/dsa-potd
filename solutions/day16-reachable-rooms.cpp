// Day 16 — Reachable Rooms (Hard)
// Date: 14 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/kill-captain-america0228/1
// Approach: Kosaraju SCC + condensation DAG: rooms reachable from everywhere are exactly the unique
// sink SCC (every node's maximal path in the DAG ends at the unique sink, and sink nodes mutually
// reach each other; no non-sink node is reachable from the sink). Answer is the sink SCC's size if
// there is exactly one sink, else 0. Iterative DFS to avoid recursion depth. Time O(n + gates),
// space O(n + gates).

class Solution {
  public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> g(n), rg(n);
        for (auto &e : gates) {
            int u = e[0] - 1, v = e[1] - 1;
            if (u < 0 || u >= n || v < 0 || v >= n) continue;
            g[u].push_back(v);
            rg[v].push_back(u);
        }
        vector<char> used(n, 0);
        vector<int> order;
        order.reserve(n);
        for (int s = 0; s < n; s++) if (!used[s]) {
            vector<pair<int,int>> st;
            st.emplace_back(s, 0);
            used[s] = 1;
            while (!st.empty()) {
                int u = st.back().first;
                int &i = st.back().second;
                if (i < (int)g[u].size()) {
                    int v = g[u][i++];
                    if (!used[v]) { used[v] = 1; st.emplace_back(v, 0); }
                } else {
                    order.push_back(u);
                    st.pop_back();
                }
            }
        }
        vector<int> comp(n, -1);
        int cid = 0;
        for (int idx = n - 1; idx >= 0; idx--) {
            int s = order[idx];
            if (comp[s] != -1) continue;
            vector<int> st = {s};
            comp[s] = cid;
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                for (int v : rg[u]) if (comp[v] == -1) {
                    comp[v] = cid;
                    st.push_back(v);
                }
            }
            cid++;
        }
        vector<int> sz(cid, 0);
        for (int c : comp) sz[c]++;
        vector<char> hasOut(cid, 0);
        for (auto &e : gates) {
            int u = e[0] - 1, v = e[1] - 1;
            if (u < 0 || u >= n || v < 0 || v >= n) continue;
            if (comp[u] != comp[v]) hasOut[comp[u]] = 1;
        }
        int sinks = 0, ans = 0;
        for (int c = 0; c < cid; c++) if (!hasOut[c]) { sinks++; ans = sz[c]; }
        return sinks == 1 ? ans : 0;
    }
};
