#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M, R;
    if (scanf("%d %d %d", &N, &M, &R) != 3) return 0;
    vector<int> r(R);
    for (int i = 0; i < R; i++) { scanf("%d", &r[i]); r[i]--; }
    const long long INF = (long long)1e18;
    vector<vector<long long>> d(N, vector<long long>(N, INF));
    for (int i = 0; i < N; i++) d[i][i] = 0;
    for (int i = 0; i < M; i++) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        a--; b--;
        if (c < d[a][b]) { d[a][b] = c; d[b][a] = c; }
    }
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 0; j < N; j++) {
                if (d[k][j] == INF) continue;
                long long v = d[i][k] + d[k][j];
                if (v < d[i][j]) d[i][j] = v;
            }
        }
    vector<vector<long long>> dp(1 << R, vector<long long>(R, INF));
    for (int i = 0; i < R; i++) dp[1 << i][i] = 0;
    for (int mask = 0; mask < (1 << R); mask++) {
        for (int last = 0; last < R; last++) {
            if (!(mask >> last & 1)) continue;
            if (dp[mask][last] == INF) continue;
            for (int nxt = 0; nxt < R; nxt++) {
                if (mask >> nxt & 1) continue;
                long long w = d[r[last]][r[nxt]];
                if (w == INF) continue;
                long long v = dp[mask][last] + w;
                int nm = mask | (1 << nxt);
                if (v < dp[nm][nxt]) dp[nm][nxt] = v;
            }
        }
    }
    long long ans = INF;
    for (int i = 0; i < R; i++) ans = min(ans, dp[(1 << R) - 1][i]);
    printf("%lld\n", ans);
    return 0;
}
