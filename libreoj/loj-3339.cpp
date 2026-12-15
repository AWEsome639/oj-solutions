#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXS = 255;
static const int MAXB = 30;
static const ll NEG = -(1LL << 60);
static ll pw[MAXB][MAXS][MAXS];
static ll tmp[MAXS][MAXS];
static ll A[MAXS][MAXS];
int S;

void mul(const ll (*a)[MAXS], const ll (*b)[MAXS], ll (*c)[MAXS]) {
    for (int i = 0; i < S; ++i) {
        ll *ci = c[i];
        for (int j = 0; j < S; ++j) ci[j] = NEG;
        const ll *ai = a[i];
        for (int k = 0; k < S; ++k) {
            ll av = ai[k];
            if (av == NEG) continue;
            const ll *bk = b[k];
            for (int j = 0; j < S; ++j) {
                ll bv = bk[j];
                if (bv == NEG) continue;
                ll cand = av + bv;
                if (cand > ci[j]) ci[j] = cand;
            }
        }
    }
}

static ll dp[MAXS], ndp[MAXS];
void vmul(const ll *v, const ll (*m)[MAXS]) {
    for (int j = 0; j < S; ++j) ndp[j] = NEG;
    for (int i = 0; i < S; ++i) {
        ll vi = v[i];
        if (vi == NEG) continue;
        const ll *row = m[i];
        for (int j = 0; j < S; ++j) {
            ll mv = row[j];
            if (mv == NEG) continue;
            ll cand = vi + mv;
            if (cand > ndp[j]) ndp[j] = cand;
        }
    }
    for (int j = 0; j < S; ++j) dp[j] = ndp[j];
}

int main() {
    /* This problem requires file IO (delicacy.in / delicacy.out).  If the
       input file does not exist locally, fall back to standard IO. */
    FILE *fin = fopen("delicacy.in", "r");
    if (fin) {
        fclose(fin);
        freopen("delicacy.in", "r", stdin);
        freopen("delicacy.out", "w", stdout);
    }
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    ll T;
    if (!(cin >> n >> m >> T >> k)) return 0;
    vector<ll> c(n + 1);
    for (int i = 1; i <= n; ++i) cin >> c[i];
    S = 5 * n;
    for (int i = 0; i < S; ++i)
        for (int j = 0; j < S; ++j) A[i][j] = NEG;
    auto stand = [&](int u) { return u - 1; };
    auto trans = [&](int v, int r) { return n + 4 * (v - 1) + (r - 1); };
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w == 1) {
            int a = stand(u), b = stand(v);
            if (c[v] > A[a][b]) A[a][b] = c[v];
        } else {
            int a = stand(u), b = trans(v, w - 1);
            if (0 > A[a][b]) A[a][b] = 0;
        }
    }
    for (int v = 1; v <= n; ++v) {
        for (int r = 2; r <= 4; ++r)
            A[trans(v, r)][trans(v, r - 1)] = 0;
        A[trans(v, 1)][stand(v)] = c[v];
    }
    for (int i = 0; i < S; ++i)
        for (int j = 0; j < S; ++j) pw[0][i][j] = A[i][j];
    for (int b = 1; b < MAXB; ++b) {
        mul((const ll (*)[MAXS])pw[b - 1], (const ll (*)[MAXS])pw[b - 1], tmp);
        for (int i = 0; i < S; ++i)
            for (int j = 0; j < S; ++j) pw[b][i][j] = tmp[i][j];
    }
    vector<tuple<ll,int,ll> > fest(k);
    for (int i = 0; i < k; ++i) {
        ll t, y; int x;
        cin >> t >> x >> y;
        fest[i] = make_tuple(t, x, y);
    }
    sort(fest.begin(), fest.end());
    for (int i = 0; i < S; ++i) dp[i] = NEG;
    dp[stand(1)] = c[1];
    ll cur = 0;
    for (int fi = 0; fi < k; ++fi) {
        ll t = get<0>(fest[fi]); int x = get<1>(fest[fi]); ll y = get<2>(fest[fi]);
        ll d = t - cur;
        for (int b = 0; b < MAXB; ++b)
            if ((d >> b) & 1) vmul(dp, (const ll (*)[MAXS])pw[b]);
        if (dp[stand(x)] != NEG) dp[stand(x)] += y;
        cur = t;
    }
    ll d = T - cur;
    for (int b = 0; b < MAXB; ++b)
        if ((d >> b) & 1) vmul(dp, (const ll (*)[MAXS])pw[b]);
    if (dp[stand(1)] == NEG) cout << -1 << '\n';
    else cout << dp[stand(1)] << '\n';
    return 0;
}
