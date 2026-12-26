#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 1000000007;
static const int MAXN = 50000000;
static const int MAXP = 6002270;
static bool vis[MAXN + 1];
static int F[MAXN + 1];
static int prime[MAXP];
static int p6[MAXP];
static int cnt_prime = 0;

static inline int pow6mod(int p) {
    ll x = p % MOD;
    ll x2 = x * x % MOD;
    return (int)(x2 * x2 % MOD * x2 % MOD);
}

static void initAll() {
    F[1] = 1;
    for (int i = 2; i <= MAXN; i++) {
        if (!vis[i]) {
            prime[++cnt_prime] = i;
            int pp = pow6mod(i);
            p6[cnt_prime] = pp;
            int v = pp - 1;
            if (v < 0) v += MOD;
            F[i] = v;
        }
        int fi = F[i];
        for (int j = 1; j <= cnt_prime; j++) {
            int p = prime[j];
            ll vv = 1LL * i * p;
            if (vv > MAXN) break;
            int v = (int)vv;
            vis[v] = true;
            ll nv = 1LL * fi * p6[j] % MOD;
            if (i % p == 0) {
                F[v] = (int)nv;
                break;
            } else {
                nv -= fi;
                if (nv < 0) nv += MOD;
                F[v] = (int)nv;
            }
        }
    }
    for (int i = 2; i <= MAXN; i++) {
        int s = F[i] + F[i - 1];
        if (s >= MOD) s -= MOD;
        F[i] = s;
    }
}

int main() {
    initAll();
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    char buf[32];
    while (T--) {
        int d, r, e, a, m;
        scanf("%d %d %d %d %d", &d, &r, &e, &a, &m);
        int lim = min(min(d, r), min(e, min(a, m)));
        ll ans = 0;
        for (int l = 1, rr; l <= lim; l = rr + 1) {
            rr = min(min(d / (d / l), r / (r / l)), min(e / (e / l), min(a / (a / l), m / (m / l))));
            if (rr > lim) rr = lim;
            ll coef = F[rr] - F[l - 1];
            if (coef < 0) coef += MOD;
            ll prod = d / l;
            prod = prod * (r / l) % MOD;
            prod = prod * (e / l) % MOD;
            prod = prod * (a / l) % MOD;
            prod = prod * (m / l) % MOD;
            ans = (ans + coef * prod) % MOD;
        }
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
