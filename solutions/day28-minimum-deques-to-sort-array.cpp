// Day 28 — Minimum Deques to Sort Array (Medium)
// Date: 26 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/minimum-deques-to-sort-an-array/1
// Approach: Sort the values and look at where each value appears in the
// original array. A value that arrives after both of its neighbours in
// sorted order cannot join both sides, so it forces a new deque.
// Answer = (number of such "peaks") + 1.
// Complexity: Time O(n log n), Space O(n).

class Solution {
  public:
    int minDeques(vector<int>& arr) {
        int n = (int)arr.size();
        if (n <= 1) return n;
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return arr[a] < arr[b]; });
        // idx[rank] = position of that value in arr
        int peaks = 0;
        for (int i = 1; i + 1 < n; i++) {
            if (idx[i] > idx[i - 1] && idx[i] > idx[i + 1]) peaks++;
        }
        return peaks + 1;
    }
};
