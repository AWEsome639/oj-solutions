// LOJ-2483 "CEOI2017" Building Bridges
//
// MODEL
// -----
// A feasible plan keeps a subset of pillars that contains 1 and n, removes
// every other pillar i (paying w_i) and builds one bridge between every two
// consecutive kept pillars i < j (paying (h_i - h_j)^2).  The kept pillars plus
// the bridges must connect 1 with n, so the bridge graph contains a chain
// 1 = p_1 < p_2 < ... < p_k = n; deleting any further bridge keeps 1 and n
// connected and never increases the cost (bridge costs are >= 0), hence an
// optimum is exactly such a chain and
//
//   dp[i] = min_{j<i} ( dp[j] + (h_i-h_j)^2 + sum_{k=j+1}^{i-1} w_k ),  dp[1] = 0,
//   answer = dp[n].
//
// Slopes / queries
// ----------------
// Let S[t] = w_1 + ... + w_t.  Then
//
//   dp[i] = h_i^2 + S[i-1] + min_{j<i} [ (-2 h_j) * h_i + (dp[j] - S[j] + h_j^2) ]
//
// so pillar j contributes the line y = m x + b with m = -2 h_j,
// b = dp[j] - S[j] + h_j^2, queried at x = h_i.
// h_i is arbitrary and the slopes -2 h_j are not monotone, so a monotone hull
// cannot be used: we use a Li Chao tree built on the COMPRESSED set of query
// coordinates (the distinct h values, at most n of them).  The Li Chao tree is
// exact for a discrete x-domain: it keeps, per node, the line that is best at
// the domain point in the middle of the node's range, and pushes the loser to
// the only side where it can still win (the difference of two lines is linear,
// so it changes sign at most once).
//
// COMPLEXITY
// ----------
// O(n log n) time (n insertions + n queries, each O(log n)), O(n) memory.
// Fit: (n-1) * (h max)^2 + |sum w| <= 1e5 * 1e12 + 1e11 < 1e17, and
// |m*x| = 2 * 1e6 * 1e6 = 2e12, so signed 64 bit is enough everywhere.

#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;

static const int MAXN = 100005;
static const ll INF = (ll)4e18;

int n, m;
ll h[MAXN], w[MAXN], S[MAXN], dp[MAXN];
ll xs[MAXN];                       // compressed x-domain: distinct h values

static ll lk[4 * MAXN], lb[4 * MAXN];   // line stored in each Li Chao node

static inline ll val(ll k, ll b, ll x) { return k * x + b; }

static void add(int p, int l, int r, ll k, ll b)
{
    int mid = (l + r) >> 1;
    ll xl = xs[l], xm = xs[mid];
    bool leftBetter = val(k, b, xl) < val(lk[p], lb[p], xl);
    bool midBetter  = val(k, b, xm) < val(lk[p], lb[p], xm);
    if (midBetter) { swap(lk[p], k); swap(lb[p], b); }
    if (l == r) return;
    if (leftBetter != midBetter) {
        add(p << 1, l, mid, k, b);
    } else {
        ll xr = xs[r];
        if (val(k, b, xr) < val(lk[p], lb[p], xr))
            add(p << 1 | 1, mid + 1, r, k, b);
    }
}

static ll query(int p, int l, int r, int idx)
{
    ll res = val(lk[p], lb[p], xs[idx]);
    if (l == r) return res;
    int mid = (l + r) >> 1;
    ll t = (idx <= mid) ? query(p << 1, l, mid, idx)
                        : query(p << 1 | 1, mid + 1, r, idx);
    return t < res ? t : res;
}

int main()
{
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%lld", &h[i]);
    for (int i = 1; i <= n; ++i) scanf("%lld", &w[i]);
    for (int i = 1; i <= n; ++i) S[i] = S[i - 1] + w[i];

    for (int i = 1; i <= n; ++i) xs[i - 1] = h[i];
    sort(xs, xs + n);
    m = (int)(unique(xs, xs + n) - xs);

    for (int i = 0; i < 4 * m + 4; ++i) { lk[i] = 0; lb[i] = INF; }

    dp[1] = 0;
    add(1, 0, m - 1, -2 * h[1], dp[1] - S[1] + h[1] * h[1]);
    for (int i = 2; i <= n; ++i) {
        int idx = (int)(lower_bound(xs, xs + m, h[i]) - xs);
        dp[i] = h[i] * h[i] + S[i - 1] + query(1, 0, m - 1, idx);
        if (i < n) add(1, 0, m - 1, -2 * h[i], dp[i] - S[i] + h[i] * h[i]);
    }
    printf("%lld\n", dp[n]);
    return 0;
}
