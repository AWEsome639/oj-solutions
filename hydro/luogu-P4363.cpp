#include <bits/stdc++.h>
using namespace std;

/*
  Problem: chess on an n x m board; a cell may be filled only when its
  left neighbour and its upper neighbour are already filled.

  So after any number of moves the filled cells form a staircase: row i
  has exactly c[i] filled cells at its left end with
      m >= c[0] >= c[1] >= ... >= c[n-1] >= 0.
  A position is fully described by this vector c.

  The number of already filled cells k = sum c[i] fixes the side to move:
  k even -> the first (black) player moves, k odd -> the second moves.

  Define V(position) = (black total) - (white total) under optimal play
  from this position on.  Black maximises V, white minimises it, so
      V = max over legal moves of ( a[cell] + V(next) )   (k even)
      V = min over legal moves of ( V(next) - b[cell] )   (k odd)
  and V = 0 on a full board.

  The number of staircase positions is C(n+m, n) <= 184756, so a memoised
  minimax is enough.  Each position is ranked by its combinadic number,
  which turns the memo table into a plain array.
*/

int n, m;
long long a[12][12], b[12][12];
long long combi[25][25];
int stateCount;
long long *dp;
bool *seen;
int c[12];

/* combinadic rank of the staircase vector: injective into [0, stateCount) */
static int rankOf(const int *v) {
    int r = 0;
    for (int i = 1; i <= n; i++) {
        int y = v[n - i] + (i - 1);   /* 0 <= y <= n+m-1, strictly increasing */
        r += (int)combi[y][i];
    }
    return r;
}

static long long solve() {
    int total = 0;
    for (int i = 0; i < n; i++) total += c[i];
    int id = rankOf(c);
    if (seen[id]) return dp[id];

    bool blackMove = ((total & 1) == 0);
    long long best = blackMove ? (LLONG_MIN / 4) : (LLONG_MAX / 4);
    bool any = false;

    for (int i = 0; i < n; i++) {
        /* row i may grow iff it is not full and would not exceed row i-1 */
        if (c[i] < m && (i == 0 || c[i] < c[i - 1])) {
            any = true;
            int col = c[i];         /* 0-based column of the new cell */
            c[i]++;
            long long v = solve();
            c[i]--;
            if (blackMove) {
                v += a[i][col];
                if (v > best) best = v;
            } else {
                v -= b[i][col];
                if (v < best) best = v;
            }
        }
    }
    if (!any) best = 0;             /* board is full */

    dp[id] = best;
    seen[id] = true;
    return best;
}

int main() {
    if (scanf("%d%d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) scanf("%lld", &a[i][j]);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) scanf("%lld", &b[i][j]);

    int N = n + m;
    for (int i = 0; i <= N; i++) {
        combi[i][0] = 1;
        for (int j = 1; j <= i; j++)
            combi[i][j] = combi[i - 1][j - 1] + (j <= i - 1 ? combi[i - 1][j] : 0);
        for (int j = i + 1; j <= N; j++) combi[i][j] = 0;
    }
    stateCount = (int)combi[N][n];

    dp = new long long[stateCount];
    seen = new bool[stateCount]();
    memset(c, 0, sizeof(c));

    printf("%lld\n", solve());
    return 0;
}
