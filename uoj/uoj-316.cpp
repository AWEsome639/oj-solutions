// UOJ #316 【NOI2017】泳池   standard IO (attachment has only pool*.in/ans, no grader.h)
// P(max area == K) = P(max <= K) - P(max <= K-1)
//
// P(max <= K): heights h_i = consecutive safe cells from bottom, P(h_i >= t) = q^t.
// Any h_i >= K+1 alone gives area > K, so restrict to h in {0..K}, P(h=t)=q^t(1-q).
// G[j][n] = weight of n columns, all heights >= j, max rectangle area <= K.
//   n*j > K  =>  G[j][n] = 0              (full-width rectangle of height j is too big)
//   G[j][n] = G[j+1][n]  + q^j(1-q) * sum_{w=1..n} G[j+1][w-1] * G[j][n-w]
//            (split on the leftmost column whose height is exactly j)
// G[0][N] for huge N: s_n = G[0][n] obeys s_n = sum_{w=1..K+1} a_w s_{n-w} for n >= K+1,
//   a_w = (1-q) G[1][w-1]; powered by x^N mod (x^{K+1} - sum a_w x^{K+1-w}).
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>

typedef long long ll;
static const ll MOD = 998244353LL;

static std::vector<std::vector<int> > G;

static ll pw(ll a, ll b) { ll r = 1 % MOD; a %= MOD; while (b > 0) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; } return r; }

// build G[j][n] for j = 0..K+1, n = 0..K
static void build(int K, ll qv, ll pv) {
    G.assign(K + 2, std::vector<int>(K + 2, 0));
    std::vector<ll> qp(K + 2);
    qp[0] = 1;
    for (int j = 1; j <= K + 1; ++j) qp[j] = qp[j - 1] * qv % MOD;
    G[K + 1][0] = 1;
    for (int j = K; j >= 0; --j) {
        G[j][0] = 1;
        ll coef = qp[j] * pv % MOD;              // q^j (1-q)
        int maxn = (j == 0) ? K : K / j;
        const std::vector<int> &up = G[j + 1];
        for (int n = 1; n <= maxn; ++n) {
            if (j > 0 && (ll)n * j > K) { G[j][n] = 0; continue; }
            ll s = up[n];
            const std::vector<int> &cur = G[j];
            for (int w = 1; w <= n; ++w) {
                int gu = up[w - 1];
                if (!gu) continue;
                s += (ll)((ll)gu * coef % MOD) * cur[n - w] % MOD;
            }
            G[j][n] = (int)(s % MOD);
        }
    }
}

// P(max area <= K)
static ll solve(ll N, int K, ll qv, ll pv) {
    build(K, qv, pv);
    int d = K + 1;
    if (N <= (ll)K) return G[0][(int)N];

    std::vector<ll> a(d + 1, 0);                 // a[1..d]
    for (int w = 1; w <= d; ++w) a[w] = pv * G[1][w - 1] % MOD;

    std::vector<ll> res(d, 0), base(d, 0);
    res[0] = 1;
    if (d == 1) base[0] = a[1]; else base[1] = 1;   // x mod P

    std::vector<ll> A, B, C;
    ll e = N;
    while (e > 0) {
        if (e & 1) {
            A = res; B = base;
            C.assign(2 * d - 1, 0);
            for (int i = 0; i < d; ++i) { if (!A[i]) continue; ll ai = A[i];
                for (int j = 0; j < d; ++j) { if (!B[j]) continue;
                    C[i + j] = (C[i + j] + ai * B[j]) % MOD; } }
            for (int i = 2 * d - 2; i >= d; --i) {
                ll c = C[i]; if (!c) continue; C[i] = 0;
                for (int k = 1; k <= d; ++k) C[i - k] = (C[i - k] + c * a[k]) % MOD;
            }
            C.resize(d);
            res = C;
        }
        e >>= 1;
        if (e > 0) {
            A = base; B = base;
            C.assign(2 * d - 1, 0);
            for (int i = 0; i < d; ++i) { if (!A[i]) continue; ll ai = A[i];
                for (int j = 0; j < d; ++j) { if (!B[j]) continue;
                    C[i + j] = (C[i + j] + ai * B[j]) % MOD; } }
            for (int i = 2 * d - 2; i >= d; --i) {
                ll c = C[i]; if (!c) continue; C[i] = 0;
                for (int k = 1; k <= d; ++k) C[i - k] = (C[i - k] + c * a[k]) % MOD;
            }
            C.resize(d);
            base = C;
        }
    }
    ll ans = 0;
    for (int i = 0; i < d; ++i) ans = (ans + res[i] * (ll)G[0][i]) % MOD;
    return ans;
}

int main() {
    ll N, x, y;
    int K;
    if (scanf("%lld %d %lld %lld", &N, &K, &x, &y) != 4) return 0;
    ll qv = x % MOD * pw(y % MOD, MOD - 2) % MOD;
    ll pv = (1 - qv + MOD) % MOD;
    ll hi = solve(N, K, qv, pv);
    ll lo = solve(N, K - 1, qv, pv);
    ll ans = (hi - lo + MOD) % MOD;
    printf("%lld\n", ans);
    return 0;
}
