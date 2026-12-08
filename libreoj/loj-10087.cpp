// LOJ-10087 "Intervals" (a.k.a. POJ 1201, Southwestern Europe 2002)
// Pick as few integers from [0, 50000] as possible so that every given
// closed interval [a_i, b_i] contains at least c_i picked integers.
//
// ---------------------------------------------------------------------------
// ALGORITHM: greedy by increasing right endpoint, always take the RIGHTMOST
//            still-free position inside the interval.  A disjoint-set
//            "previous free slot" pointer makes each pick O(alpha), a BIT
//            counts how many are already picked inside [a, b].
// COMPLEXITY: O((n + U) log U) time, O(U) memory, U = 50001.
//             Every interval costs one BIT query pair, and the TOTAL number of
//             picks over the whole run is <= U (each position is picked once),
//             so the loops are bounded.  No amortization hand-waving needed.
//
// ---------------------------------------------------------------------------
// WHY THE GREEDY IS OPTIMAL (exchange argument, four steps)
//
// Let G be the set built so far after handling some prefix of the intervals in
// order of non-decreasing right endpoint b.  We keep the invariant
//     (I) G is feasible for every interval already processed, and
//     (II) there exists an optimal solution S with G subseteq S.
//
// Take the next interval [a, b, c].  Let F = [a,b] \ G (still-free positions in
// [a,b]) and k = max(0, c - |G & [a,b]|).  The greedy adds A = the k LARGEST
// elements of F, recursively from the right.  Note |F| >= c - |G&[a,b]| = k
// because c <= b - a + 1 is guaranteed by the statement, so the loop always
// succeeds and the answer never needs a clamp.
//
// Since S is feasible and G subseteq S, S & [a,b] contains at least
// |G&[a,b]| + k elements of {G&[a,b]} union F, hence we may choose a subset
// Q subseteq (S & F) with |Q| = k.  Sort A and Q decreasing: A has the k
// largest elements of F, so a_i >= q_i for every i.  Define
//     S' = (S \ Q) union A.
// |S'| <= |S|, and G union A subseteq S'.  Feasibility of S':
//   * empty intervals: unaffected;
//   * intervals [a',b'] already processed (b' <= b): they still contain all of
//     G & [a',b'], which alone already gives >= c' points, so dropping points
//     of S\G cannot hurt them;
//   * intervals [a'',b''] not yet processed (b'' >= b): every q in Q moves to
//     some a >= q with a <= b <= b'', and q <= b'' was in [a'',b''] with
//     a'' <= q <= a, so the moved point stays inside [a'', b''].
// Hence S' is feasible, has no more elements, and contains G union A: (II) holds
// after the step.  When every interval is processed, (I) says G is feasible
// and (II) says |G| <= |OPT|, so |G| = |OPT|.
//
// ---------------------------------------------------------------------------
// SANITY / ENDPOINT CHECKS (done by hand before coding)
//   * n = 1  => answer = c_1 : the loop adds exactly c_1 - 0 points.
//   * a = b = 0, c = 1 => answer = 1 (shifted position 1).
//   * a = b = 50000, c = 1 => answer = 1 (shifted position 50001, the top).
//   * c_i = b_i - a_i + 1 => answer = b_max - a_min + 1 at least on a single
//     interval: the loop fills the whole interval, no clamp needed.
//
// ---------------------------------------------------------------------------
// ASCII only (submitted to LOJ); integer arithmetic only, no <cmath> needed.

#include <cstdio>
#include <algorithm>
#include <cassert>

using namespace std;

static const int LIM = 50000;   // largest coordinate in the statement
static const int POS = LIM + 1; // shifted positions 1 .. POS

struct Interval {
    int a, b, c;                // shifted a, shifted b, required count
};

static Interval iv[50005];
static int par[POS + 2];        // par[x] = largest still-free position <= x
static int bit[POS + 2];        // Fenwick tree over picked counts

static bool cmpByRight(const Interval &x, const Interval &y) {
    if (x.b != y.b) return x.b < y.b;
    return x.a < y.a;
}

// Largest free position <= x.  0 is a permanent sentinel meaning "none".
static int findRoot(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != r) {       // path compression, iterative
        int nx = par[x];
        par[x] = r;
        x = nx;
    }
    return r;
}

static void bitAdd(int i) {
    for (; i <= POS; i += i & -i) ++bit[i];
}

static int bitSum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        int a, b, c;
        if (scanf("%d %d %d", &a, &b, &c) != 3) return 0;
        iv[i].a = a + 1;        // shift 0..50000 -> 1..50001
        iv[i].b = b + 1;
        iv[i].c = c;
    }
    sort(iv, iv + n, cmpByRight);

    for (int i = 0; i <= POS; ++i) par[i] = i;

    int ans = 0;
    for (int i = 0; i < n; ++i) {
        const int a = iv[i].a, b = iv[i].b, c = iv[i].c;
        int have = bitSum(b) - bitSum(a - 1);
        for (int need = c - have; need > 0; --need) {
            int p = findRoot(b);
            // c <= b - a + 1 makes p >= a unreachable-outside; keep it loud
            // instead of silently clamping (debug builds only, LOJ uses -O2).
            assert(p >= a);
            par[p] = findRoot(p - 1);   // mark p as taken
            bitAdd(p);
            ++ans;
        }
    }
    printf("%d\n", ans);
    return 0;
}
