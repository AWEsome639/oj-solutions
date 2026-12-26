#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> p(n + 1, 0);
    p[0] = 1;
    for (int m = 1; m <= n; m++) {
        long long s = 0;
        for (int k = 1;; k++) {
            int g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            int g2 = k * (3 * k + 1) / 2;
            long long val = p[m - g1];
            if (g2 <= m) val += p[m - g2];
            if (k & 1) s += val;
            else s -= val;
        }
        s %= MOD;
        if (s < 0) s += MOD;
        p[m] = (int)s;
    }
    vector<int> ans = p;
    for (long long i = 1; i * (i + 1) <= n; i++) {
        int t = (int)(i * (i + 1));
        for (int m = n; m >= t; m--) {
            int v = ans[m] - ans[m - t];
            if (v < 0) v += MOD;
            ans[m] = v;
        }
    }
    printf("%d\n", ans[n]);
    return 0;
}
