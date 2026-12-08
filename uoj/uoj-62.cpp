#include <cstdio>
#include <cstdlib>
typedef long long ll;
static const ll P = 998244353LL;
static ll pw(ll b, ll e) { b %= P; if (b < 0) b += P; ll r = 1 % P; while (e > 0) { if (e & 1) r = r * b % P; b = b * b % P; e >>= 1; } return r; }
static ll inv(ll a) { return pw(a, P - 2); }
int main() {
    int n, q; ll c, d;
    if (scanf("%d %lld %lld %d", &n, &c, &d, &q) != 4) return 0;
    // 预处理 mu
    int *mu = (int*)malloc(sizeof(int) * (n + 2));
    int *pr = (int*)malloc(sizeof(int) * (n + 2));
    char *comp = (char*)calloc(n + 2, 1);
    int pc = 0;
    mu[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!comp[i]) { pr[pc++] = i; mu[i] = -1; }
        for (int j = 0; j < pc && (ll)i * pr[j] <= n; ++j) {
            int v = i * pr[j]; comp[v] = 1;
            if (i % pr[j] == 0) { mu[v] = 0; break; }
            mu[v] = -mu[i];
        }
    }
    // idp[i] = i^d, fidp[i] = inverse;  f[i] = i^(c-d)
    ll e = c - d;   // 可能为负
    ll *idp = (ll*)malloc(sizeof(ll) * (n + 2));
    ll *fidp = (ll*)malloc(sizeof(ll) * (n + 2));
    ll *f = (ll*)malloc(sizeof(ll) * (n + 2));
    for (int i = 1; i <= n; ++i) {
        idp[i] = pw(i, d);
        fidp[i] = idp[i] ? inv(idp[i]) : 0;
        if (e >= 0) f[i] = pw(i, (unsigned long long)e);
        else f[i] = inv(pw(i, (unsigned long long)(-e)));
    }
    // g = mu * f, g[i] = sum_{k|i} mu[i/k] f[k]
    ll *g = (ll*)calloc(n + 2, sizeof(ll));
    for (int k = 1; k <= n; ++k) {
        ll fk = f[k];
        for (int i = k; i <= n; i += k) {
            int m = mu[i / k];
            if (m == 1) g[i] = (g[i] + fk) % P;
            else if (m == -1) g[i] = (g[i] - fk % P + P) % P;
        }
    }
    ll *invG = (ll*)malloc(sizeof(ll) * (n + 2));
    char *gZero = (char*)calloc(n + 2, 1);
    for (int i = 1; i <= n; ++i) {
        if (g[i] % P == 0) gZero[i] = 1; else invG[i] = inv(g[i] % P);
    }
    ll *b = (ll*)malloc(sizeof(ll) * (n + 2));
    ll *z = (ll*)malloc(sizeof(ll) * (n + 2));
    ll *A = (ll*)malloc(sizeof(ll) * (n + 2));
    ll *S = (ll*)malloc(sizeof(ll) * (n + 2));
    ll *y = (ll*)malloc(sizeof(ll) * (n + 2));
    for (int qi = 0; qi < q; ++qi) {
        for (int i = 1; i <= n; ++i) scanf("%lld", &b[i]);
        // 1) z_i = b_i / i^d
        for (int i = 1; i <= n; ++i) z[i] = b[i] % P * fidp[i] % P;
        // 2) A_i = sum_{t|i} mu[i/t] z_t ;  S_i = A_i / g_i
        for (int i = 1; i <= n; ++i) A[i] = 0;
        for (int t = 1; t <= n; ++t) {
            ll zt = z[t];
            if (!zt) continue;
            for (int i = t; i <= n; i += t) {
                int m = mu[i / t];
                if (m == 1) A[i] = (A[i] + zt) % P;
                else if (m == -1) A[i] = (A[i] - zt + P) % P;
            }
        }
        int bad = 0;
        for (int i = 1; i <= n; ++i) {
            if (gZero[i]) { if (A[i] % P != 0) { bad = 1; break; } S[i] = 0; }
            else S[i] = A[i] * invG[i] % P;
        }
        if (bad) { printf("-1\n"); continue; }
        // 3) y_j = sum_{t: j|t} mu[t/j] S_t
        for (int j = 1; j <= n; ++j) y[j] = 0;
        for (int j = 1; j <= n; ++j) {
            ll acc = 0;
            for (int t = j; t <= n; t += j) {
                ll St = S[t];
                if (!St) continue;
                int m = mu[t / j];
                if (m == 1) acc += St;
                else if (m == -1) acc -= St;
            }
            y[j] = ((acc % P) + P) % P;
        }
        // 4) x_j = y_j / j^d
        for (int j = 1; j <= n; ++j) {
            ll xj = y[j] * fidp[j] % P;
            printf(j == 1 ? "%lld" : " %lld", xj);
        }
        printf("\n");
    }
    return 0;
}
