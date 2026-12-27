#include <bits/stdc++.h>
// Road leveling problem
// Greedy: answer = sum of max(0, d[i] - d[i-1]), d[0]=0

int main() {
    int n;
    std::scanf("%d", &n);
    std::vector<int> d(n + 1, 0); // d[0]=0
    for (int i = 1; i <= n; ++i) {
        std::scanf("%d", &d[i]);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (d[i] > d[i - 1]) {
            ans += d[i] - d[i - 1];
        }
    }
    std::printf("%lld\n", ans);
    return 0;
}
