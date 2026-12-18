// Day 21 — Minimize the Heights (Medium)
// Date: 19 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/minimize-the-heights3351/1
// Approach: Sort the heights. Try every split point: towers before the split
// are raised by k and towers from the split onward are lowered by k (skipping
// splits that would go negative), tracking the smallest possible max - min.
// Complexity: Time O(n log n), Space O(1) extra.

class Solution {
  public:
    int getMinDiff(vector<int> &arr, int k) {
        int n = arr.size();
        sort(arr.begin(), arr.end());
        int ans = arr[n - 1] - arr[0];
        for (int i = 1; i < n; i++) {
            if (arr[i] - k < 0) continue;
            int small = min(arr[0] + k, arr[i] - k);
            int large = max(arr[i - 1] + k, arr[n - 1] - k);
            ans = min(ans, large - small);
        }
        return ans;
    }
};
