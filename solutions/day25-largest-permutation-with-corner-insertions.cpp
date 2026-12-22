// Day 25 — Largest Permutation with Corner Insertions (Easy)
// Date: 23 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/lexicographically-largest-permutation/1
// Approach: Keep the result in a deque. Prepend an element only when it is
// greater than or equal to the current front (a new maximum), otherwise
// append it — this keeps the largest possible element at the front.
// Complexity: Time O(n), Space O(n).

class Solution {
  public:
    vector<int> largestPermutation(vector<int> &arr) {
        deque<int> dq;
        for (int x : arr) {
            if (dq.empty() || x >= dq.front()) dq.push_front(x);
            else dq.push_back(x);
        }
        return vector<int>(dq.begin(), dq.end());
    }
};
