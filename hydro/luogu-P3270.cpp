#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007LL;

ll modpow(ll base, ll exp) {
    base %= MOD;
    if (base < 0) base += MOD;
    ll res = 1;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int main() {
    int N, M, K;
    if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;

    vector<ll> U(M), R(M);
    for (int i = 0; i < M; ++i) scanf("%lld", &U[i]);
    for (int i = 0; i < M; ++i) scanf("%lld", &R[i]);

    int MX = N + 2;
    vector<ll> fact(MX + 1), invfact(MX + 1);
    fact[0] = 1;
    for (int i = 1; i <= MX; ++i) fact[i] = fact[i - 1] * (ll)i % MOD;
    invfact[MX] = modpow(fact[MX], MOD - 2);
    for (int i = MX; i >= 1; --i) invfact[i - 1] = invfact[i] * (ll)i % MOD;

    auto comb = [&](int n, int k) -> ll {
        if (k < 0 || k > n || n < 0) return 0;
        return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
    };

    // Lagrange interpolation through points (0, y[0]), ..., (n, y[n])
    auto interpolate = [&](const vector<ll>& y, int n, ll t) -> ll {
        t %= MOD;
        if (t <= (ll)n) return y[(int)t];
        vector<ll> pre(n + 2), suf(n + 2);
        pre[0] = 1;
        for (int i = 0; i <= n; ++i) {
            ll v = ((t - i) % MOD + MOD) % MOD;
            pre[i + 1] = pre[i] * v % MOD;
        }
        suf[n + 1] = 1;
        for (int i = n; i >= 0; --i) {
            ll v = ((t - i) % MOD + MOD) % MOD;
            suf[i] = suf[i + 1] * v % MOD;
        }
        ll res = 0;
        for (int j = 0; j <= n; ++j) {
            ll term = y[j] * pre[j] % MOD * suf[j + 1] % MOD;
            term = term * invfact[j] % MOD * invfact[n - j] % MOD;
            if ((n - j) & 1) term = (MOD - term) % MOD;
            res += term;
            if (res >= MOD) res -= MOD;
        }
        return res;
    };

    // f[i][j] = ways for the first i courses with exactly j students
    // (among the other N-1) scoring not above B on every one of them
    vector<vector<ll>> f(M + 1, vector<ll>(N + 1, 0));
    f[0][N - 1] = 1;

    for (int i = 0; i < M; ++i) {
        int r = (int)R[i];
        int a = N - r;   // exponent of x
        int b = r - 1;   // exponent of (U - x)

        // S(U) = sum_{x=1}^{U} x^a * (U-x)^b is a polynomial of degree N
        vector<ll> pa(N + 1), pb(N + 1);
        for (int x = 0; x <= N; ++x) pa[x] = modpow(x, a);
        for (int d = 0; d <= N; ++d) pb[d] = modpow(d, b);

        vector<ll> y(N + 1, 0);
        for (int u = 0; u <= N; ++u) {
            ll s = 0;
            for (int x = 1; x <= u; ++x) {
                s += pa[x] * pb[u - x] % MOD;
                if (s >= MOD) s -= MOD;
            }
            y[u] = s;
        }
        ll S = interpolate(y, N, U[i]);

        for (int j = 0; j < N; ++j) {
            ll sum = 0;
            for (int k = j; k < N; ++k) {
                if (f[i][k] == 0) continue;
                int t2 = r - 1 - (k - j);
                if (t2 < 0 || t2 > N - 1 - k) continue;
                ll term = f[i][k] * comb(k, j) % MOD * comb(N - 1 - k, t2) % MOD;
                sum += term;
                if (sum >= MOD) sum -= MOD;
            }
            f[i + 1][j] = sum * S % MOD;
        }
    }

    printf("%lld\n", f[M][K]);
    return 0;
}
