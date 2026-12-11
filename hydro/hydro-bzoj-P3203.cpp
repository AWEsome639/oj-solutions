// BZOJ P3203 [Sdoi2013] protect the problem setter
//
// Model:
//   Day i has i zombies. The k-th zombie counted from the front stands at
//   x_i + (k-1)*d and carries health a_{i-k+1}; it walks at 1 m/s toward the
//   house. The plant kills zombies strictly in front-to-back order, so by the
//   time the k-th zombie arrives (after x_i + (k-1)*d seconds) all first k
//   zombies must already be dead. The damage dealt in that time is
//   y_i * (x_i + (k-1)*d), hence
//       y_i >= (a_i + a_{i-1} + ... + a_{i-k+1}) / (x_i + (k-1)*d).
//   With prefix sums S[m] = a_1 + ... + a_m, setting m = i-k gives
//       y_i = max_{0 <= m <= i-1} (S[i] - S[m]) / (x_i + (i-1-m)*d).
//
// Geometry:
//   Put P_m = (m*d, S[m]) and Q_i = (x_i + (i-1)*d, S[i]). Since x_i >= 1,
//   Q_i lies strictly to the right of every P_m, and
//       y_i = slope(Q_i, P_m) maximized over m.
//   A point strictly above the lower hull can never give the maximum slope
//   seen from a point on the right (the segment to it can be lifted until it
//   touches the hull), so only the lower hull of P_0..P_{i-1} matters.
//
// Query:
//   The lower hull is convex (edge slopes strictly increase), and for a query
//   point with X > all hull x-coordinates the function f(x) = (Y-y(x))/(X-x)
//   is unimodal with a single maximum. Proof sketch: on a convex chain
//   g(x) = y(x) + y'(x)*(X-x) is non-decreasing (constant inside an edge, it
//   jumps up at every vertex because the slope increases), so
//   f'(x) = (Y - g(x)) / (X-x)^2 changes sign from + to - exactly once.
//   Therefore a binary search comparing neighbouring hull vertices finds the
//   maximizer in O(log n) with exact integer cross-multiplication.
//
// All hull tests and query comparisons are exact in __int128; only the final
// value is divided in long double. Integer and fractional parts of the answer
// are accumulated separately so that rounding to the nearest integer never
// suffers from cancellation.
//
// Complexity: O(n log n) time, O(n) memory.

#include <cstdio>
#include <algorithm>

typedef long long ll;
typedef __int128 i128;

static const int MAXN = 100005;

static int n;
static ll d;
static ll hx[MAXN], hy[MAXN]; // lower hull vertices: x = m*d, y = S[m]

// Twice the signed area of triangle (A,B,C); positive = counter-clockwise.
static inline i128 cross3(ll ax, ll ay, ll bx, ll by, ll cx, ll cy) {
    return (i128)(bx - ax) * (cy - ay) - (i128)(by - ay) * (cx - ax);
}

int main() {
    if (scanf("%d %lld", &n, &d) != 2) return 0;

    ll pref = 0;          // S[i]
    ll ip = 0;            // exact integer part of the answer
    long double frac = 0; // fractional part accumulator
    int hn = 0;           // number of hull vertices

    for (int i = 1; i <= n; ++i) {
        ll a, x;
        if (scanf("%lld %lld", &a, &x) != 2) break;
        pref += a; // S[i]

        // Insert P_{i-1} = ((i-1)*d, S[i-1]).
        ll nx = (ll)(i - 1) * d;
        ll ny = pref - a;
        while (hn >= 2 && cross3(hx[hn - 2], hy[hn - 2], hx[hn - 1], hy[hn - 1], nx, ny) <= 0) --hn;
        hx[hn] = nx;
        hy[hn] = ny;
        ++hn;

        // Query Q_i = (x + (i-1)*d, S[i]); maximize the slope to the hull.
        ll qx = x + (ll)(i - 1) * d;
        ll qy = pref;
        int lo = 0, hi = hn - 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            ll num1 = qy - hy[mid], den1 = qx - hx[mid];
            ll num2 = qy - hy[mid + 1], den2 = qx - hx[mid + 1];
            if ((i128)num1 * den2 <= (i128)num2 * den1)
                lo = mid + 1; // still rising
            else
                hi = mid; // falling
        }
        ll num = qy - hy[lo];
        ll den = qx - hx[lo]; // >= 1
#ifdef DEBUG_PICK
        fprintf(stderr, "%lld\n", hx[lo] / d);
#endif
        ip += num / den;
        frac += (long double)(num % den) / (long double)den;
    }

#ifdef DEBUG_SUM
    fprintf(stderr, "%.18Lf\n", (long double)ip + frac);
#endif
    ll carry = (ll)frac;
    frac -= carry;
    ip += carry;
    if (frac >= 0.5L) ++ip;
    printf("%lld\n", ip);
    return 0;
}
