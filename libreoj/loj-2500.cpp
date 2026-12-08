// LibreOJ 2500 - "Flappy Bird" (NOIP 2014, day 1 problem 3)
// https://loj.ac/p/2500
//
// ---------------------------------------------------------------------------
// MODEL
// ---------------------------------------------------------------------------
// The screen is a grid of length n (columns 0..n) and height m (rows 1..m).
// The bird starts at column 0 at ANY integer height 1..m, paying 0 clicks.
// The input gives, for each column i in [0,n-1], the rise X[i] of one click
// and the fall Y[i] of a no-click step.  In one unit of time the bird moves
// from column i to column i+1 in exactly one of two ways:
//   * click k >= 1 times: new height = min(m, h + k*X[i]); cost k clicks.
//     Heights above m are impossible, so hitting the ceiling clamps to m
//     (further clicks at height m are useless and never help).
//   * click 0 times:      new height = h - Y[i]; legal only if it is >= 1.
// A height of 0 (or below) is death.  At a column p that carries a pipe
// (P, L, H) the bird survives only at heights L < h < H, i.e. L+1..H-1;
// every other height is death at that column.
//
// ---------------------------------------------------------------------------
// DP
// ---------------------------------------------------------------------------
// f_i[h] = minimum clicks needed to be alive at column i, height h, having
//          passed every pipe whose column is <= i.
// Base:  f_0[h] = 0 for h = 1..m   (the start height is free).
// Step i -> i+1 (0 <= i < n):
//   fall:  f_{i+1}[h] <= f_i[h + Y[i]]                for h + Y[i] <= m
//   rise:  f_{i+1}[h] <= f_i[p] + k                    for k >= 1,
//                                                      h = min(m, p + k*X[i])
//   then:  f_{i+1}[h] = INF for every h outside the pipe gap at column i+1
//         (and INF for h = 0, which is never stored).
// Answer: if some f_n[h] is finite, print 1 and min_h f_n[h].
//         Otherwise no alive height exists at column i+1; the bird then has
//         passed exactly the pipes at columns <= i, print 0 and that count.
//
// PROOF OF CORRECTNESS
// --------------------
// (1) The state (column, height) is sufficient: the future depends only on the
//     current column and height, never on the path or click history, because
//     the transition rules and the pipe gaps are functions of the column.
// (2) Induction on the column: assume f_i is the true minimum for every
//     height.  Any legal move from column i is either 0 clicks (fall) or
//     k >= 1 clicks (rise); the two loops enumerate exactly these moves and
//     add their costs, so every legal arrival at column i+1 gets its true
//     minimum, and no illegal arrival (h <= 0, or above/below a pipe gap) is
//     kept.  Hence f_{i+1} is correct.
// (3) The rise loop is a complete-knapsack style relaxation.  Seeding
//     rise[min(m,p+X[i])] = f_i[p] + 1 covers the first click from every
//     reachable p.  Scanning heights in increasing order, the transition
//     rise[min(m,h+X[i])] = rise[h] + 1 adds one more click to already
//     computed states.  Since X[i] > 0 (problem constraint), every edge goes
//     from a smaller height to a larger one (or to the ceiling m), so the
//     increasing scan has already fixed rise[h] when it is used.  Thus all
//     k >= 1 are considered, in O(m) instead of O(m^2).
// (4) A pipe is handled by deleting the forbidden heights at its column,
//     which is exactly the collision rule.  If all heights die at column
//     i+1, no continuation exists (a bird cannot skip a column), so the
//     game ends there and the reported pass count is right.
//
// SUBTASK COVERAGE (statement constraints)
// ----------------------------------------
//  30%: n <= 10,   m <= 10,   k = 0          -> handled (O(nm)).
//  50%: n <= 20,   m <= 10                   -> handled.
//  70%: n <= 1000, m <= 100                  -> handled.
// 100%: n <= 10000, m <= 1000, k < n, 0 < X,Y < m, 0 <= L < H <= m,
//       L+1 < H (at least one integer height in every gap) -> handled.
// The algorithm is O(n*m) time and O(m) memory, well inside 1000 ms / 128 MiB.
// X,Y >= 1 together with the height cap m guarantee that the answer (when it
// exists) is at most n*m <= 10^7, so int is safe; INF = 10^9 is used.
//
// ---------------------------------------------------------------------------
#include <cstdio>
#include <algorithm>
using namespace std;

const int MAXN = 10005;
const int MAXM = 1005;
const int INF  = 1000000000;

int n, m, k;
int upCost[MAXN], downCost[MAXN];
int lowGap[MAXN], highGap[MAXN];   // alive at column p iff lowGap[p] < h < highGap[p]
bool hasPipe[MAXN];
int dp[MAXM], ndp[MAXM], rise[MAXM];

int main() {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 1;
    for (int i = 0; i < n; ++i) scanf("%d %d", &upCost[i], &downCost[i]);

    // Default gap: every height 1..m is alive (low = 0, high = m+1).
    for (int i = 0; i <= n; ++i) {
        lowGap[i] = 0;
        highGap[i] = m + 1;
        hasPipe[i] = false;
    }
    for (int i = 0; i < k; ++i) {
        int p, l, h;
        scanf("%d %d %d", &p, &l, &h);
        lowGap[p] = l;
        highGap[p] = h;
        hasPipe[p] = true;          // pipes are given in arbitrary order
    }

    // Start at column 0: any integer height 1..m, zero clicks.
    for (int h = 1; h <= m; ++h) dp[h] = 0;

    int passed = 0;                 // pipes at columns <= current column
    for (int i = 0; i < n; ++i) {
        for (int h = 1; h <= m; ++h) {
            ndp[h] = INF;
            rise[h] = INF;
        }

        // Move without clicking: height drops by downCost[i], must stay >= 1.
        for (int h = 1; h + downCost[i] <= m; ++h)
            if (dp[h + downCost[i]] < INF)
                ndp[h] = min(ndp[h], dp[h + downCost[i]]);

        // Move with at least one click: first click from every old state.
        for (int p = 1; p <= m; ++p) {
            if (dp[p] >= INF) continue;
            int t = p + upCost[i];
            if (t > m) t = m;       // ceiling clamps the height to m
            rise[t] = min(rise[t], dp[p] + 1);
        }
        // Further clicks; increasing heights make this a valid DAG scan.
        for (int p = 1; p < m; ++p) {
            if (rise[p] >= INF) continue;
            int t = p + upCost[i];
            if (t > m) t = m;
            rise[t] = min(rise[t], rise[p] + 1);
        }
        for (int h = 1; h <= m; ++h)
            if (rise[h] < ndp[h]) ndp[h] = rise[h];

        // Pipe at column i+1 kills every height outside its gap.
        int best = INF;
        for (int h = 1; h <= m; ++h) {
            if (h <= lowGap[i + 1] || h >= highGap[i + 1]) ndp[h] = INF;
            if (ndp[h] < best) best = ndp[h];
            dp[h] = ndp[h];
        }

        if (best >= INF) {          // no alive height at column i+1
            printf("0\n%d\n", passed);
            return 0;
        }
        if (hasPipe[i + 1]) ++passed;
    }

    int ans = INF;
    for (int h = 1; h <= m; ++h)
        if (dp[h] < ans) ans = dp[h];
    printf("1\n%d\n", ans);
    return 0;
}
