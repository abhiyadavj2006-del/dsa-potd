// Day 5 — M-Coloring Problem (Medium)
// Date: 3 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/m-coloring-problem-1587115620/1
// Approach: Backtracking graph colouring: colour vertices one by one (0..V-1), trying each colour
// 1..m for the current vertex; a colour is safe if no neighbour already has it. If a colour leads
// to a full colouring, return true; otherwise backtrack and try the next colour. V ≤ 10, so worst
// case m^V is small. Time O(m^V), space O(V).

class Solution {
  public:
    bool isSafe(vector<vector<int>>& adj, vector<int>& color, int v, int c) {
        for (int nb : adj[v]) {
            if (color[nb] == c) return false;
        }
        return true;
    }
    bool solve(vector<vector<int>>& adj, int m, vector<int>& color, int v) {
        int n = adj.size();
        if (v == n) return true;
        for (int c = 1; c <= m; c++) {
            if (isSafe(adj, color, v, c)) {
                color[v] = c;
                if (solve(adj, m, color, v + 1)) return true;
                color[v] = 0;
            }
        }
        return false;
    }
    bool graphColoring(vector<vector<int>>& adj, int m) {
        int n = adj.size();
        vector<int> color(n, 0);
        return solve(adj, m, color, 0);
    }
};
