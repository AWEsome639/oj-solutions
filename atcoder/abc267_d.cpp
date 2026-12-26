#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<long long> A(N);
    for (int i = 0; i < N; i++) scanf("%lld", &A[i]);

    // dp[j] = max value of sum_{k=1}^{j} k * B_k considering processed prefix
    // Initialize to -inf except dp[0] = 0
    const long long NEG = -4e18;
    vector<long long> dp(M + 1, NEG);
    dp[0] = 0;

    for (int i = 0; i < N; i++) {
        // Process j from M down to 1 to avoid using A[i] twice
        for (int j = M; j >= 1; j--) {
            if (dp[j - 1] != NEG) {
                long long cand = dp[j - 1] + (long long)j * A[i];
                if (cand > dp[j]) dp[j] = cand;
            }
        }
    }

    printf("%lld\n", dp[M]);
    return 0;
}
