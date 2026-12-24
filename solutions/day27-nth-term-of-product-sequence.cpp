// Day 27 — Nth Term of Product Sequence (Medium)
// Date: 25 Dec 2026
// Problem: https://www.geeksforgeeks.org/problems/nth-term-in-product-of-previous-k-terms-series/1
// Approach: Consecutive terms share k-1 factors, so F(i) = F(i-1)^2 / F(i-k-1).
// Compute each term modulo 1e9+7 using the modular inverse (Fermat's little
// theorem) instead of multiplying k terms every time.
// Complexity: Time O(n log MOD), Space O(n).

class Solution {
  public:
    int findNthTerm(int n, vector<int>& arr) {
        const long long MOD = 1000000007LL;
        int k = (int)arr.size();
        if (n < k) return (int)(arr[n] % MOD);
        vector<long long> F(n + 1);
        long long prod = 1;
        for (int i = 0; i < k; i++) {
            F[i] = arr[i] % MOD;
            prod = prod * F[i] % MOD;
        }
        F[k] = prod;
        for (int i = k + 1; i <= n; i++) {
            // F(i) = F(i-1)^2 / F(i-k-1)
            long long inv = modpow(F[i - k - 1], MOD - 2, MOD);
            F[i] = F[i - 1] * F[i - 1] % MOD * inv % MOD;
        }
        return (int)F[n];
    }
  private:
    long long modpow(long long a, long long e, long long MOD) {
        long long r = 1;
        while (e) {
            if (e & 1) r = r * a % MOD;
            a = a * a % MOD;
            e >>= 1;
        }
        return r;
    }
};
