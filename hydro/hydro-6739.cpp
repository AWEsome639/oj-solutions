/*
 * Hydro problem 6739 -- luogu P2704 [NOI2001] "Artillery Position"
 * Place as many cannons as possible on an N x M map of plains (P) and
 * hills (H).  A cannon occupies one plain cell, and it attacks the two
 * cells to its left, right, up and down (range 2, no diagonal), so no
 * two cannons may share a row or a column within distance 2.
 *
 * Derivation
 * ----------
 * Columns are only M <= 10, so encode one row as a bitmask.
 * 1) Inside a row, two cannons may not be 1 or 2 columns apart:
 *      (s & (s << 1)) == 0  and  (s & (s << 2)) == 0.
 *    Masks satisfying this are the only legal row masks (<= 60 of them
 *    for M = 10); a mask is additionally legal on row r only if it has
 *    no bit on a hill cell of that row.
 * 2) Between rows r-1 and r two cannons may not stand in the same
 *    column (vertical distance 1); between rows r-2 and r neither
 *    (vertical distance 2).  Rows further apart never interact.
 * Hence the state is the pair of the last two row masks:
 *      dp[i][j] = best total when row r uses mask i and row r-1 uses j,
 * and the transition to a mask k on row r+1 is allowed iff
 *      (k & i) == 0  and  (k & j) == 0,
 * after which dp_next[k][i] = max(dp_next[k][i], dp[i][j] + popcount(k)).
 * The answer is the maximum over all states after the last row.
 *
 * Complexity: O(N * S^3) with S = number of legal masks <= 60, i.e.
 * about 2e7 operations for N = 100, M = 10, and O(S^2) memory.
 */
#include <cstdio>

static int n, m;
static char g[105][16];
static int hill[105];        /* bit j set iff row i, column j is a hill */
static int vm[1024];         /* legal row masks */
static int vc = 0;
static int pc[1024];         /* popcount of a mask */
static int dp[64][64];
static int ndp[64][64];

int main(void) {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%15s", g[i]) != 1) return 0;
        int h = 0;
        for (int j = 0; j < m; ++j)
            if (g[i][j] == 'H') h |= 1 << j;
        hill[i] = h;
    }
    int lim = 1 << m;
    for (int s = 0; s < lim; ++s) {
        if (s & (s << 1)) continue;      /* two cannons 1 column apart */
        if (s & (s << 2)) continue;      /* two cannons 2 columns apart */
        pc[vc] = __builtin_popcount((unsigned)s);
        vm[vc++] = s;
    }
    /* The mask 0 has index 0 because the enumeration starts at 0.
       -1 marks an unreachable state (e.g. a mask that is illegal on row 0). */
    for (int i = 0; i < vc; ++i)
        for (int j = 0; j < vc; ++j) dp[i][j] = -1;
    for (int i = 0; i < vc; ++i)
        if (!(vm[i] & hill[0])) dp[i][0] = pc[i];
    for (int r = 1; r < n; ++r) {
        for (int i = 0; i < vc; ++i)
            for (int j = 0; j < vc; ++j) ndp[i][j] = -1;
        for (int i = 0; i < vc; ++i) {
            if (vm[i] & hill[r]) continue;       /* cannon on a hill */
            for (int j = 0; j < vc; ++j) {
                if (vm[i] & vm[j]) continue;     /* vertical distance 1 */
                for (int t = 0; t < vc; ++t) {
                    if (dp[j][t] < 0) continue;
                    if (vm[i] & vm[t]) continue; /* vertical distance 2 */
                    int v = dp[j][t] + pc[i];
                    if (v > ndp[i][j]) ndp[i][j] = v;
                }
            }
        }
        for (int i = 0; i < vc; ++i)
            for (int j = 0; j < vc; ++j) dp[i][j] = ndp[i][j];
    }
    int ans = 0;
    for (int i = 0; i < vc; ++i)
        for (int j = 0; j < vc; ++j)
            if (dp[i][j] > ans) ans = dp[i][j];
    printf("%d\n", ans);
    return 0;
}
