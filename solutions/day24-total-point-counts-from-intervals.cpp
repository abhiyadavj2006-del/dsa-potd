// Day 24 — Total Point Counts from Intervals (Easy)
// Date: 22 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/total-point-counts-from-intervals/1
// Approach: Use a difference array — add count at l and subtract it after r,
// so each interval update is O(1). A single prefix-sum pass then gives
// every point's total.
// Complexity: Time O(n + intervals), Space O(n).

class Solution {
  public:
    vector<int> pointCounts(int n, vector<vector<int>> &intervals) {
        vector<long long> diff(n + 1, 0);
        for (auto &in : intervals) {
            int l = in[0], r = in[1], c = in[2];
            diff[l] += c;
            if (r + 1 < n) diff[r + 1] -= c;
        }
        vector<int> ans(n);
        long long cur = 0;
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            ans[i] = (int)cur;
        }
        return ans;
    }
};
