#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, K, P; scanf("%d %d %d", &N, &K, &P);
    vector<long long> C(N); vector<vector<int>> A(N, vector<int>(K));
    for (int i = 0; i < N; i++) { scanf("%lld", &C[i]); for (int j = 0; j < K; j++) scanf("%d", &A[i][j]); }
    vector<long long> pw(K + 1); pw[0] = 1;
    for (int j = 0; j < K; j++) pw[j + 1] = pw[j] * (P + 1);
    int S = (int)pw[K];
    const long long INF = LLONG_MAX / 4;
    vector<long long> dp(S, INF), ndp(S, INF);
    dp[0] = 0;
    for (int i = 0; i < N; i++) {
        ndp = dp;
        for (int s = 0; s < S; s++) {
            if (dp[s] >= INF) continue;
            int ns = s; int t = s;
            for (int j = 0; j < K; j++) {
                int d = t % (P + 1); t /= (P + 1);
                int nd = min(P, d + A[i][j]);
                ns += (nd - d) * (int)pw[j];
            }
            long long cand = dp[s] + C[i];
            if (cand < ndp[ns]) ndp[ns] = cand;
        }
        dp.swap(ndp);
    }
    long long ans = dp[S - 1];
    printf("%lld\n", ans >= INF ? -1LL : ans);
    return 0;
}
