// Day 33 — Initial Arrangement of Cards (Medium)
// Date: 31 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/card-rotation5834/1
// Approach: Simulate the removal order on positions instead of cards — at
// step k, advance k places in the remaining deck and place card k at that
// position. A Fenwick tree finds and deletes that position in O(log n).
// Complexity: Time O(n log n), Space O(n).
// Note: Day 32 (30 Dec) problem was not scheduled at the midnight checks and
// appeared later, so the 31-day streak reset; this is Day 1 of the new streak.

class Solution {
  public:
    vector<int> rotation(int n) {
        vector<int> bit(n + 2, 0);
        auto add = [&](int idx, int delta) {
            for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
        };
        for (int i = 1; i <= n; i++) add(i, 1);
        auto kth = [&](int k) {
            int idx = 0;
            int mask = 1;
            while ((mask << 1) <= n) mask <<= 1;
            for (int step = mask; step; step >>= 1) {
                int nxt = idx + step;
                if (nxt <= n && bit[nxt] < k) {
                    k -= bit[nxt];
                    idx = nxt;
                }
            }
            return idx + 1;
        };
        vector<int> ans(n);
        long long cur = 0;
        for (int k = 1; k <= n; k++) {
            int sz = n - k + 1;
            cur = (cur + k) % sz;
            int pos = kth((int)cur + 1);
            ans[pos - 1] = k;
            add(pos, -1);
            if (sz > 1) cur %= (sz - 1);
        }
        return ans;
    }
};
