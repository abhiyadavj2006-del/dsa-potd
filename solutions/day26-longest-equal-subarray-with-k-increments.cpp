// Day 26 — Longest Equal Subarray with K Increments (Medium)
// Date: 24 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/longest-equal-subarray-with-at-most-k-increments/1
// Approach: Sliding window. A window can be made equal by only incrementing
// to its maximum, costing size * max - sum. Maintain the window sum and a
// multiset for the maximum; shrink from the left while the cost exceeds k.
// Complexity: Time O(n log n), Space O(n).

class Solution {
  public:
    int longestEqualK(vector<int>& arr, int k) {
        multiset<int> ms;
        long long sum = 0;
        int left = 0, ans = 0;
        for (int right = 0; right < (int)arr.size(); right++) {
            ms.insert(arr[right]);
            sum += arr[right];
            while ((long long)ms.size() * (*ms.rbegin()) - sum > k) {
                ms.erase(ms.find(arr[left]));
                sum -= arr[left];
                left++;
            }
            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};
