#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

/*
 * bzoj#P2739  Farthest Point  (hydro pid bzoj-P2739)
 *
 * Given a convex polygon (vertices 1..N in counter-clockwise order, several
 * test cases, S = sum of N <= 500000), for every vertex print the index of the
 * farthest vertex; on ties print the smallest index.
 *
 * Idea (rotating calipers, non-local version):
 *   With the index of each vertex unrolled so that candidates for vertex i live
 *   in [i+1, i+N-1], the leftmost farthest index L_i and the rightmost farthest
 *   index R_i satisfy  R_i <= L_{i+1}  (row maxima of the distance matrix are
 *   monotone along the boundary of a convex polygon).  The distance sequence
 *   itself is *not* unimodal (a thin polygon can dip between two peaks), so the
 *   usual "advance a pointer while distance grows" calipers is wrong; the
 *   monotone-maxima property does however allow a divide & conquer search:
 *   solve(il,ir,jl,jr) evaluates the middle row over [jl,jr] only and recurses
 *   with [jl, L_mid] and [R_mid, jr].  Total O(N log N) distance evaluations.
 */

static const int MAXN = 500005;
static int N;
static ll X[MAXN], Y[MAXN];
static int Ans[MAXN];

static inline ll d2(int i, int j) {
    ll dx = X[i] - X[j], dy = Y[i] - Y[j];
    return dx * dx + dy * dy;
}

/* i in [il,ir]; its farthest absolute index is known to be in [jl,jr] */
static void solve(int il, int ir, int jl, int jr) {
    if (il > ir) return;
    int mid = (il + ir) >> 1;
    int lo = max(jl, mid + 1);
    int hi = min(jr, mid + N - 1);      /* candidates: mid+1 .. mid+N-1 */
    ll best = -1;
    int bl = lo, br = lo;               /* leftmost / rightmost maximizer */
    int bmod = lo % N;                  /* smallest vertex number among them */
    for (int jj = lo; jj <= hi; jj++) {
        int j = jj % N;
        ll v = d2(mid, j);
        if (v > best) {
            best = v; bl = br = jj; bmod = j;
        } else if (v == best) {
            br = jj;
            if (j < bmod) bmod = j;     /* ties: smallest index */
        }
    }
    Ans[mid] = bmod + 1;
    solve(il, mid - 1, jl, bl);
    solve(mid + 1, ir, br, jr);
}

/* ---------------- buffered input ---------------- */
static const size_t IB = 1 << 22;
static char ibuf[IB];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) {
        ilen = fread(ibuf, 1, IB, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static bool readInt(ll &out) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

/* ---------------- buffered output ---------------- */
static char *obuf;
static size_t opos;
static const size_t OCAP = 1 << 22;
static void init_out() { obuf = (char *)malloc(OCAP); opos = 0; }
static void flush_if_needed() {
    if (opos >= OCAP - 64) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}
static void writeInt(ll v) {
    flush_if_needed();
    char tmp[24];
    int t = 0;
    if (v == 0) { obuf[opos++] = '0'; obuf[opos++] = '\n'; return; }
    bool neg = v < 0;
    if (neg) v = -v;
    while (v > 0) { tmp[t++] = char('0' + (v % 10)); v /= 10; }
    if (neg) obuf[opos++] = '-';
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}
static void fini_out() { if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; } }

int main() {
    init_out();
    ll T;
    if (!readInt(T)) { fini_out(); return 0; }
    while (T-- > 0) {
        ll n64;
        if (!readInt(n64)) break;
        N = (int)n64;
        for (int i = 0; i < N; i++) {
            ll x, y;
            readInt(x); readInt(y);
            X[i] = x; Y[i] = y;
        }
        if (N <= 0) continue;
        if (N == 1) { writeInt(1); continue; }
        if (N == 2) { writeInt(2); writeInt(1); continue; }
        solve(0, N - 1, 1, 2 * N - 1);
        for (int i = 0; i < N; i++) writeInt(Ans[i]);
    }
    fini_out();
    return 0;
}
