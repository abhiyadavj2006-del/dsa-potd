// Day 19 — Graph is Tree or Not (Medium)
// Date: 17 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/is-it-a-tree/1
// Approach: A tree on V vertices has exactly V-1 edges and no cycles. Check the
// edge count first, then run Union-Find (DSU) over the edges — if any edge connects
// two vertices already in the same set, there is a cycle (this also catches
// self-loops and multiple edges). V-1 edges with no cycle guarantees connectivity.
// Complexity: Time O(V + E·α(V)), Space O(V).

class Solution {
  public:
    bool isTree(int V, vector<vector<int>> &edges) {
        if ((int)edges.size() != V - 1) return false;
        vector<int> parent(V);
        iota(parent.begin(), parent.end(), 0);
        function<int(int)> find = [&](int x) {
            return parent[x] == x ? x : parent[x] = find(parent[x]);
        };
        for (auto &e : edges) {
            int ru = find(e[0]), rv = find(e[1]);
            if (ru == rv) return false;
            parent[ru] = rv;
        }
        return true;
    }
};
