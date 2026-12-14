// Hydro luogu-P12370 "Skill Upgrade" -- binary search on the marginal gain.
//
// Each skill i offers a non-increasing stream of marginal gains
//     A[i], A[i]-B[i], A[i]-2*B[i], ... , (positive terms only), then 0, 0, ...
// With M upgrades we must take a prefix of every stream.  Because every stream
// is non-increasing, the optimal set is simply the M largest marginal values of
// the union: if a later (smaller) value of a stream is taken, every earlier
// (>=) value of that stream is taken as well, so the prefix condition holds.
//
// Binary search the threshold x = the largest value such that at least M
// marginals are >= x.  Skill i contributes
//     c_i(x) = floor((A[i]-x)/B[i]) + 1   terms >= x   (when A[i] >= x)
// and their sum is the arithmetic series
//     c*A - B*c*(c-1)/2.
// All terms > x are taken; the remaining slots are filled with copies of x.
//
// Time O(N log maxA), memory O(N).  All products fit in signed 64-bit:
// c <= A/B+1 <= 1e6+1 and B*c*(c-1) <= about A^2/B <= 1e12.
#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;
const int MAXN = 100000;

static int n;
static ll m;
static ll a[MAXN], b[MAXN];

// Number of marginal gains >= x over all skills.  x >= 1.
static ll countGE(ll x) {
    ll total = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] >= x) total += (a[i] - x) / b[i] + 1;
    }
    return total;
}

// Sum of all marginal gains >= x.  x >= 1.
static ll sumGE(ll x) {
    ll total = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] < x) continue;
        ll c = (a[i] - x) / b[i] + 1;
        total += c * a[i] - b[i] * c * (c - 1) / 2;
    }
    return total;
}

int main() {
    if (scanf("%d %lld", &n, &m) != 2) return 0;
    ll maxA = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%lld %lld", &a[i], &b[i]);
        if (a[i] > maxA) maxA = a[i];
    }

    // If there are not enough positive upgrades, take every positive one and
    // spend the rest on zero-gain upgrades.
    ll posCnt = 0, posSum = 0;
    for (int i = 0; i < n; ++i) {
        ll c = (a[i] - 1) / b[i] + 1;          // ceil(a/b) positive terms
        posCnt += c;
        posSum += c * a[i] - b[i] * c * (c - 1) / 2;
    }
    if (posCnt <= m) {
        printf("%lld\n", posSum);
        return 0;
    }

    // Largest x with countGE(x) >= m.  x = 1 is feasible by posCnt > m.
    ll lo = 1, hi = maxA;
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if (countGE(mid) >= m) lo = mid;
        else hi = mid - 1;
    }
    ll x = lo;

    // Take every gain > x, then fill the remaining count with x.
    ll cntGreater = countGE(x + 1);
    ll ans = sumGE(x + 1) + (m - cntGreater) * x;
    printf("%lld\n", ans);
    return 0;
}
