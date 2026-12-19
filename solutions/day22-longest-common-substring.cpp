// Day 22 — Longest Common Substring (Medium)
// Date: 20 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/longest-common-substring1452/1
// Approach: Two-row DP — dp[j] is the length of the common substring ending
// at s1[i-1] and s2[j-1]; on a character match it extends the diagonal by 1,
// otherwise it resets to 0. Track the maximum.
// Complexity: Time O(n*m), Space O(m).

class Solution {
  public:
    int longCommSubstr(string& s1, string& s2) {
        int n = s1.size(), m = s2.size();
        if (n == 0 || m == 0) return 0;
        vector<int> prev(m + 1, 0), cur(m + 1, 0);
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            fill(cur.begin(), cur.end(), 0);
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    cur[j] = prev[j - 1] + 1;
                    ans = max(ans, cur[j]);
                }
            }
            swap(prev, cur);
        }
        return ans;
    }
};
