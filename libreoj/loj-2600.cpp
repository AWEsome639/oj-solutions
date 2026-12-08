// ===========================================================================
// LOJ #2600  "NOIP2011" Smart Quality Inspector  (displayId 2600, API id 2600)
//
// Statement summary
//   n ores, ore i has weight w_i and value v_i.  m intervals [L_i, R_i].
//   For an integer parameter W define, for every interval,
//       cnt_i(W)  = # { j in [L_i,R_i] : w_j >= W }
//       sum_i(W)  = sum { v_j : j in [L_i,R_i], w_j >= W }
//       y_i(W)    = cnt_i(W) * sum_i(W)
//   and Y(W) = sum_i y_i(W).  Minimise |Y(W) - S| over all integer W.
//
// Derivation (the only non-trivial step)
//   (1) Monotonicity.  If W grows, the "included" set { j : w_j >= W } only
//       shrinks, so for every prefix p both pcnt[p] and psum[p] are
//       non-increasing in W.  Hence for every interval its count c >= 0 and
//       its value sum s >= 0 are both non-increasing, and so is their product
//       c * s.  Summing over intervals, Y(W) is non-increasing in W.
//   (2) The domain can be restricted to [1, maxW + 1].  All w_j >= 1, so every
//       W <= 1 gives the same value as W = 1.  W = maxW + 1 includes nothing,
//       so Y(maxW + 1) = 0 <= S (the statement guarantees S > 0).  Thus a
//       crossing point always exists.
//   (3) Let W0 be the smallest W with Y(W) <= S (binary search, Y monotone).
//       For W < W0 : Y(W) > S, |Y - S| = Y(W) - S, decreasing in W,
//                    so the best of those is W0 - 1.
//       For W >= W0: Y(W) <= S, |Y - S| = S - Y(W), increasing in W,
//                    so the best of those is W0.
//       Therefore answer = min( S - Y(W0), Y(W0-1) - S ) when W0 > 1.
//       (No ternary search needed; the function is monotone but the absolute
//       value is unimodal exactly at this crossing.)
//
// Complexity
//   One evaluation of Y uses prefix sums: O(n + m).
//   Binary search does O(log2(maxW + 2)) <= 21 evaluations.
//   Total O((n + m) log maxW) time, O(n + m) memory.
//
// Overflow (deliberately no silent clamping)
//   sum_i(W) <= n * max v = 2e5 * 1e6 = 2e11
//   cnt_i(W) <= n = 2e5
//   one y_i   <= 2e5 * 2e11 = 4e16
//   Y         <= m * 4e16 = 8e21, which exceeds 2^63-1 (~9.22e18).
//   So Y is accumulated in __int128.  The final answer itself is at most S
//   (W = maxW + 1 gives |0 - S| = S), and S <= 1e12, so the cast to
//   long long at the end is exact.  Nothing is clamped anywhere.
//
// Subtask coverage (from the statement)
//   10%  n,m <= 10           | same algorithm
//   30%  n,m <= 500          |
//   50%  n,m <= 5,000        | same algorithm
//   70%  n,m <= 10,000       |
//   100% n,m <= 200,000      | O((n+m) log maxW) fits 1 s / 128 MiB
// ===========================================================================
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

static int n, m;
static ll S;
static vector<int> w, v;      // 1-indexed ore data
static vector<int> L, R;      // 0-indexed intervals, read as 1-indexed
static vector<int> pcnt;      // pcnt[p] = # included ores in [1..p]
static vector<ll> psum;       // psum[p] = sum of values of included ores in [1..p]
static int maxW;

// Evaluate Y(W) exactly.  O(n + m).
static __int128 calc(int W) {
    pcnt[0] = 0;
    psum[0] = 0;
    for (int i = 1; i <= n; ++i) {
        if (w[i] >= W) {
            pcnt[i] = pcnt[i - 1] + 1;
            psum[i] = psum[i - 1] + (ll)v[i];
        } else {
            pcnt[i] = pcnt[i - 1];
            psum[i] = psum[i - 1];
        }
    }
    __int128 tot = 0;
    for (int i = 0; i < m; ++i) {
        ll c = (ll)pcnt[R[i]] - (ll)pcnt[L[i] - 1];
        ll s = psum[R[i]] - psum[L[i] - 1];
        tot += (__int128)c * (__int128)s;
    }
    return tot;
}

int main() {
    if (scanf("%d %d %lld", &n, &m, &S) != 3) return 0;

    w.assign(n + 1, 0);
    v.assign(n + 1, 0);
    L.assign(m, 0);
    R.assign(m, 0);
    pcnt.assign(n + 1, 0);
    psum.assign(n + 1, 0);

    maxW = 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%d %d", &w[i], &v[i]);
        if (w[i] > maxW) maxW = w[i];
    }
    for (int i = 0; i < m; ++i) scanf("%d %d", &L[i], &R[i]);

    // Smallest W in [1, maxW + 1] with Y(W) <= S.
    // Invariant: Y(hi) <= S (since Y(maxW+1) = 0 <= S).
    int lo = 1, hi = maxW + 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (calc(mid) <= (__int128)S) hi = mid;
        else lo = mid + 1;
    }
    int W0 = lo;

    __int128 ans = (__int128)S - calc(W0);   // Y(W0) <= S, so this is >= 0
    if (W0 > 1) {
        // By minimality of W0: Y(W0-1) > S, so this difference is > 0.
        __int128 cand = calc(W0 - 1) - (__int128)S;
        if (cand < ans) ans = cand;
    }

    printf("%lld\n", (ll)ans);
    return 0;
}
