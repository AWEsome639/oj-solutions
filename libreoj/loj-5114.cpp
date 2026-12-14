#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, W, H;
    cin >> n >> W >> H;
    vector<ll> X(n), Y(n);
    for (int i = 0; i < n; ++i) cin >> X[i] >> Y[i];

    auto dist2 = [&](int a, int b) {
        ll dx = X[a] - X[b], dy = Y[a] - Y[b];
        return dx * dx + dy * dy;
    };
    auto inside = [&](int c, long double r) {
        return r <= (long double)X[c] && r <= (long double)(W - X[c]) &&
               r <= (long double)Y[c] && r <= (long double)(H - Y[c]);
    };

    ll ans = 0;
    for (int a = 0; a < n; ++a) {
        for (int b = 0; b < n; ++b) {
            if (b == a) continue;
            long double r1 = sqrtl((long double)dist2(a, b));
            if (!inside(a, r1)) continue;
            for (int c = 0; c < n; ++c) {
                if (c == a || c == b) continue;
                for (int d = 0; d < n; ++d) {
                    if (d == a || d == b || d == c) continue;
                    long double r2 = sqrtl((long double)dist2(c, d));
                    if (!inside(c, r2)) continue;
                    long double dc = sqrtl((long double)dist2(a, c));
                    if (dc + r2 < r1) ++ans;
                }
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(N^4), Memory: O(N)
