// Day 29 — Lexicographically Largest Bitonic Sequence (Easy)
// Date: 27 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/lexicographically-largest-bitonic-sequence--104046/1
// Approach: With m = r - l + 1 distinct values, the longest bitonic
// sequence is 2m - 1, so return {-1} if n is larger. Otherwise put the
// peak at r and use the fewest possible elements before it
// (a = max(1, n - m)), climbing r-a, ..., r-1, r and then descending
// r-1, r-2, ... — that maximises the first element, hence the sequence.
// Complexity: Time O(n), Space O(n).

class Solution {
  public:
    vector<int> bitonicArray(int n, int l, int r) {
        long long m = (long long)r - l + 1;
        if (n > 2 * m - 1) return {-1};
        long long a = max(1LL, (long long)n - m);
        long long b = (long long)n - 1 - a;
        vector<int> ans;
        ans.reserve(n);
        for (long long i = 0; i < a; i++) ans.push_back((int)(r - a + i));
        ans.push_back(r);
        for (long long i = 1; i <= b; i++) ans.push_back((int)(r - i));
        return ans;
    }
};
