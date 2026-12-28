#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    while (n--) {
        int m, s;
        cin >> m >> s;
        int h = (s + 1) / 2;
        vector<long long> coef(h, 0);
        long long pow10 = 1;
        for (int i = 0; i < s; ++i) pow10 = (pow10 * 10) % m;
        // compute coefficients
        for (int i = 0; i < h; ++i) {
            long long p1 = 1, p2 = 1;
            for (int j = 0; j < s - 1 - i; ++j) p1 = (p1 * 10) % m;
            for (int j = 0; j < i; ++j) p2 = (p2 * 10) % m;
            if (s % 2 == 0) {
                coef[i] = (p1 + p2) % m;
            } else {
                if (i == h - 1) {
                    coef[i] = p2; // 10^(h-1) mod m
                } else {
                    coef[i] = (p1 + p2) % m;
                }
            }
        }
        vector<long long> dp(m, 0);
        dp[0] = 1;
        for (int i = 0; i < h; ++i) {
            vector<long long> ndp(m, 0);
            int dmin = (i == 0) ? 1 : 0;
            int dmax = 9;
            for (int d = dmin; d <= dmax; ++d) {
                long long add = (d * coef[i]) % m;
                for (int r = 0; r < m; ++r) {
                    if (dp[r] == 0) continue;
                    int nr = (r + add) % m;
                    ndp[nr] += dp[r];
                }
            }
            dp.swap(ndp);
        }
        cout << dp[0] << "\n";
    }
    return 0;
}
