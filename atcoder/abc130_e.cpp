#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 1;
    vector<long long> S(N), T(M);
    for (int i = 0; i < N; i++) scanf("%lld", &S[i]);
    for (int i = 0; i < M; i++) scanf("%lld", &T[i]);
    vector<vector<long long> > dp(N + 1, vector<long long>(M + 1, 1));
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            long long v = dp[i - 1][j] + dp[i][j - 1] - dp[i - 1][j - 1];
            if (S[i - 1] == T[j - 1]) v += dp[i - 1][j - 1];
            v %= MOD;
            if (v < 0) v += MOD;
            dp[i][j] = v;
        }
    }
    printf("%lld\n", dp[N][M] % MOD);
    return 0;
}
