#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007LL;
const ll INV2 = 500000004LL;
const ll INV6 = 166666668LL;

ll n, sq;
int tot, cnt;
int p[100005];
bool vis[100005];
ll sp0[100005], sp1[100005];
ll w[200005], g0[200005], g1[200005];
int id1[100005], id2[200005];

inline int getid(ll x) {
    if (x <= sq) return id1[x];
    return id2[n / x];
}

ll S(ll x, int y) {
    if (x <= 1 || p[y] >= x) return 0;
    int ix = getid(x);
    ll res = (g1[ix] - sp1[y] - g0[ix] + sp0[y]) % MOD;
    res = (res + 2 * MOD) % MOD;

    for (int j = y + 1; j <= tot && (ll)p[j] * p[j] <= x; ++j) {
        ll pe = p[j];
        while (pe * p[j] <= x) {
            ll fpe = (pe % MOD) * ((pe - 1) % MOD) % MOD;
            res += fpe * S(x / pe, j) % MOD;
            if (res >= MOD) res -= MOD;

            ll pn = pe * p[j];
            ll fpn = (pn % MOD) * ((pn - 1) % MOD) % MOD;
            res += fpn;
            if (res >= MOD) res -= MOD;

            pe = pn;
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    sq = (ll)sqrt((long double)n);
    while ((sq + 1) * (sq + 1) <= n) ++sq;
    while (sq * sq > n) --sq;

    for (int i = 2; i <= sq; ++i) {
        if (!vis[i]) {
            p[++tot] = i;
            sp0[tot] = (sp0[tot - 1] + i) % MOD;
            sp1[tot] = (sp1[tot - 1] + (ll)i * i) % MOD;
        }
        for (int j = 1; j <= tot && (ll)i * p[j] <= sq; ++j) {
            vis[i * p[j]] = true;
            if (i % p[j] == 0) break;
        }
    }
    p[0] = 1;

    for (ll l = 1, r; l <= n; l = r + 1) {
        ll v = n / l;
        r = n / v;
        w[++cnt] = v;

        if (v <= sq) id1[v] = cnt;
        else id2[n / v] = cnt;

        ll a = v % MOD;
        ll b = (v + 1) % MOD;

        g0[cnt] = (a * b % MOD * INV2 % MOD - 1 + MOD) % MOD;
        g1[cnt] = (a * b % MOD * ((2 * a + 1) % MOD) % MOD * INV6 % MOD - 1 + MOD) % MOD;
    }

    for (int j = 1; j <= tot; ++j) {
        ll pj = p[j];
        ll pj2 = pj * pj % MOD;

        for (int i = 1; i <= cnt && w[i] >= (ll)p[j] * p[j]; ++i) {
            int k = getid(w[i] / p[j]);

            g0[i] = (g0[i] - pj * ((g0[k] - sp0[j - 1] + MOD) % MOD) % MOD + MOD) % MOD;
            g1[i] = (g1[i] - pj2 * ((g1[k] - sp1[j - 1] + MOD) % MOD) % MOD + MOD) % MOD;
        }
    }

    ll ans = (S(n, 0) + 1) % MOD;
    cout << ans << '\n';

    return 0;
}
