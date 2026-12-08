// P1569 Generic Cow Protests：把序列分成最多段，每段和 >= 0
// dp[i] = 前 i 个数的最大段数；dp[i] = max(dp[j]+1) 当且仅当 prefix[i] >= prefix[j]
#include <cstdio>
#include <algorithm>
using namespace std;
static long long pre[1005];
static int dp[1005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    pre[0] = 0;
    for (int i = 1; i <= n; ++i) { long long a; scanf("%lld", &a); pre[i] = pre[i-1] + a; }
    const int NEG = -1000000000;
    for (int i = 1; i <= n; ++i) dp[i] = NEG;
    dp[0] = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < i; ++j)
            if (dp[j] >= 0 && pre[i] >= pre[j]) dp[i] = max(dp[i], dp[j] + 1);
    if (dp[n] < 0) printf("Impossible\n");
    else printf("%d\n", dp[n]);
    return 0;
}
