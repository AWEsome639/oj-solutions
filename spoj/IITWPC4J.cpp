#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    static int pc[1 << 15];
    for (int i = 1; i < (1 << 15); ++i) pc[i] = pc[i >> 1] + (i & 1);
    cout << fixed << setprecision(6);
    while (T--) {
        int n;
        cin >> n;
        vector<double> p(n * n);
        for (int i = 0; i < n * n; ++i) cin >> p[i];
        int N = 1 << n, full = N - 1;
        vector<double> dp(N, 0.0);
        dp[0] = 1.0;
        for (int mask = 0; mask < N; ++mask) {
            int k = pc[mask];
            if (k >= n) continue;
            double cur = dp[mask];
            if (cur == 0.0) continue;
            const double *row = &p[k * n];
            int rem = full ^ mask;
            while (rem) {
                int b = rem & -rem;
                int j = __builtin_ctz((unsigned)b);
                dp[mask | b] += cur * row[j];
                rem -= b;
            }
        }
        cout << dp[full] << '\n';
    }
    return 0;
}
