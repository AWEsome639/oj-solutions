#include <cstdio>
typedef long long ll;
static const ll MOD = 998244353LL;
static const int MAXN = 100005;
static ll xs[MAXN], ys[MAXN], den[MAXN];
static ll pre[MAXN], suf[MAXN], bp[MAXN], inv_[MAXN];
static int cnt = 0;
static ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
static inline ll norm(ll v) { v %= MOD; if (v < 0) v += MOD; return v; }
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int q = 0; q < n; ++q) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            ll x, y;
            scanf("%lld %lld", &x, &y);
            x = norm(x); y = norm(y);
            // position
            int p = 0;
            while (p < cnt && xs[p] < x) ++p;
            ll d = 1;
            for (int i = 0; i < cnt; ++i) d = d * norm(x - xs[i]) % MOD;
            for (int i = 0; i < cnt; ++i) den[i] = den[i] * norm(xs[i] - x) % MOD;
            for (int i = cnt; i > p; --i) { xs[i] = xs[i-1]; ys[i] = ys[i-1]; den[i] = den[i-1]; }
            xs[p] = x; ys[p] = y; den[p] = d;
            ++cnt;
        } else {
            ll k;
            scanf("%lld", &k);
            k = norm(k);
            bool hit = false;
            for (int i = 0; i < cnt; ++i) if (xs[i] == k) { printf("%lld\n", ys[i]); hit = true; break; }
            if (hit) continue;
            pre[0] = 1;
            for (int i = 0; i < cnt; ++i) pre[i+1] = pre[i] * norm(k - xs[i]) % MOD;
            suf[cnt] = 1;
            for (int i = cnt - 1; i >= 0; --i) suf[i] = suf[i+1] * norm(k - xs[i]) % MOD;
            bp[0] = 1;
            for (int i = 0; i < cnt; ++i) bp[i+1] = bp[i] * den[i] % MOD;
            ll invAll = pw(bp[cnt], MOD - 2);
            for (int i = cnt - 1; i >= 0; --i) {
                inv_[i] = invAll * bp[i] % MOD;
                invAll = invAll * den[i] % MOD;
            }
            ll ans = 0;
            for (int i = 0; i < cnt; ++i) {
                ll num = pre[i] * suf[i+1] % MOD;
                ll term = ys[i] * num % MOD * inv_[i] % MOD;
                ans = (ans + term) % MOD;
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}
