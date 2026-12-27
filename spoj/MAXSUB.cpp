#include <bits/stdc++.h>
using namespace std;

// MAXSUB - Maximum Subset of Array
// For each test case, find the sum of the maximum non-empty subset
// and the number of such subsets modulo 1e9+9

const int MOD = 1000000009;

long long mod_pow(long long base, long long exp, long long mod) {
    long long res = 1;
    while (exp > 0) {
        if (exp & 1) res = res * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        long long max_sum = 0;
        int pos_cnt = 0, zero_cnt = 0;
        for (int i = 0; i < n; ++i) {
            if (a[i] > 0) {
                max_sum += a[i];
                ++pos_cnt;
            } else if (a[i] == 0) {
                ++zero_cnt;
            }
        }

        if (pos_cnt > 0) {
            // All positive numbers must be chosen, zeros can be chosen or not
            // Number of such subsets: 2^(zero_cnt)
            long long cnt = mod_pow(2, zero_cnt, MOD);
            cout << max_sum << " " << cnt << "\n";
        } else {
            // All numbers are <= 0
            // Find the maximum number
            long long mx = *max_element(a.begin(), a.end());
            if (mx < 0) {
                // Count how many times it appears
                int mx_cnt = 0;
                for (int i = 0; i < n; ++i) {
                    if (a[i] == mx) ++mx_cnt;
                }
                cout << mx << " " << mx_cnt << "\n";
            } else { // mx == 0
                // Number of non-empty subsets of zeros: 2^(zero_cnt) - 1
                long long cnt = (mod_pow(2, zero_cnt, MOD) - 1 + MOD) % MOD;
                cout << "0 " << cnt << "\n";
            }
        }
    }
    return 0;
}
