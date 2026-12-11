// Hydro bzoj-P1084 == BZOJ 1084 == Luogu P2331 [SCOI2005] max sum of k submatrices
// n <= 100, m <= 2, k <= 10, |a[i][j]| <= 32767.  1000 ms / 256 MiB.
//
// MODEL
//   Pick at most k pairwise cell-disjoint axis-aligned sub-rectangles and
//   maximise the sum of their entries.  Taking nothing is allowed, so the
//   answer is clamped at 0 (reference solutions for this problem initialise
//   the whole dp table to 0, i.e. "at most k", and the Luogu edition of the
//   statement explicitly allows an empty submatrix).  Therefore
//        answer = max(0, best over <= k rectangles).
//
// m == 1  --  k maximum-sum disjoint subarrays (classic).
//   g[i][j] = best using rows 1..i with at most j intervals
//   g[i][j] = max( g[i-1][j] , max_{1<=l<=i} g[l-1][j-1] + S[i] - S[l-1] )
//   with S the prefix sums and g[0][*] = g[*][0] = 0.  O(n^2 k) = 1e5.
//
// m == 2  --  row-scan DP; the state says which cells of the current row are
//   covered and how those cells group into rectangles:
//     s0 : row not covered at all
//     s1 : only the left cell, continuing a rectangle inside column 1
//     s2 : only the right cell, continuing a rectangle inside column 2
//     s3 : both cells, covered by TWO different rectangles (one per column)
//     s4 : both cells, covered by ONE width-2 rectangle
//   A rectangle is "opened" the first row in which its column group appears
//   after that group was closed; every opening consumes one of the k pieces.
//
//   Illegal transitions are simply not enumerated.  In particular the same
//   rectangle can never start covering the second column in a later row,
//   because a rectangle is a full (row interval) x (column interval) block;
//   such a move would have to add the other column's values to earlier rows
//   of that rectangle retroactively.  Hence s1->s4 and s2->s4 mean "new
//   width-2 rectangle starts here" (cost 1), not "grow the open one".
//
//   transition table, value = new rectangles consumed, gain = x (+y) of row i
//     to s0 : from s0..s4                        cost 0
//     to s1 : from s1 cost 0, from s3 cost 0, from s0/s2/s4 cost 1
//     to s2 : from s2 cost 0, from s3 cost 0, from s0/s1/s4 cost 1
//     to s3 : from s3 cost 0, from s1/s2 cost 1, from s0/s4 cost 2
//     to s4 : from s4 cost 0, from s0/s1/s2/s3 cost 1
//   (s3->s0 ->s3 would be the only "cheaper" path for s0/s4 -> s3, but two
//    rows are needed for that, and it would consume 2 rectangles anyway.)
//
// ANSWER: max over j <= k and all states of dp[n][j][state], clamped at 0.
// Totals stay inside int: 100 * 2 * 32767 < 6.6e6.

#include <cstdio>
#include <algorithm>

using namespace std;

static const int NEG = -1000000000;
static const int MAXN = 105;
static const int MAXK = 15;

static int a[MAXN][3];
static int pref[MAXN];
static int g[MAXN][MAXK];      /* m == 1 table                     */
static int dp[2][MAXK][5];     /* m == 2 table, rolled over rows   */

int main() {
    int n, m, K;
    if (scanf("%d %d %d", &n, &m, &K) != 3) return 0;
    /* "at most k": k > n*m can never help, clamp so the tables stay small
       even if a malformed k arrives (statement guarantees k <= 10). */
    if (K > n * m) K = n * m;
    if (K > 12) K = 12;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (scanf("%d", &a[i][j]) != 1) return 0;

    if (m == 1) {
        for (int i = 1; i <= n; ++i) pref[i] = pref[i - 1] + a[i][1];
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= K; ++j) g[i][j] = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= K; ++j) {
                int best = g[i - 1][j];                 /* do not use row i for a new interval */
                for (int l = 1; l <= i; ++l) {           /* last interval is [l .. i]         */
                    int v = g[l - 1][j - 1] + pref[i] - pref[l - 1];
                    if (v > best) best = v;
                }
                g[i][j] = best < 0 ? 0 : best;
            }
        printf("%d\n", g[n][K]);
        return 0;
    }

    /* m == 2 */
    for (int j = 0; j <= K; ++j)
        for (int s = 0; s < 5; ++s) dp[0][j][s] = NEG;
    dp[0][0][0] = 0;

    for (int i = 1; i <= n; ++i) {
        int cur = i & 1, pre = cur ^ 1;
        int x = a[i][1], y = a[i][2];
        for (int j = 0; j <= K; ++j)
            for (int s = 0; s < 5; ++s) dp[cur][j][s] = NEG;

        for (int j = 0; j <= K; ++j) {
            int best;

            /* s0: row i unused, nothing is open at row i */
            best = NEG;
            for (int s = 0; s < 5; ++s) best = max(best, dp[pre][j][s]);
            dp[cur][j][0] = best;

            /* s1: left cell only */
            best = max(dp[pre][j][1], dp[pre][j][3]);
            if (j >= 1) {
                best = max(best, dp[pre][j - 1][0]);
                best = max(best, dp[pre][j - 1][2]);
                best = max(best, dp[pre][j - 1][4]);
            }
            if (best > NEG / 2) dp[cur][j][1] = best + x;

            /* s2: right cell only */
            best = max(dp[pre][j][2], dp[pre][j][3]);
            if (j >= 1) {
                best = max(best, dp[pre][j - 1][0]);
                best = max(best, dp[pre][j - 1][1]);
                best = max(best, dp[pre][j - 1][4]);
            }
            if (best > NEG / 2) dp[cur][j][2] = best + y;

            /* s3: both cells, two rectangles */
            best = dp[pre][j][3];
            if (j >= 1) {
                best = max(best, dp[pre][j - 1][1]);
                best = max(best, dp[pre][j - 1][2]);
            }
            if (j >= 2) {
                best = max(best, dp[pre][j - 2][0]);
                best = max(best, dp[pre][j - 2][4]);
            }
            if (best > NEG / 2) dp[cur][j][3] = best + x + y;

            /* s4: both cells, one width-2 rectangle */
            best = dp[pre][j][4];
            if (j >= 1)
                for (int s = 0; s <= 3; ++s) best = max(best, dp[pre][j - 1][s]);
            if (best > NEG / 2) dp[cur][j][4] = best + x + y;
        }
    }

    int ans = 0;                       /* empty selection is legal */
    int last = n & 1;
    for (int j = 0; j <= K; ++j)
        for (int s = 0; s < 5; ++s) ans = max(ans, dp[last][j][s]);
    printf("%d\n", ans);
    return 0;
}
