// Day 34 — Split into Sorted Subsequences (Medium)
// Date: 1 Jan 2027
// Problem: https://www.geeksforgeeks.org/problems/split-into-subsequences/1
// Approach: Keep the last element of each open subsequence in a multiset.
// For each x, attach it to the subsequence whose last element is the smallest
// one greater than x (upper_bound) and replace that last with x; if none
// exists, start a new subsequence.
// Complexity: Time O(n log n), Space O(n).

class Solution {
  public:
    int minDecreasingSub(vector<int>& A) {
        multiset<int> tails;
        for (int x : A) {
            auto it = tails.upper_bound(x);
            if (it != tails.end()) tails.erase(it);
            tails.insert(x);
        }
        return (int)tails.size();
    }
};
