#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static const ll INV2 = 500000004LL;

ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll k;
    if (!(cin >> n >> k)) return 0;
    vector<ll> invPow2(n + 1), invDen(n + 1);
    invPow2[0] = 1;
    for (int i = 1; i <= n; i++) invPow2[i] = invPow2[i - 1] * INV2 % MOD;
    for (int i = 1; i <= n; i++) {
        ll den = (1 - invPow2[i] + MOD) % MOD;
        invDen[i] = modpow(den, MOD - 2);
    }

    vector<ll> prev(1, 1);
    for (int m = 2; m <= n; m++) {
        int v = (int)((k - 1) % m);
        int s = (int)(k % m);
        vector<int> f(m);
        for (int r = 0; r < m; r++) {
            int x = r - s;
            if (x < 0) x += m;
            f[r] = x;
        }
        vector<ll> c(m, 0);
        for (int r = 0; r < m; r++) {
            if (r == v) c[r] = 0;
            else c[r] = prev[f[r]] * INV2 % MOD;
        }
        vector<ll> cur(m, 0);
        vector<char> vis(m, 0);
        vector<int> cyc;
        for (int st = 0; st < m; st++) {
            if (vis[st]) continue;
            cyc.clear();
            int x = st;
            while (!vis[x]) {
                vis[x] = 1;
                cyc.push_back(x);
                x = f[x];
            }
            int L = (int)cyc.size();
            ll S = 0;
            for (int t = 0; t < L; t++) {
                S = (S + c[cyc[t]] * invPow2[t]) % MOD;
            }
            ll g0 = S * invDen[L] % MOD;
            cur[cyc[0]] = g0;
            ll gcur = g0;
            for (int t = 0; t + 1 < L; t++) {
                ll nxt = (gcur - c[cyc[t]] + MOD) % MOD * 2 % MOD;
                cur[cyc[t + 1]] = nxt;
                gcur = nxt;
            }
        }
        prev.swap(cur);
    }
    cout << prev[0] << "\n";
    return 0;
}
