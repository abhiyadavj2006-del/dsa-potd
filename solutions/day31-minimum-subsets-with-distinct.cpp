// Day 31 — Minimum Subsets with Distinct (Easy)
// Date: 29 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/minimum-subsets-with-distinct-elements/1
// Approach: The answer is the maximum frequency of any element — that many
// copies must go in different subsets, and that many subsets always suffice.
// Count frequencies with a hash map and track the maximum.
// Complexity: Time O(n), Space O(n).

class Solution {
  public:
    int minSubsets(vector<int>& arr) {
        unordered_map<int,int> freq;
        int ans = 0;
        for (int x : arr) ans = max(ans, ++freq[x]);
        return ans;
    }
};
