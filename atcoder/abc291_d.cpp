#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    int N;
    scanf("%d", &N);
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) {
        scanf("%lld %lld", &A[i], &B[i]);
    }

    // dp[i][0] = number of ways for first i+1 cards with card i face up (A_i)
    // dp[i][1] = number of ways for first i+1 cards with card i face down (B_i)
    vector<vector<long long>> dp(N, vector<long long>(2, 0));
    dp[0][0] = 1;
    dp[0][1] = 1;

    for (int i = 1; i < N; i++) {
        // card i face up (A_i)
        if (A[i] != A[i-1]) dp[i][0] = (dp[i][0] + dp[i-1][0]) % MOD;
        if (A[i] != B[i-1]) dp[i][0] = (dp[i][0] + dp[i-1][1]) % MOD;
        // card i face down (B_i)
        if (B[i] != A[i-1]) dp[i][1] = (dp[i][1] + dp[i-1][0]) % MOD;
        if (B[i] != B[i-1]) dp[i][1] = (dp[i][1] + dp[i-1][1]) % MOD;
    }

    long long ans = (dp[N-1][0] + dp[N-1][1]) % MOD;
    printf("%lld\n", ans);
    return 0;
}
