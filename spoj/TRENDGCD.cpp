#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 1000000007;
static const int MAXV = 1000000;
static int mu[MAXV + 1];
static char sf[MAXV + 1];
static int pr[80000];
static int h[MAXV + 1];
static int pre[MAXV + 1];
int main() {
    // linear sieve for mu
    int npr = 0;
    mu[1] = 1; sf[1] = 1;
    static int mind[MAXV + 1];
    for (int i = 2; i <= MAXV; i++) {
        if (!mind[i]) { mind[i] = i; pr[npr++] = i; mu[i] = -1; }
        for (int j = 0; j < npr; j++) {
            long long v = (long long)pr[j] * i;
            if (v > MAXV) break;
            mind[(int)v] = pr[j];
            if (i % pr[j] == 0) { mu[(int)v] = 0; break; }
            mu[(int)v] = -mu[i];
        }
    }
    // squarefree flags
    for (int i = 1; i <= MAXV; i++) sf[i] = 1;
    for (int p = 2; (long long)p * p <= MAXV; p++) {
        if (mind[p] != p) continue;
        int sq = p * p;
        for (int m = sq; m <= MAXV; m += sq) sf[m] = 0;
    }
    // h = f * mu, where f(d) = d if d squarefree (f(1)=1), else 0
    for (int d = 1; d <= MAXV; d++) {
        if (!sf[d]) continue;
        int fd = d;
        for (int m = d, k = 1; m <= MAXV; m += d, k++) {
            int u = mu[k];
            if (u == 1) h[m] += fd;
            else if (u == -1) h[m] -= fd;
        }
    }
    // weight m^2 * h(m), prefix sums
    pre[0] = 0;
    for (int m = 1; m <= MAXV; m++) {
        ll v = (ll)m * m % MOD;
        int hm = h[m] % MOD; if (hm < 0) hm += MOD;
        v = v * hm % MOD;
        int s = pre[m - 1] + (int)v;
        if (s >= MOD) s -= MOD;
        pre[m] = s;
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int A, B;
        scanf("%d %d", &A, &B);
        int lim = min(A, B);
        ll ans = 0;
        int l = 1;
        while (l <= lim) {
            int qa = A / l, qb = B / l;
            int r1 = A / qa, r2 = B / qb;
            int r = min(min(r1, r2), lim);
            // S1(qa)*S1(qb)
            ll s1 = (ll)qa * (qa + 1) / 2 % MOD;
            ll s2 = (ll)qb * (qb + 1) / 2 % MOD;
            int seg = pre[r] - pre[l - 1];
            if (seg < 0) seg += MOD;
            ans += (ll)seg * s1 % MOD * s2 % MOD;
            ans %= MOD;
            l = r + 1;
        }
        printf("%lld\n", ans % MOD);
    }
    return 0;
}
