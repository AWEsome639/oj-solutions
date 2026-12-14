// Hydro 3478 / bzoj-P3928  [CERC2014] Outer space invaders
//
// Problem
// -------
// T test cases.  Alien i appears at time a_i, must be destroyed no later than
// b_i, it stands at distance d_i.  One shot fired at time t with power R kills
// every alien with  a_i <= t <= b_i  and  d_i <= R, and consumes R fuel cells.
// Kill everybody for the minimum total fuel.  1 <= T <= 250, 1 <= n <= 300,
// 1 <= a_i < b_i <= 1e4, 1 <= d_i <= 1e4.
//
// Derivation
// ----------
// (1) Only coordinate times matter.
//     Compress every a_i and b_i into a sorted unique array X[0..m-1]
//     (m <= 2n).  Suppose an optimal shot is fired at t with X[k] < t < X[k+1].
//     No alien starts or ends strictly between X[k] and X[k+1], so the set of
//     aliens present at t is { i : a_i <= X[k] and b_i >= X[k+1] }, and firing
//     the same R at X[k] meets the same aliens (its present set
//     { i : a_i <= X[k] <= b_i } is a superset).  Killing an alien earlier is
//     never harmful, so moving the shot to X[k] keeps the solution feasible and
//     keeps its cost.  Hence it suffices to shoot at coordinates.
//     (Both ends are inclusive: at t = b_i the alien is still alive, which is
//     exactly why the sample answers 7 by firing once at t = 4.)
//
// (2) Interval DP.
//     dp[l][r] = minimum cost to destroy all aliens whose whole life span
//                [a_i, b_i] lies inside [X[l], X[r]].
//     An interval that contains no such alien costs 0.
//
// (3) Recurrence.
//     Let p be the alien contained in [l,r] with the largest d (the target that
//     is hardest to kill inside this window).  Every valid solution must fire
//     some shot at a time T in [a_p, b_p] that kills p, so that shot has power
//     R >= d_p.  Inside the subproblem it never helps to use R > d_p: any alien
//     with larger d is *not* contained in [l,r], it crosses a border and is paid
//     for at an outer level, which charges its own d.  So charge exactly d_p for
//     this shot and fire it at coordinate T with aIdx[p] <= T <= bIdx[p].
//     After that shot the aliens still alive inside [l,r] are exactly those
//     whose whole span lies in [X[l], X[T-1]] or in [X[T+1], X[r]] (an alien of
//     [l,r] that covers T is dead, and one that does not cover T lies entirely
//     on one side).  Hence
//         dp[l][r] = d_p + min_{T in [aIdx[p], bIdx[p]]} ( dp[l][T-1]
//                                                          + dp[T+1][r] )
//     with the empty interval worth 0.  The answer is dp[0][m-1].
//
// (4) Speed.
//     m <= 2n <= 600.  Finding p by scanning all n aliens for every (l,r) would
//     cost O(m^2 n); instead fix l and sweep r upwards: the set of contained
//     aliens only grows, so the running maximum d never decreases and one pass
//     costs O(m + n) per l, i.e. O(m^2 + m n) overall.
//     The DP itself is O(m^3) worst case.  dps[l][r] is stored row major and a
//     transposed copy dpt[r][l] is maintained so that both dp[l][T-1] and
//     dp[T+1][r] are read from contiguous rows.
//     Total: time O(m^3 + m n) per test, memory O(m^2)  (2 * 605^2 * 4 B plus
//     the argmax table, about 4.4 MB), well inside 128 MB.

#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

static const int MAXM = 605;      // 2 * 300 compressed coordinates at most
static const int INF = 0x3f3f3f3f;

static int X[MAXM];               // compressed time coordinates
static int A[305], B[305], Dist[305];   // raw aliens
static int ai[305], bi[305];      // compressed indices of A[i], B[i]

static int dps[MAXM][MAXM];       // dps[l][r] = dp[l][r]
static int dpt[MAXM][MAXM];       // dpt[r][l] = dp[l][r], transposed copy
static int arg[MAXM][MAXM];       // arg[l][r] = alien with max d inside [l,r]
static int mnb[MAXM][MAXM];       // smallest bIdx among aliens inside [l,r]
static int mxa[MAXM][MAXM];       // largest aIdx among aliens inside [l,r]

static int headB[MAXM], nxt[305]; // aliens bucketed by compressed b index

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        int m = 0;
        for (int i = 0; i < n; i++) {
            scanf("%d %d %d", &A[i], &B[i], &Dist[i]);
            X[m++] = A[i];
            X[m++] = B[i];
        }
        sort(X, X + m);
        m = (int)(unique(X, X + m) - X);
        for (int i = 0; i < n; i++) {
            ai[i] = (int)(lower_bound(X, X + m, A[i]) - X);
            bi[i] = (int)(lower_bound(X, X + m, B[i]) - X);
        }

        // Bucket the aliens by the compressed index of their deadline.
        for (int j = 0; j < m; j++) headB[j] = -1;
        for (int i = 0; i < n; i++) {
            nxt[i] = headB[bi[i]];
            headB[bi[i]] = i;
        }

        // arg[l][r] = strongest alien fully contained in [X[l], X[r]].
        // For a fixed l the contained set grows with r, so a running maximum
        // is correct: scanning r upwards only ever inserts new candidates.
        for (int l = 0; l < m; l++) {
            int bestD = -1, bestI = -1, loB = -1, hiA = -1;
            for (int r = l; r < m; r++) {
                for (int i = headB[r]; i != -1; i = nxt[i]) {
                    if (ai[i] < l) continue;
                    if (Dist[i] > bestD) { bestD = Dist[i]; bestI = i; }
                    if (loB < 0) loB = r;              // first r that accepts
                    if (ai[i] > hiA) hiA = ai[i];
                }
                arg[l][r] = bestI;
                mnb[l][r] = loB;
                mxa[l][r] = hiA;
            }
        }

        // dp by increasing length; len == 1 intervals contain no alien because
        // a_i < b_i makes a one-point window impossible.
        for (int len = 1; len <= m; len++) {
            for (int l = 0; l + len - 1 < m; l++) {
                int r = l + len - 1;
                int p = arg[l][r];
                if (p < 0) {
                    dps[l][r] = 0;
                    dpt[r][l] = 0;
                    continue;
                }
                int lo = ai[p], hi = bi[p];     // l <= lo < hi <= r
                // dp[l][T-1] is 0 exactly while T <= mnb (no contained alien
                // ends before T) and dp[T+1][r] is 0 exactly while T >= mxa
                // (no contained alien starts after T).  When both can hold at
                // the same T the minimum is 0 and no loop is needed.
                int tlo = mxa[l][r] > lo ? mxa[l][r] : lo;
                int thi = mnb[l][r] < hi ? mnb[l][r] : hi;
                if (tlo <= thi) {
                    dps[l][r] = Dist[p];
                } else {
                    const int *rowL = dps[l];   // dp[l][T-1]
                    const int *rowR = dpt[r];   // dp[T+1][r]
                    int best = INF;
                    for (int t = lo; t <= hi; t++) {
                        int v = (t > l ? rowL[t - 1] : 0) +
                                (t < r ? rowR[t + 1] : 0);
                        if (v < best) best = v;
                    }
                    dps[l][r] = best + Dist[p];
                }
                dpt[r][l] = dps[l][r];
            }
        }

        printf("%d\n", dps[0][m - 1]);
    }
    return 0;
}
