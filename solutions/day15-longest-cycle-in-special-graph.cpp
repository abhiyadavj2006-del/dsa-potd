// Day 15 — Longest Cycle in Special Graph (Hard)
// Date: 13 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/length-of-longest-cycle-in-a-graph/1
// Approach: Visited-timestamp walk on a functional graph: from each unvisited node, follow the
// single outgoing edge recording the step index at which each node was first seen in this
// traversal. If the walk revisits a node from the same traversal, the difference in step indices is
// the cycle length; keep the maximum. Mark walked nodes done so each node is processed once. Time
// O(n), space O(n).

class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = (int)adj.size();
        vector<int> seen(n, 0), pos(n, -1);
        vector<char> done(n, 0);
        int ans = -1, iter = 1;
        for (int s = 0; s < n; s++) {
            if (done[s]) continue;
            int cur = s, step = 0;
            while (cur != -1 && !done[cur] && seen[cur] != iter) {
                seen[cur] = iter;
                pos[cur] = step++;
                cur = adj[cur].empty() ? -1 : adj[cur][0];
            }
            if (cur != -1 && !done[cur] && seen[cur] == iter)
                ans = max(ans, step - pos[cur]);
            cur = s;
            while (cur != -1 && !done[cur]) {
                done[cur] = 1;
                cur = adj[cur].empty() ? -1 : adj[cur][0];
            }
            iter++;
        }
        return ans;
    }
};
