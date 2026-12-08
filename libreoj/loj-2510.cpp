// LibreOJ 2510 -- "AHOI / HNOI2018" Roads
// displayId 2510, API id 2510 (getProblem returns meta.id = meta.displayId =
// 2510, so there is no 367-style id mismatch).
// AC 358 / 645 = 55.50% (live queryProblemSet, 2026-12-05).
//
// Model (condensed statement).
//   W has n-1 cities (1..n-1, city 1 is the capital) and n villages (1..n).
//   Every city u receives exactly one road and one railway; the road starts at
//   s_u, the railway starts at t_u.  A positive start is a city id (it is > u:
//   the input is a topological order), a negative start -k is village k.
//   Every non-capital node has exactly one outgoing edge and no edge enters a
//   village, so the network is a rooted binary tree at city 1 and every
//   village is a leaf.  We must renovate exactly one of the two edges that
//   enter each city.  For village v let x = number of unrenovated roads and
//   y = number of unrenovated railways on its way to the capital; the village
//   pays c_v * (a_v + x) * (b_v + y).  Minimise the total payment.
//
// DP.
//   dp[u][i][j] = minimum total payment of the villages in the subtree of u,
//   given that the path from u upwards (u itself excluded) contains i
//   unrenovated roads and j unrenovated railways.  Let p / q be the road /
//   railway child of u.
//     u is a village: dp[u][i][j] = c_u * (a_u + i) * (b_u + j)
//     u is a city:
//       dp[u][i][j] = min( dp[p][i][j]   + dp[q][i][j+1],   renovate the road
//                          dp[p][i+1][j] + dp[q][i][j] )    renovate the rail
//   Answer: dp[1][0][0].
//
// Why the recurrence is exact.
//   Look at the two edges entering a city u.  Exactly one of them is
//   renovated, so the plans split into two disjoint classes:
//   (a) road into u renovated.  Then the road edge p->u adds 0 unrenovated
//       roads to p, and the unrenovated rail edge q->u adds one railway to q;
//       the two subtrees are then independent, cost dp[p][i][j] +
//       dp[q][i][j+1].  (b) rail into u renovated, symmetric, cost
//       dp[p][i+1][j] + dp[q][i][j].
//   Every plan of subtree(u) lies in exactly one class, and inside a class the
//   choices for the two subtrees are independent, so the minimum over both
//   branches is the true optimum.  Induction on subtree height; a village leaf
//   is the definition of the payment.  dp[1][0][0] counts the edges above the
//   capital, of which there are none, so it is the answer.
//
// State bounds (no clamping, no out-of-range read).
//   The statement guarantees every village reaches the capital through at
//   most 40 edges: every village has depth <= 40, and every city has depth
//   <= 39 (a city has two children, hence a descendant village one level
//   deeper).  The table of a node at depth d is filled for 0 <= i,j <= d;
//   its two recursive branches only query i+1 <= d+1 and j+1 <= d+1, which is
//   exactly the filled square of a child (child depth = d+1).  So every read
//   hits a written cell and no index can exceed 40.
//   A table is 41x41 long long = 13448 B.  Children are freed right after the
//   merge, so at most O(D) tables are alive and the peak is about
//   40 * 13448 B = 526 KiB, not the 538 MiB a dense dp[40000][41][41] needs.
//   Arithmetic: c <= 1e9, a,b <= 60, i,j <= 40, hence one village pays at most
//   1e9 * 100 * 100 = 1e13 and the total is at most 20000 * 1e13 = 2e17,
//   well inside 2^63-1 = 9.22e18 (all sums are on non-negative numbers).
//
// Subtasks (single code path, no special case for any part).
//   tests 1-4    n <= 20                                         O(n D^2)
//   tests 5-8    a,b,c <= 5, n <= 50                             O(n D^2)
//   tests 9-12   n <= 2000                                       O(n D^2)
//   tests 13-20  n <= 20000, a,b <= 60, c <= 1e9, depth <= 40    O(n D^2)
//   Time O(sum over nodes of (depth+1)^2) <= O(n D^2); space O(D^3) with
//   D = 40 (peak 526 KiB).
//
// Pitfalls handled (each was attacked by the verification harness).
//   * 20000 cities: a dense table per node would exceed the 512 MiB limit, so
//     tables are allocated on the recursion stack and freed after merging.
//   * The "+1" must go to the child of the edge that is NOT renovated
//     (renovate the road => the rail child gets j+1).  Swapping the two
//     increment targets is the classic bug; exhaustive random testing kills it.
//   * A negative start is a village, not malformed input: -k maps to village k.
//   * No floating point, no modulo, no modular inverse, no shifts: none of the
//     known trap classes (378/379/10) applies, and the file is pure ASCII.
//
// Compile: g++ -std=c++14 -O2 -I/tmp/gshim -o /tmp/loj2510 loj-2510.cpp

#include <cstdio>

const int MAXN = 20005;
const int DMAX = 40;      // maximum village depth stated on the problem page
const int SZ = DMAX + 1;  // indices 0..40, exactly the reachable bound

static int n;
static int roadChild[MAXN], railChild[MAXN];  // start of the edge into a city
static long long va[MAXN], vb[MAXN], vc[MAXN];  // parameters of each village

// Returns a freshly allocated SZ*SZ table for the subtree of u, filled for
// 0 <= i,j <= depth.  u > 0 is a city, u < 0 is village -u.
static long long* dfs(int u, int depth) {
    long long* f = new long long[SZ * SZ];
    if (u < 0) {
        int v = -u;
        for (int i = 0; i <= depth; ++i) {
            long long perRoad = vc[v] * (va[v] + i);
            long long* row = f + i * SZ;
            for (int j = 0; j <= depth; ++j) row[j] = perRoad * (vb[v] + j);
        }
        return f;
    }
    long long* L = dfs(roadChild[u], depth + 1);
    long long* R = dfs(railChild[u], depth + 1);
    for (int i = 0; i <= depth; ++i) {
        long long* row = f + i * SZ;
        const long long* l0 = L + i * SZ;
        const long long* r0 = R + i * SZ;
        const long long* l1 = L + (i + 1) * SZ;
        for (int j = 0; j <= depth; ++j) {
            long long renovateRoad = l0[j] + r0[j + 1];  // rail edge is open
            long long renovateRail = l1[j] + r0[j];      // road edge is open
            row[j] = renovateRoad < renovateRail ? renovateRoad : renovateRail;
        }
    }
    delete[] L;
    delete[] R;
    return f;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    // The statement implies n >= 2 (there is at least the capital city 1 and
    // n-1 >= 1 cities), but stay safe on a malformed file instead of running
    // into the sentinel city 0.
    if (n <= 1) {
        printf("0\n");
        return 0;
    }
    for (int i = 1; i <= n - 1; ++i) scanf("%d %d", &roadChild[i], &railChild[i]);
    for (int i = 1; i <= n; ++i) scanf("%lld %lld %lld", &va[i], &vb[i], &vc[i]);
    long long* f = dfs(1, 0);
    printf("%lld\n", f[0]);
    delete[] f;
    return 0;
}
