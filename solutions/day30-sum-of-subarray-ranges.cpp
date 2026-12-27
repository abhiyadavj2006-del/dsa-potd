// Day 30 — Sum of Subarray Ranges (Medium)
// Date: 28 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/sum-of-subarray-ranges--102202/1
// Approach: Sum of subarray ranges = (sum of subarray maximums) -
// (sum of subarray minimums). A monotonic stack finds, for each element,
// how many subarrays it is the max (and min) of, using strict/non-strict
// boundaries so duplicates are counted once.
// Complexity: Time O(n), Space O(n).

class Solution {
  public:
    int subarrayRanges(vector<int>& arr) {
        int n = (int)arr.size();
        long long total = 0;
        vector<int> st;
        // Sum of subarray maximums: prev strictly greater, next greater-or-equal
        vector<int> left(n), right(n);
        for (int i = 0; i < n; i++) {
            while (!st.empty() && arr[st.back()] <= arr[i]) st.pop_back();
            left[i] = st.empty() ? -1 : st.back();
            st.push_back(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && arr[st.back()] < arr[i]) st.pop_back();
            right[i] = st.empty() ? n : st.back();
            st.push_back(i);
        }
        for (int i = 0; i < n; i++)
            total += (long long)arr[i] * (i - left[i]) * (right[i] - i);
        // Sum of subarray minimums: prev strictly smaller, next smaller-or-equal
        st.clear();
        for (int i = 0; i < n; i++) {
            while (!st.empty() && arr[st.back()] >= arr[i]) st.pop_back();
            left[i] = st.empty() ? -1 : st.back();
            st.push_back(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && arr[st.back()] > arr[i]) st.pop_back();
            right[i] = st.empty() ? n : st.back();
            st.push_back(i);
        }
        for (int i = 0; i < n; i++)
            total -= (long long)arr[i] * (i - left[i]) * (right[i] - i);
        return (int)total;
    }
};
