#include <bits/stdc++.h>
using namespace std;

static const long long INF = (long long)4e18;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<int> eu(M), ev(M);
    vector<long long> et(M);
    vector<vector<long long>> d(N + 1, vector<long long>(N + 1, INF));
    for (int i = 1; i <= N; i++) d[i][i] = 0;
    for (int i = 0; i < M; i++) {
        int u, v; long long t;
        scanf("%d %d %lld", &u, &v, &t);
        eu[i] = u; ev[i] = v; et[i] = t;
        if (t < d[u][v]) { d[u][v] = t; d[v][u] = t; }
    }
    for (int k = 1; k <= N; k++) {
        for (int i = 1; i <= N; i++) {
            long long dik = d[i][k];
            if (dik >= INF) continue;
            for (int j = 1; j <= N; j++) {
                long long nd = dik + d[k][j];
                if (nd < d[i][j]) d[i][j] = nd;
            }
        }
    }
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int K;
        scanf("%d", &K);
        vector<int> br(K);
        for (int i = 0; i < K; i++) { scanf("%d", &br[i]); br[i]--; }
        int S = 2 * K;
        vector<int> ep(S);
        for (int i = 0; i < K; i++) { ep[2 * i] = eu[br[i]]; ep[2 * i + 1] = ev[br[i]]; }
        int full = (1 << K) - 1;
        vector<vector<long long>> dp(1 << K, vector<long long>(S, INF));
        for (int j = 0; j < S; j++) dp[0][j] = d[1][ep[j]];
        long long best = INF;
        for (int mask = 0; mask <= full; mask++) {
            for (int j = 0; j < S; j++) {
                long long cur = dp[mask][j];
                if (cur >= INF) continue;
                if (mask == full) {
                    long long tot = cur + d[ep[j]][N];
                    if (tot < best) best = tot;
                    continue;
                }
                for (int i = 0; i < K; i++) {
                    if (mask >> i & 1) continue;
                    long long base = cur + et[br[i]];
                    long long c1 = base + d[ep[j]][ep[2 * i + 1]];
                    long long c2 = base + d[ep[j]][ep[2 * i]];
                    int nm = mask | (1 << i);
                    if (c1 < dp[nm][2 * i]) dp[nm][2 * i] = c1;
                    if (c2 < dp[nm][2 * i + 1]) dp[nm][2 * i + 1] = c2;
                }
            }
        }
        printf("%lld\n", best);
    }
    return 0;
}
