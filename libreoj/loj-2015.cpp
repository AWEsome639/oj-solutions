// LOJ 2015 SCOI2016 Youkai
//
// Model. Let r = b/a > 0 for the environment (a,b). Monster i can trade all
// its defence for attack or all its attack for defence, hence
//   max_atk = atk_i + r*dnf_i,   max_dnf = dnf_i + atk_i/r,
//   strength_i(r) = atk_i*r + dnf_i/r + atk_i + dnf_i.
// The answer is min_{r>0} max_i strength_i(r).
//
// Envelope. strength_i(r) = a_i*(r+1) + d_i*(1+1/r) with a_i=atk_i, d_i=dnf_i.
// The coefficient direction is proportional to (r,1), so the active monster for
// a given r is a vertex of the upper-right convex hull of the points (a_i,d_i),
// ordered by a increasing and d decreasing. As r grows the active vertex moves
// along the hull. Between two adjacent hull vertices i,i+1 the switch happens at
//   (a_i-a_{i+1})*r + (d_i-d_{i+1}) = 0  =>  r = (d_i-d_{i+1})/(a_{i+1}-a_i)
// (the constant terms cancel), which is a rational number.
//
// Candidates. The minimum of the piecewise-convex envelope is attained either
//   (1) at a hull vertex own minimum r = sqrt(d_i/a_i), if that r lies inside
//       the vertex active interval, or
//   (2) at a switching point of two adjacent hull vertices.
// There are O(h) candidates, h <= n, so the whole answer is O(n log n).
//
// Numerics. A switching value a_i*r + d_i/r + a_i + d_i with r = dd/da is the
// exact rational (a_i*dd^2 + d_i*da^2 + (a_i+d_i)*da*dd) / (da*dd), so it is
// evaluated and rounded to 4 decimals in exact integer arithmetic (128 bit).
// Vertex minima use long double. printf semantics (round half to even) are
// reproduced by the exact rounding below.
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>
using namespace std;

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

struct Pt { int a, d; };

static bool cmpPt(const Pt &x, const Pt &y) {
    if (x.a != y.a) return x.a < y.a;
    return x.d > y.d;
}

// print the rational p/d with exactly 4 decimals, round half to even
static void printRational(__int128 p, __int128 d) {
    __int128 q = p / d;
    __int128 rem = p % d;
    __int128 t = rem * 10000;
    __int128 fr = t / d;
    __int128 r2 = t % d;
    if (2 * r2 > d) fr++;
    else if (2 * r2 == d && (fr & 1)) fr++;
    if (fr == 10000) { q++; fr = 0; }
    printf("%lld.%04lld\n", (long long)q, (long long)fr);
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    Pt *p = (Pt *)malloc(sizeof(Pt) * (size_t)n);
    if (!p) return 0;
    for (int i = 0; i < n; i++) { p[i].a = readInt(); p[i].d = readInt(); }

    sort(p, p + n, cmpPt);

    // one point per atk value, the largest dnf dominates the others
    int m = 0;
    for (int i = 0; i < n; i++)
        if (i == 0 || p[i].a != p[i - 1].a) p[m++] = p[i];

    // drop dominated points: right to left, keep only new maxima of dnf
    unsigned char *keep = (unsigned char *)malloc((size_t)m);
    if (!keep) return 0;
    int maxd = -1;
    for (int i = m - 1; i >= 0; i--) {
        if (p[i].d > maxd) { keep[i] = 1; maxd = p[i].d; }
        else keep[i] = 0;
    }
    int k = 0;
    for (int i = 0; i < m; i++) if (keep[i]) p[k++] = p[i];
    free(keep);
    m = k;

    // upper convex hull of the Pareto frontier (a increasing, d decreasing)
    int h = 0;
    for (int i = 0; i < m; i++) {
        while (h >= 2) {
            long long cr = (long long)(p[h - 1].a - p[h - 2].a) * (long long)(p[i].d - p[h - 2].d)
                         - (long long)(p[h - 1].d - p[h - 2].d) * (long long)(p[i].a - p[h - 2].a);
            if (cr >= 0) h--;
            else break;
        }
        p[h++] = p[i];
    }

    long double best = 1e100L;
    bool bestIsRational = false;
    __int128 bestP = 0, bestD = 1;
    if (h == 1) {
        best = (long double)p[0].a + (long double)p[0].d
             + 2.0L * sqrtl((long double)p[0].a * (long double)p[0].d);
    } else {
        // switching points of adjacent hull vertices: exact rational values
        for (int i = 0; i + 1 < h; i++) {
            long long da = (long long)p[i + 1].a - (long long)p[i].a;
            long long dd = (long long)p[i].d - (long long)p[i + 1].d;
            __int128 D = (__int128)da * dd;
            __int128 N = (__int128)p[i].a * dd * dd + (__int128)p[i].d * da * da;
            __int128 P = N + ((__int128)p[i].a + p[i].d) * D;
            long double approx = (long double)P / (long double)D;
            if (approx < best) {
                best = approx;
                bestIsRational = true;
                bestP = P;
                bestD = D;
            }
        }
        // own minima of hull vertices that lie inside their active interval
        for (int i = 0; i < h; i++) {
            long double r0 = sqrtl((long double)p[i].d / (long double)p[i].a);
            bool ok = true;
            if (i > 0) {
                long double rl = ((long double)p[i - 1].d - (long double)p[i].d)
                               / ((long double)p[i].a - (long double)p[i - 1].a);
                if (r0 < rl) ok = false;
            }
            if (ok && i + 1 < h) {
                long double rr = ((long double)p[i].d - (long double)p[i + 1].d)
                               / ((long double)p[i + 1].a - (long double)p[i].a);
                if (r0 > rr) ok = false;
            }
            if (ok) {
                long double v = (long double)p[i].a + (long double)p[i].d
                              + 2.0L * sqrtl((long double)p[i].a * (long double)p[i].d);
                if (v < best) { best = v; bestIsRational = false; }
            }
        }
    }

    if (bestIsRational) printRational(bestP, bestD);
    else printf("%.4Lf\n", best);
    free(p);
    return 0;
}
