#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;

static ll pw(ll b, ll e) { b %= MOD; if (b < 0) b += MOD; ll r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    vector<ll> u(m), r(m);
    for (int i = 0; i < m; i++) scanf("%lld", &u[i]);
    for (int i = 0; i < m; i++) scanf("%lld", &r[i]);
    int N = n;
    // binomials
    vector<vector<ll>> C(N + 1, vector<ll>(N + 1, 0));
    for (int i = 0; i <= N; i++) { C[i][0] = 1; for (int j = 1; j <= i; j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD; }
    // factorial inverses for interpolation
    vector<ll> fact(N + 2), invfact(N + 2);
    fact[0] = 1;
    for (int i = 1; i <= N + 1; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[N + 1] = pw(fact[N + 1], MOD - 2);
    for (int i = N + 1; i > 0; i--) invfact[i - 1] = invfact[i] * i % MOD;
    // W_i = sum_{b=1}^{u} (u-b)^(r-1) * b^(n-r)
    vector<ll> W(m, 0);
    int deg = n; // polynomial degree bound
    for (int c = 0; c < m; c++) {
        ll a1 = r[c] - 1, a2 = (ll)n - r[c];
        // y[v] for v = 0..deg
        vector<ll> y(deg + 1, 0);
        for (int v = 0; v <= deg; v++) {
            ll s = 0;
            for (int b = 1; b <= v; b++) {
                ll t1 = pw(v - b, a1), t2 = pw(b, a2);
                s = (s + t1 * t2) % MOD;
            }
            y[v] = s;
        }
        if (u[c] <= deg) { W[c] = y[u[c]]; continue; }
        // Lagrange interpolation on points 0..deg
        vector<ll> pre(deg + 2, 1), suf(deg + 2, 1);
        for (int i = 0; i <= deg; i++) pre[i + 1] = pre[i] * ((u[c] - i) % MOD + MOD) % MOD;
        for (int i = deg; i >= 0; i--) suf[i] = suf[i + 1] * ((u[c] - i) % MOD + MOD) % MOD;
        ll res = 0;
        for (int i = 0; i <= deg; i++) {
            ll num = pre[i] * suf[i + 1] % MOD;      // prod_{j!=i}(u-j)
            ll den = invfact[i] * invfact[deg - i] % MOD;
            if ((deg - i) & 1) den = (MOD - den) % MOD;
            res = (res + y[i] * num % MOD * den) % MOD;
        }
        W[c] = res;
    }
    ll ans = 0;
    int rem = n - 1 - k; // max j
    for (int j = 0; j <= rem; j++) {
        int s = k + j;
        ll term = 1;
        for (int c = 0; c < m && term; c++) {
            if (n - 1 - s < r[c] - 1) { term = 0; break; }
            term = term * C[n - 1 - s][r[c] - 1] % MOD * W[c] % MOD;
        }
        if (!term) continue;
        ll coef = C[n - 1 - k][j];
        if (j & 1) ans = (ans - coef * term) % MOD; else ans = (ans + coef * term) % MOD;
    }
    ans = ans % MOD; if (ans < 0) ans += MOD;
    ans = ans * C[n - 1][k] % MOD;
    printf("%lld\n", ans);
    return 0;
}
