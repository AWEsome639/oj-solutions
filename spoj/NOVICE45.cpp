#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N, K;
        scanf("%d %d", &N, &K);
        vector<int> dp(N + 1, 0);
        dp[0] = 1;
        for (int p = 1; p <= K && p <= N; ++p) {
            for (int s = p; s <= N; ++s) {
                dp[s] += dp[s - p];
                if (dp[s] >= MOD) dp[s] -= MOD;
            }
        }
        printf("%d\n", dp[N]);
    }
    return 0;
}
