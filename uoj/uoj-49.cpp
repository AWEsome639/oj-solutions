// UOJ 49 【UR #3】铀仓库
// model: gather k boxes at integer s, one round trip per box -> cost = 2 * sum |x_j - s|
//        boxes already at s cost 0.  minCost(k) = min_s (k smallest distances at s).
// check(k): candidate windows; the optimal k-set is "all inner stacks + partial at exactly one end",
//        so scan both ends: (a) left end full / right end partial, (b) mirror.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <vector>
#include <algorithm>
#include <utility>
#include <climits>
#include <cstdint>

typedef long long ll;
typedef __int128 lll;

static const int MAXN = 500000;
static const ll MAXT = 1000000000000000000LL;

static int n;
static ll T, K;
static std::vector<ll> x, a, SA, SB;

static inline ll A(int l, int r) { return (l > r || l > n) ? 0 : (l < 1 ? SA[r] : SA[r] - SA[l - 1]); }
static inline ll B(int l, int r) { return (l > r || l > n) ? 0 : (l < 1 ? SB[r] : SB[r] - SB[l - 1]); }

// cost of the multiset { qLo at x[lo], a[j] for lo<j<hi, qHi at x[hi] } gathered at its
// weighted median (best integer s), i.e. 2 * sum |x_j - s|.  m = persistent median cursor.
static lll candCost(int lo, int hi, ll qLo, ll qHi, int &m) {
    if (lo >= hi) return 0;                     // all boxes at one coordinate
    ll rho = (K + 1) / 2;
    if (m < lo) m = lo;
    for (;;) {
        ll acc = qLo;
        if (m > lo) acc += A(lo + 1, m);
        if (m == hi) acc = qLo + A(lo + 1, hi - 1) + qHi;
        if (acc >= rho || m >= hi) break;
        m++;
    }
    ll s = x[m];
    lll cost = 0;
    {   // positions lo .. m-1
        ll w = 0, wx = 0;
        w += qLo; wx += qLo * x[lo];
        if (m - 1 >= lo + 1) { w += A(lo + 1, m - 1); wx += B(lo + 1, m - 1); }
        if (w) cost += (lll)s * w - wx;
    }
    {   // positions m+1 .. hi
        ll w = 0, wx = 0;
        w += qHi; wx += qHi * x[hi];
        if (m + 1 <= hi - 1) { w += A(m + 1, hi - 1); wx += B(m + 1, hi - 1); }
        if (w) cost += wx - (lll)s * w;
    }
    return 2 * cost;
}

static bool feasible(ll k) {
    if (k <= 0) return true;
    if (k > SA[n]) return false;
    K = k;
    // sweep A: l = leftmost taken stack, all of [l, r-1] taken, q at r.
    {
        int r = 1, m = 1;
        for (int l = 1; l <= n; l++) {
            if (r < l) r = l;
            while (r <= n && A(l, r) < k) r++;
            if (r > n) break;
            ll q = k - A(l, r - 1);
            if (candCost(l, r, a[l], q, m) <= (lll)T) return true;
        }
    }
    // sweep B: r = rightmost taken stack, q at l, all of [l+1, r] taken.
    {
        int l = 1, m = 1;
        for (int r = 1; r <= n; r++) {
            if (l > r) l = r;
            while (l < r && A(l + 1, r) >= k) l++;
            if (A(l, r) < k) continue;
            ll q = k - A(l + 1, r);
            if (candCost(l, r, q, a[r], m) <= (lll)T) return true;
        }
    }
    return false;
}

int main() {
    if (scanf("%d %lld", &n, &T) != 2) abort();
    if (n < 1 || n > MAXN) abort();
    if (T < 0 || T > MAXT) abort();
    x.assign(n + 1, 0); a.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) if (scanf("%lld", &x[i]) != 1) abort();
    for (int i = 1; i <= n; i++) if (scanf("%lld", &a[i]) != 1) abort();
    for (int i = 1; i <= n; i++) {
        if (x[i] < 1 || x[i] > 1000000000LL) abort();
        if (a[i] < 1 || a[i] > 10000LL) abort();
        if (i > 1 && x[i] <= x[i - 1]) abort();
    }
    SA.assign(n + 1, 0); SB.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) { SA[i] = SA[i-1] + a[i]; SB[i] = SB[i-1] + a[i]*x[i]; }
    ll lo = 0, hi = SA[n];
    while (lo < hi) { ll mid = lo + (hi - lo + 1) / 2; if (feasible(mid)) lo = mid; else hi = mid - 1; }
    printf("%lld\n", lo);
    return 0;
}
