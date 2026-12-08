// =====================================================================
// LOJ #2360  "Change Classroom" (NOIP2016)  displayId 2360 == API id 2360
// ---------------------------------------------------------------------
// Model
//   n periods; period i has classroom C[i] (default) and D[i] (the other
//   section).  Apply for at most m periods; an applied period i switches
//   to D[i] with probability K[i], independently of every other period.
//   Walking cost between consecutive periods is the shortest-path distance.
//   Minimise the EXPECTED total walking cost.
//
// Key identity (linearity of expectation)
//   E[ total ] = sum_{i=1..n-1} E[ dist(room_i, room_{i+1}) ].
//   Every term only involves the two neighbouring decisions, so a
//   left-to-right DP with state "(i, applications used, applied_i?)"
//   is enough.
//
// DP
//   f[i][j][0] = min expected cost of transitions 1..i-1 after deciding
//                periods 1..i, having submitted j applications, with
//                period i NOT applied.
//   f[i][j][1] = same, but period i IS applied.
//   Base: f[1][0][0] = 0, f[1][1][1] = 0 (if m >= 1), everything else INF.
//   Transition (p_i = P(success of i)):
//     f[i][j][0] = min(
//        f[i-1][j][0] + dist(C[i-1], C[i]),
//        f[i-1][j][1] + p1*dist(D[i-1], C[i]) + (1-p1)*dist(C[i-1], C[i]) )
//     f[i][j][1] = min(
//        f[i-1][j-1][0] + p2*dist(C[i-1], D[i]) + (1-p2)*dist(C[i-1], C[i]),
//        f[i-1][j-1][1]
//          + p1*p2    *dist(D[i-1], D[i])
//          + p1*(1-p2)*dist(D[i-1], C[i])
//          + (1-p1)*p2*dist(C[i-1], D[i])
//          + (1-p1)*(1-p2)*dist(C[i-1], C[i]) )
//   Answer: min over 0 <= j <= min(m, n) of min(f[n][j][0], f[n][j][1]).
//   Taking the minimum over j implements "at most m applications".
//
// Correctness (induction on i)
//   Fix any decision set S with |S| <= m.  For a fixed S the realised
//   rooms of the first i periods are independent across periods, and the
//   cost of transition i-1 depends only on (room_{i-1}, room_i).  The two
//   transitions above list exactly the four joint outcomes of the pair
//   (applied?_{i-1}, applied?_i) with their probabilities, so f[i][j][*]
//   equals the minimum expected partial cost over all decision sets of
//   size j whose last element has the prescribed applied-flag.  The
//   induction is immediate; minimising over j at i = n yields the answer.
//   (If C[i] == D[i] the four terms collapse but the formula stays valid.)
//
// Complexity
//   Floyd-Warshall O(v^3), DP O(n*m) states with O(1) work each.
//   v <= 300, n,m <= 2000  =>  ~2.7e7 + ~4e6*8 flops, well inside limits.
//
// Notes on the usual traps
//   * m is capped at n.  This is not a "silent clamp": one cannot submit
//     more than n applications, so every feasible decision set has
//     |S| <= min(m, n); the answer over j <= min(m, n) is unchanged.
//   * distances are ints (<= 299*100), sums are doubles; no overflow.
//   * pure ASCII, standard I/O, no freopen (this problem has no file IO).
// =====================================================================
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 2005;
static const int MAXV = 305;
static const double INF = 1e18;

static int n, m, v, e;
static int C[MAXN], D[MAXN];
static double K[MAXN];
static int dis[MAXV][MAXV];
// rolling rows: dp[0/1][j][applied?]
static double dp[2][MAXN][2];

int main() {
    if (scanf("%d %d %d %d", &n, &m, &v, &e) != 4) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &C[i]);
    for (int i = 1; i <= n; ++i) scanf("%d", &D[i]);
    for (int i = 1; i <= n; ++i) scanf("%lf", &K[i]);

    const int BIG = 1000000000;
    for (int i = 1; i <= v; ++i)
        for (int j = 1; j <= v; ++j)
            dis[i][j] = (i == j) ? 0 : BIG;

    for (int t = 0; t < e; ++t) {
        int a, b, w;
        scanf("%d %d %d", &a, &b, &w);
        if (w < dis[a][b]) {
            dis[a][b] = w;
            dis[b][a] = w;
        }
    }

    // Floyd-Warshall
    for (int t = 1; t <= v; ++t) {
        for (int i = 1; i <= v; ++i) {
            int dit = dis[i][t];
            if (dit == BIG) continue;
            for (int j = 1; j <= v; ++j) {
                int nd = dit + dis[t][j];
                if (nd < dis[i][j]) dis[i][j] = nd;
            }
        }
    }

    if (m > n) m = n;   // provably equivalent, see header comment

    for (int j = 0; j <= m; ++j) dp[1][j][0] = dp[1][j][1] = INF;
    dp[1][0][0] = 0.0;
    if (m >= 1) dp[1][1][1] = 0.0;

    for (int i = 2; i <= n; ++i) {
        int cur = i & 1, pre = cur ^ 1;
        for (int j = 0; j <= m; ++j) dp[cur][j][0] = dp[cur][j][1] = INF;

        const double p1 = K[i - 1], q1 = 1.0 - p1;
        const double p2 = K[i],     q2 = 1.0 - p2;
        const int c1 = C[i - 1], d1 = D[i - 1];
        const int c2 = C[i],     d2 = D[i];
        const double dd    = (double)dis[c1][c2];
        const double dd_dc = (double)dis[d1][c2];
        const double dd_cd = (double)dis[c1][d2];
        const double dd_dd = (double)dis[d1][d2];

        int lim = (i < m) ? i : m;
        for (int j = 0; j <= lim; ++j) {
            // period i not applied
            double best0 = dp[pre][j][0] + dd;
            double cand  = dp[pre][j][1] + p1 * dd_dc + q1 * dd;
            if (cand < best0) best0 = cand;
            dp[cur][j][0] = best0;

            // period i applied (needs j >= 1)
            if (j >= 1) {
                double best1 = dp[pre][j - 1][0] + p2 * dd_cd + q2 * dd;
                double cand1 = dp[pre][j - 1][1]
                             + p1 * p2 * dd_dd
                             + p1 * q2 * dd_dc
                             + q1 * p2 * dd_cd
                             + q1 * q2 * dd;
                if (cand1 < best1) best1 = cand1;
                dp[cur][j][1] = best1;
            }
        }
    }

    int last = n & 1;
    double ans = INF;
    int lim = (n < m) ? n : m;
    for (int j = 0; j <= lim; ++j) {
        if (dp[last][j][0] < ans) ans = dp[last][j][0];
        if (dp[last][j][1] < ans) ans = dp[last][j][1];
    }
    printf("%.2f\n", ans);
    return 0;
}
