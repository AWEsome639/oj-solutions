#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int X, Y;
    if (!(cin >> X >> Y)) return 0;

    const int MOD = 1000000007;
    int W = 1 << Y;
    int S = 1 << (2 * Y);

    vector<unsigned char> valid((size_t)S * W, 0);

    for (int q = 0; q < W; ++q) {
        for (int p = 0; p < W; ++p) {
            int st = (q << Y) | p;
            for (int m = 0; m < W; ++m) {
                bool ok = true;

                /* Check pairs between the new row m and the previous row p:
                   row difference 1, column difference 2.
                   Both middle squares must contain horses to block both directions. */
                for (int a = 0; a < Y && ok; ++a) {
                    if (!((m >> a) & 1)) continue;
                    for (int d = -2; d <= 2 && ok; d += 4) {
                        int b = a + d;
                        if (b < 0 || b >= Y) continue;
                        if (!((p >> b) & 1)) continue;
                        int mid = (a + b) >> 1;
                        if (!((p >> mid) & 1) || !((m >> mid) & 1)) {
                            ok = false;
                        }
                    }
                }

                /* Check pairs between the new row m and row q two steps above:
                   row difference 2, column difference 1.
                   Both squares in row p must be occupied. */
                for (int a = 0; a < Y && ok; ++a) {
                    if (!((m >> a) & 1)) continue;
                    for (int d = -1; d <= 1 && ok; d += 2) {
                        int b = a + d;
                        if (b < 0 || b >= Y) continue;
                        if (!((q >> b) & 1)) continue;
                        if (!((p >> a) & 1) || !((p >> b) & 1)) {
                            ok = false;
                        }
                    }
                }

                valid[(size_t)st * W + m] = ok ? 1 : 0;
            }
        }
    }

    vector<int> dp(S, 0), ndp(S, 0);
    dp[0] = 1;

    for (int row = 0; row < X; ++row) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int st = 0; st < S; ++st) {
            int cur = dp[st];
            if (cur == 0) continue;

            int p = st & (W - 1);
            size_t base = (size_t)st * W;
            for (int m = 0; m < W; ++m) {
                if (!valid[base + m]) continue;
                int nxt = (p << Y) | m;
                int val = ndp[nxt] + cur;
                if (val >= MOD) val -= MOD;
                ndp[nxt] = val;
            }
        }
        dp.swap(ndp);
    }

    int ans = 0;
    for (int v : dp) {
        ans += v;
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans << '\n';
    return 0;
}
