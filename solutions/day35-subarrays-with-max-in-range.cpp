// Day 35 — Subarrays with Max in Range (Medium)
// Date: 2 Jan 2027
// Problem: https://www.geeksforgeeks.org/problems/number-of-subarrays-with-maximum-values-in-given-range5949/1
// Approach: Count subarrays with maximum <= r, then subtract those with
// maximum <= l-1. For a limit, each run of elements <= limit contributes
// 1 + 2 + ... + len subarrays ending at each position.
// Complexity: Time O(n), Space O(1).

class Solution {
  public:
    int countSubarrays(vector<int>& arr, int l, int r) {
        auto countAtMost = [&](int limit) -> long long {
            long long total = 0, len = 0;
            for (int x : arr) {
                if (x <= limit) { len++; total += len; }
                else len = 0;
            }
            return total;
        };
        return (int)(countAtMost(r) - countAtMost(l - 1));
    }
};
