#include <bits/stdc++.h>
using namespace std;

static const int INF = 1000000000;
static const int MAXS = 59049; // 3^10
static int n, m, q;
static int d[25][25];
static int S[12], T[12], L[12], R[12];
static int pw3[12];
static int pickedMask[MAXS], deliveredMask[MAXS], deliveredCnt[MAXS];
static int dp[MAXS][21];
// dp[state][pos]: earliest time to reach this ternary status state,
// where pos in [0,q) means at S[pos] (just picked pos),
// and pos in [q,2q) means at T[pos-q] (just delivered pos-q).

int main() {
    if (scanf("%d %d %d", &n, &m, &q) != 3) return 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) d[i][j] = (i == j ? 0 : INF);
    for (int i = 0; i < m; i++) {
        int u, v, c;
        scanf("%d %d %d", &u, &v, &c);
        if (c < d[u][v]) d[u][v] = c;
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++) {
            if (d[i][k] >= INF) continue;
            for (int j = 1; j <= n; j++) {
                if (d[k][j] >= INF) continue;
                int nd = d[i][k] + d[k][j];
                if (nd < d[i][j]) d[i][j] = nd;
            }
        }
    for (int i = 0; i < q; i++)
        scanf("%d %d %d %d", &S[i], &T[i], &L[i], &R[i]);

    pw3[0] = 1;
    for (int i = 1; i <= q; i++) pw3[i] = pw3[i - 1] * 3;
    int states = pw3[q];
    for (int s = 0; s < states; s++) {
        int x = s, pm = 0, dm = 0;
        for (int i = 0; i < q; i++) {
            int digit = x % 3; x /= 3;
            if (digit >= 1) pm |= 1 << i;
            if (digit == 2) dm |= 1 << i;
        }
        pickedMask[s] = pm;
        deliveredMask[s] = dm;
        deliveredCnt[s] = __builtin_popcount((unsigned)dm);
    }
    int totalPos = 2 * q;
    for (int s = 0; s < states; s++)
        for (int p = 0; p < totalPos; p++) dp[s][p] = INF;

    // First event: leave node 1 at time 0 and pick up some task.
    for (int j = 0; j < q; j++) {
        if (d[1][S[j]] >= INF) continue;
        int t = max(d[1][S[j]], L[j]);
        if (t <= R[j]) {
            int s = pw3[j];
            if (t < dp[s][j]) dp[s][j] = t;
        }
    }

    int ans = 0;
    for (int s = 1; s < states; s++) {
        int pm = pickedMask[s], dm = deliveredMask[s];
        int cnt = deliveredCnt[s];
        for (int p = 0; p < totalPos; p++) {
            int cur = dp[s][p];
            if (cur >= INF) continue;
            if (cnt > ans) ans = cnt;
            int pos = (p < q) ? S[p] : T[p - q];
            for (int j = 0; j < q; j++) {
                int bit = 1 << j;
                if (!(pm & bit)) {
                    // Pick up task j.
                    int dist = d[pos][S[j]];
                    if (dist >= INF) continue;
                    int t = cur + dist;
                    if (t < L[j]) t = L[j];
                    if (t <= R[j]) {
                        int ns = s + pw3[j];
                        if (t < dp[ns][j]) dp[ns][j] = t;
                    }
                } else if (!(dm & bit)) {
                    // Deliver task j (it is currently carried).
                    int dist = d[pos][T[j]];
                    if (dist >= INF) continue;
                    int t = cur + dist;
                    if (t <= R[j]) {
                        int ns = s + pw3[j];
                        int np = q + j;
                        if (t < dp[ns][np]) dp[ns][np] = t;
                    }
                }
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}
