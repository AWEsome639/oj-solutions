#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
int A,B,C,X0; ll L1,R1,L2,R2;
static int V;
static int seq[1000006]; static int firstPos[1000006];
static int cyc[1000006], occ[1000006];
static int mu, lam;
static ll cnt1[1000006], cnt2[1000006], P1[1000006], P2[1000006];
static inline int nxtVal(int x) { return (int)(((ll)A*x + B) % C) + 1; }
static void buildCounts(ll L, ll R, ll *cnt) {
    for (int i = 1; i <= V; i++) cnt[i] = 0;
    if (L > R) return;
    ll plo = max(L, 0LL), phi = min(R, (ll)mu - 1);
    for (ll i = plo; i <= phi; i++) { int v = seq[i]; if (v <= V) { cnt[v]++; if (cnt[v] >= MOD) cnt[v] -= MOD; } }
    ll a = max(L, (ll)mu), b = R;
    if (a <= b) {
        ll total = b - a + 1;
        ll q = total / lam, r = total % lam;
        ll qm = q % MOD;
        for (int t = 0; t < lam; t++) { int v = cyc[t]; cnt[v] = (cnt[v] + qm * occ[v]) % MOD; }
        int sp = (int)((a - mu) % lam);
        for (ll t = 0; t < r; t++) {
            int v = cyc[(sp + t) % lam];
            cnt[v]++; if (cnt[v] >= MOD) cnt[v] -= MOD;
        }
    }
}
static inline __int128 gval(ll r, ll y, ll t) {
    return (__int128)r*r + (__int128)r*y*t - (__int128)y*y*t;
}
int main() {
    scanf("%d %d %d %d %lld %lld %lld %lld", &A, &B, &C, &X0, &L1, &R1, &L2, &R2);
    V = max(C, X0);
    // build sequence and find cycle
    memset(firstPos, -1, sizeof(int) * (V + 1));
    int cur = X0, n = 0;
    while (true) {
        if (cur <= V && firstPos[cur] != -1) { mu = firstPos[cur]; lam = n - mu; break; }
        if (cur <= V) firstPos[cur] = n;
        seq[n++] = cur;
        cur = nxtVal(cur);
    }
    for (int t = 0; t < lam; t++) { cyc[t] = seq[mu + t]; occ[cyc[t]]++; }
    buildCounts(L1, R1, cnt1);
    buildCounts(L2, R2, cnt2);
    P1[0] = P2[0] = 0;
    for (int i = 1; i <= V; i++) { P1[i] = (P1[i-1] + cnt1[i]) % MOD; P2[i] = (P2[i-1] + cnt2[i]) % MOD; }
    ll ans = 0;
    for (int x = 1; x <= V; x++) if (cnt1[x] && cnt2[x]) ans = (ans + 2 % MOD * cnt1[x] % MOD * cnt2[x]) % MOD;
    auto blocksum = [&](int y, int q, int xlo, int xhi, ll *P) -> ll {
        // sum over x in [xlo,xhi] of cnt[x] * f(x,y)
        if (xlo > xhi) return 0;
        ll rhi = (ll)xhi - (ll)q*y;
        ll lo = xlo, hi = xhi;
        if (q == 1) {
            ll s = (P[hi] - P[lo-1] + MOD) % MOD;
            return s * 3 % MOD;
        }
        ll t = q - 1;
        long double s2 = sqrtl((long double)t * (long double)(t + 4));
        long double root = (long double)y * (s2 - (long double)t) / 2.0L;
        ll c = (ll)floorl(root);
        if (c < 0) c = 0;
        if (c > y - 1) c = y - 1;
        while (c >= 1 && gval(c, y, t) > 0) c--;
        while (c + 1 <= y - 1 && gval(c + 1, y, t) <= 0) c++;
        if (c >= rhi) {
            ll s = (P[hi] - P[lo-1] + MOD) % MOD;
            return s * ((q + 1) % MOD) % MOD;
        } else if (c < 0) {
            ll s = (P[hi] - P[lo-1] + MOD) % MOD;
            return s * ((q + 2) % MOD) % MOD;
        } else {
            ll xsplit = (ll)q*y + c;
            ll s1 = (P[xsplit] - P[lo-1] + MOD) % MOD;
            ll s2v = (P[hi] - P[xsplit] + MOD) % MOD;
            return (s1 * ((q + 1) % MOD) + s2v * ((q + 2) % MOD)) % MOD;
        }
    };
    for (int y = 1; y <= V; y++) {
        if (!cnt1[y] && !cnt2[y]) continue;
        for (int q = 1; (ll)q * y <= V; q++) {
            int xlo, xhi;
            if (q == 1) xlo = y + 1; else xlo = q * y;
            xhi = (int)min((ll)V, (ll)(q+1)*y - 1);
            if (xlo > xhi) continue;
            ll s1 = blocksum(y, q, xlo, xhi, P1);
            ll s2v = blocksum(y, q, xlo, xhi, P2);
            ll add = (s1 * cnt2[y]) % MOD;
            add = (add + s2v * cnt1[y]) % MOD;
            ans += add; ans %= MOD;
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
