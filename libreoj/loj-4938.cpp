#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<long long> p(n);
    for (int i = 0; i < n; i++) scanf("%lld", &p[i]);
    sort(p.begin(), p.end(), greater<long long>());
    int disc = 100 - q;
    vector<long long> dp(n + 1, LLONG_MAX);
    dp[n] = 0;
    for (int i = n - 1; i >= 0; i--) {
        dp[i] = min(dp[i], p[i] * disc / 100 + dp[i + 1]);
        if (i + 1 < n) dp[i] = min(dp[i], (p[i] + p[i + 1]) * disc / 100 + dp[i + 2]);
        if (i + 2 < n) dp[i] = min(dp[i], p[i] + p[i + 1] + dp[i + 3]);
    }
    printf("%lld\n", dp[0]);
    return 0;
}
// Time: O(n log n), Memory: O(n)
