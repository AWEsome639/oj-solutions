// Hydro 3489 / bzoj-P3939 [USACO 2015 Feb] Cow Hopscotch
// Count strictly down-right paths (1,1) -> (R,C) such that every jump goes to a
// cell of a different colour.  Answer modulo 1e9+7, R,C <= 750, K <= R*C.
//
// Derivation
// ----------
// Let dp[i][j] be the number of legal paths ending at (i,j), dp[1][1] = 1.
// A jump into (i,j) may start from any (x,y) with x < i, y < j, so
//     dp[i][j] = S(i,j) - T_c(i,j)
// where S(i,j)   = sum of dp[x][y] over x < i, y < j
//       T_c(i,j) = the same sum restricted to col[x][y] == col[i][j]
// A direct evaluation costs O(R^2 C^2) = 3e11 for R=C=750, far too slow.
//
// Both sums only look at rows strictly above i and columns strictly left of j,
// so the row order can be expanded as a divide-and-conquer over rows (CDQ):
//   solve(l,r):
//     solve(l,mid)                       -- dp of rows [l,mid] becomes final
//     cross: every source row in [l,mid] contributes to every target row in
//            [mid+1,r]; since l..mid < mid+1..r the row condition is automatic
//     solve(mid+1,r)
// In the cross step sweep the columns j = 1..C and maintain
//     tot    = sum of dp over block rows [l,mid], columns < j
//     col[c] = the same, restricted to colour c
// Before handling column j insert the dp values of column j-1 of the block
// (this is exactly the strict y < j requirement).  A target cell (i,j) then
// gets  tot - col[col[i][j]]  in O(1).  The colour array is reset lazily with a
// timestamp, so one cross step costs O((r-l+1)*C).
// Every CDQ level touches each cell a constant number of times, giving
//   time  O(R*C*log R),  memory O(R*C).

#include <cstdio>
#include <cstring>

static const int MOD = 1000000007;

static int R, C, K;
static int col[752][752];
static int dp[752][752];
static int acc[752 * 752 + 5];    // col[c] accumulator
static int stamp[752 * 752 + 5];  // lazy reset tag
static int curStamp = 0;

static void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    cdq(l, mid);

    ++curStamp;
    long long tot = 0;  // sum over block rows, columns < j
    for (int j = 1; j <= C; ++j) {
        if (j >= 2) {
            // add column j-1 of the source rows [l,mid]
            for (int x = l; x <= mid; ++x) {
                int v = dp[x][j - 1];
                if (!v) continue;
                tot += v;
                if (tot >= MOD) tot -= MOD;
                int c = col[x][j - 1];
                if (stamp[c] != curStamp) {
                    stamp[c] = curStamp;
                    acc[c] = 0;
                }
                int t = acc[c] + v;
                if (t >= MOD) t -= MOD;
                acc[c] = t;
            }
        }
        for (int i = mid + 1; i <= r; ++i) {
            int c = col[i][j];
            int bad = (stamp[c] == curStamp) ? acc[c] : 0;
            long long add = tot - bad;
            if (add < 0) add += MOD;
            int t = dp[i][j] + (int)add;
            if (t >= MOD) t -= MOD;
            dp[i][j] = t;
        }
    }
    cdq(mid + 1, r);
}

int main() {
    if (scanf("%d %d %d", &R, &C, &K) != 3) return 0;
    for (int i = 1; i <= R; ++i)
        for (int j = 1; j <= C; ++j) scanf("%d", &col[i][j]);

    memset(dp, 0, sizeof(dp));
    dp[1][1] = 1;
    cdq(1, R);

    printf("%d\n", dp[R][C]);
    return 0;
}
