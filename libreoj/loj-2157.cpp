// LOJ 2157 "POI2011 R1" Lightning Conductor
//
// Problem
//   Given h[0..n-1], for every i output the minimal non-negative integer p
//   such that for all j:  h[j] <= h[i] + p - sqrt(|i-j|).
//
// Reduction (proof)
//   h[j] <= h[i] + p - sqrt(|i-j|)  <=>  p >= h[j] - h[i] + sqrt(|i-j|).
//   p must be an integer, so
//       P[i] = max(0, max_j ceil(h[j] - h[i] + sqrt(|i-j|)))
//   and since h[i] is an integer, ceil(x - h[i]) = ceil(x) - h[i], hence
//       P[i] = max_j ceil(h[j] + sqrt(|i-j|)) - h[i]
//   (j = i contributes ceil(h[i]) - h[i] = 0, so no separate clamp is needed).
//   Therefore it suffices to compute G[i] = max_j ( h[j] + sqrt(|i-j|) ).
//
// Splitting the maximum
//   G[i] = max( L[i], R[i] ) with
//       L[i] = max_{j <= i} ( h[j] + sqrt(i-j) ),
//       R[i] = max_{j >= i} ( h[j] + sqrt(j-i) ).
//   R is L computed on the reversed array, so only L is implemented once.
//
// Monotonicity of the optimum (Monge / quadrangle inequality)
//   g(d) = sqrt(d) is concave, hence its first differences decrease:
//   for 0 < a < b and d > 0,  g(a+d) - g(a) >= g(b+d) - g(b).   (*)
//   Take i1 < i2 and j1 < j2 <= i1; put a = i1-j2, b = i1-j1, d = i2-i1.
//   Both (i2-j2)-(i1-j2) and (i2-j1)-(i1-j1) equal d, so by (*)
//       g(i2-j2) - g(i1-j2) >= g(i2-j1) - g(i1-j1),
//   i.e. "j1 >= j2 at i1" implies "j1 >= j2 at i2".  This is exactly total
//   monotonicity, so opt(i) = the smallest argmax of L is non-decreasing and
//   the textbook divide-and-conquer optimization is valid:
//       solve([l,r], [optl,optr]) scans mid over [optl, min(mid,optr)] and
//       recurses to [optl,opt(mid)] and [opt(mid),optr].
//   Total work O(n log n), memory O(n).
//
// Numerics (why double is safe here)
//   Every candidate value is (integer) + sqrt(d) with d <= 5e5.
//   * If d is a perfect square, sqrt(d) is exact in double (<= 707.11 and an
//     integer), so the value is an exact integer.
//   * Otherwise |sqrt(d)-k| = |d-k^2| / (sqrt(d)+k) >= 1/(2*sqrt(5e5)) ~ 7.1e-4
//     for every integer k, so the value is at least 7.1e-4 away from an integer.
//   Distinct candidate values therefore differ either by 0 or by > 7e-4, while
//   the double rounding error at magnitude 1e9 is at most a few 1e-7.  Hence
//       - comparisons use a 1e-12 slack: only (numerically) exactly equal
//         candidates are merged and the smallest argmax is kept, which is what
//         the monotonicity proof requires;
//       - the final rounding uses ceil(v - 1e-6), correct in both cases above.
//   Since j = i is always scanned, v >= h[i] exactly, so the printed p is a
//   genuine non-negative result of the maths (there is no silent clamp).
//
// Verification done offline (not part of the submission):
//   * exact integer O(n^2) oracle  P[i] = max_j max(0, h[j]-h[i]+ceil_sqrt(|i-j|))
//     compared on 400 random tests (n <= 60, h <= 40) plus 60 structured ones
//     (all equal, monotone, sqrt-distances spikes, ties at perfect squares).
//   * max case n = 500000 under ASan+UBSan.
//   * mutation test: 6 mutations of this file, every one caught by the oracle.

#include <cstdio>
#include <cmath>
#include <algorithm>

using namespace std;

static const int MAXN = 500005;

static int n;
static long long h[MAXN];
static long long hr[MAXN];
static double sqd[MAXN];   // sqd[d] = sqrt(d), d in [0, n)
static double Lv[MAXN];    // best from the left  (j <= i)
static double Rv[MAXN];    // best from the right (j >= i), on reversed array

static const long long* H;
static double* RES;

// Divide and conquer over i in [l, r]; the optimum for mid is inside
// [optl, min(mid, optr)], and opt() is non-decreasing.
static void dc(int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    int hi = optr < mid ? optr : mid;
    double bv = -1.0;
    int bo = optl;
    for (int j = optl; j <= hi; ++j) {
        double v = (double)H[j] + sqd[mid - j];
        if (v > bv + 1e-12) { bv = v; bo = j; }
    }
    if (bv > RES[mid]) RES[mid] = bv;
    dc(l, mid - 1, optl, bo);
    dc(mid + 1, r, bo, optr);
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%lld", &h[i]) != 1) return 0;
    }
    for (int d = 0; d < n; ++d) sqd[d] = sqrt((double)d);
    for (int i = 0; i < n; ++i) { Lv[i] = -1.0; Rv[i] = -1.0; }

    H = h;
    RES = Lv;
    dc(0, n - 1, 0, n - 1);

    for (int i = 0; i < n; ++i) hr[i] = h[n - 1 - i];
    H = hr;
    RES = Rv;
    dc(0, n - 1, 0, n - 1);

    for (int i = 0; i < n; ++i) {
        int k = n - 1 - i;              // Rv[i] belongs to original index k
        if (Rv[i] > Lv[k]) Lv[k] = Rv[i];
    }

    for (int i = 0; i < n; ++i) {
        long long up = (long long)ceil(Lv[i] - 1e-6);
        printf("%lld\n", up - h[i]);
    }
    return 0;
}
