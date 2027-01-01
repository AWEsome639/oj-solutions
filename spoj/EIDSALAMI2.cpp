#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;

int main() {
    int T;
    scanf("%d", &T);
    for (int cs = 1; cs <= T; cs++) {
        long long M, N;
        scanf("%lld %lld", &M, &N);
        long long minSum = N * (N + 1) / 2; // 1+2+...+N
        if (M < minSum) { printf("Case %d: 0\n", cs); continue; }
        long long S = M - minSum;
        if (S == 0) { printf("Case %d: 1\n", cs); continue; }

        // dp[k][s]: split s into at most k positive parts.
        // dp[k][s] = dp[k-1][s] + dp[k][s-k]; rolling two arrays.
        int K = (int)min(N, S);
        vector<long long> prev(S + 1, 1), curr(S + 1, 0);
        prev[0] = 1; // k = 1: one part only, 1 way
        for (int k = 2; k <= K; k++) {
            fill(curr.begin(), curr.end(), 0);
            curr[0] = 1;
            for (long long s = 1; s <= S; s++) {
                curr[s] = prev[s];
                if (s >= k) curr[s] = (curr[s] + curr[s - k]) % MOD;
            }
            prev.swap(curr);
        }
        printf("Case %d: %lld\n", cs, prev[S] % MOD);
    }
    return 0;
}
