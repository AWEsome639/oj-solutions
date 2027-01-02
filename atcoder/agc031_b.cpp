#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> c(N);
    for (int i = 0; i < N; i++) scanf("%d", &c[i]);
    vector<int> B;
    for (int i = 0; i < N; i++) {
        if (i == 0 || c[i] != c[i - 1]) B.push_back(c[i]);
    }
    int M = (int)B.size();
    vector<long long> dp(M + 1, 0);
    vector<int> last(200005, -1);
    dp[0] = 1;
    for (int i = 1; i <= M; i++) {
        int col = B[i - 1];
        long long v = dp[i - 1];
        if (last[col] != -1 && last[col] <= i - 1) {
            v += dp[last[col]];
        }
        dp[i] = v % MOD;
        last[col] = i;
    }
    printf("%lld\n", dp[M] % MOD);
    return 0;
}
