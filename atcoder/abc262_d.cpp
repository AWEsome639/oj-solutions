#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    int N;
    scanf("%d", &N);
    vector<long long> a(N);
    for (int i = 0; i < N; i++) {
        scanf("%lld", &a[i]);
    }

    // dp[k][s] = number of ways to choose k elements with sum s
    // s can be up to N * 1e9, too large. Instead, we use the fact that
    // we only care about sum % k == 0. But k varies.
    // Alternative: since N <= 100, we can use meet-in-the-middle or
    // a different approach: for each subset size k, count subsets of size k
    // whose sum is divisible by k.
    //
    // Key insight: sum of subset of size k must be divisible by k.
    // We can use DP over elements with state (count, sum_mod_LCM) but LCM is huge.
    //
    // Better approach: use generating functions with modulus.
    // For each k from 1 to N, we want number of subsets of size k with sum % k == 0.
    //
    // We can do DP: dp[i][j][r] = number of ways using first i elements,
    // choosing j of them, with sum % k == r. But k varies, so we'd need to
    // run this for each k separately. N=100, k up to 100, sum up to 1e11.
    // For each k, DP is O(N * N * k) = O(N^2 * k) = 100*100*100 = 1e6 per k,
    // total 1e8, which is acceptable.
    //
    // Actually, for each k, we do DP: dp[j][r] = number of ways to choose j elements
    // with sum % k == r. Initialize dp[0][0] = 1.
    // For each element a[i], update: new_dp[j+1][(r + a[i]) % k] += dp[j][r].
    // Then answer += dp[k][0].
    //
    // Complexity: sum over k=1..N of O(N * N * k) = O(N^3 * N) = O(N^4) = 1e8.
    // Wait, for each k, the DP is O(N * N * k) because for each element,
    // for each j from 0 to N, for each r from 0 to k-1. So O(N * N * k) per k.
    // Total: sum_{k=1}^{N} N^2 * k = N^2 * N*(N+1)/2 = O(N^4) = 100^4 = 1e8.
    // This should be acceptable in C++.
    //
    // But we can optimize: for each k, we only need j up to k (since we only care about j=k).
    // Actually, we need to compute dp[k][0], so we need to track j up to k.
    // So for each k, DP is O(N * k * k) = O(N * k^2).
    // Total: sum_{k=1}^{N} N * k^2 = N * N*(N+1)*(2N+1)/6 = O(N^4) still.
    // For N=100, N^4 = 1e8, acceptable.
    //
    // Let's implement this.

    long long ans = 0;
    for (int k = 1; k <= N; k++) {
        // dp[j][r] = number of ways to choose j elements with sum % k == r
        vector<vector<long long>> dp(k + 1, vector<long long>(k, 0));
        dp[0][0] = 1;
        for (int i = 0; i < N; i++) {
            long long mod_val = a[i] % k;
            if (mod_val < 0) mod_val += k;
            // Update backwards to avoid using the same element twice
            for (int j = k - 1; j >= 0; j--) {
                for (int r = 0; r < k; r++) {
                    if (dp[j][r] == 0) continue;
                    int new_r = (r + mod_val) % k;
                    dp[j + 1][new_r] = (dp[j + 1][new_r] + dp[j][r]) % MOD;
                }
            }
        }
        ans = (ans + dp[k][0]) % MOD;
    }

    printf("%lld\n", ans);
    return 0;
}
