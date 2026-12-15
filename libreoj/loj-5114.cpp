#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    ll W, H;
    if (scanf("%d %lld %lld", &n, &W, &H) != 3) return 0;
    vector<ll> X(n), Y(n), lim2(n);
    for (int i = 0; i < n; ++i) {
        scanf("%lld %lld", &X[i], &Y[i]);
        ll d1 = min(X[i], W - X[i]);
        ll d2 = min(Y[i], H - Y[i]);
        ll lim = min(d1, d2);
        lim2[i] = lim * lim;
    }
    static ll dist2[55][55];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            ll dx = X[i] - X[j], dy = Y[i] - Y[j];
            dist2[i][j] = dx * dx + dy * dy;
        }
    }
    ll ans = 0;
    for (int a = 0; a < n; ++a) {
        for (int b = 0; b < n; ++b) {
            if (b == a) continue;
            ll r1s = dist2[a][b];
            if (r1s > lim2[a]) continue;
            for (int c = 0; c < n; ++c) {
                if (c == a || c == b) continue;
                if (r1s <= 0) continue;
                for (int d = 0; d < n; ++d) {
                    if (d == a || d == b || d == c) continue;
                    ll r2s = dist2[c][d];
                    if (r2s > lim2[c]) continue;
                    ll dcs = dist2[a][c];
                    /* sqrt(r1s) > sqrt(r2s) + sqrt(dcs), all exact in integers */
                    ll x = r1s - r2s - dcs;
                    if (x <= 0) continue;
                    if (x * x > 4LL * r2s * dcs) ++ans;
                }
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(N^4), Memory: O(N^2)
