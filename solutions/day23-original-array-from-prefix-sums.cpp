// Day 23 — Original Array from Prefix Sums (Easy)
// Date: 21 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/original-array-from-prefix-sums/1
// Approach: Walk from the end backwards: each original element is
// presum[i] - presum[i-1], and the first element stays as is. Doing it
// in reverse lets us reuse the same array.
// Complexity: Time O(n), Space O(1).

class Solution {
  public:
    vector<int> decodeArray(vector<int> &presum) {
        for (int i = (int)presum.size() - 1; i > 0; i--) {
            presum[i] -= presum[i - 1];
        }
        return presum;
    }
};
