#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<ll> ys(n), rs(n);
    for (int i = 0; i < n; i++) cin >> ys[i] >> rs[i];
    vector<int> lg(n + 1, 0);
    for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    int K = lg[n] + 1;
    vector<vector<ll>> st(K, vector<ll>(n));
    for (int i = 0; i < n; i++) st[0][i] = rs[i];
    for (int k = 1; k < K; k++) {
        int len = 1 << k;
        for (int i = 0; i + len <= n; i++)
            st[k][i] = max(st[k - 1][i], st[k - 1][i + (len >> 1)]);
    }
    auto rmq = [&](int l, int r) -> ll {
        if (l > r) return LLONG_MIN;
        int k = lg[r - l + 1];
        return max(st[k][l], st[k][r - (1 << k) + 1]);
    };
    int m;
    cin >> m;
    while (m--) {
        ll Y, X;
        cin >> Y >> X;
        int iy = (int)(lower_bound(ys.begin(), ys.end(), Y) - ys.begin());
        int ix = (int)(lower_bound(ys.begin(), ys.end(), X) - ys.begin());
        bool ky = (iy < n && ys[iy] == Y);
        bool kx = (ix < n && ys[ix] == X);
        int L = (int)(upper_bound(ys.begin(), ys.end(), Y) - ys.begin());
        int R = (int)(lower_bound(ys.begin(), ys.end(), X) - ys.begin()) - 1;
        ll maxMid = (L <= R) ? rmq(L, R) : LLONG_MIN;
        string ans;
        if (ky && kx) {
            if (rs[ix] > rs[iy] || (L <= R && maxMid >= rs[ix])) ans = "false";
            else if (ys[ix] - ys[iy] == ix - iy) ans = "true";
            else ans = "maybe";
        } else if (!ky && kx) {
            if (L <= R && maxMid >= rs[ix]) ans = "false";
            else ans = "maybe";
        } else if (ky && !kx) {
            if (L <= R && maxMid >= rs[iy]) ans = "false";
            else ans = "maybe";
        } else {
            ans = "maybe";
        }
        cout << ans << "\n";
    }
    return 0;
}
