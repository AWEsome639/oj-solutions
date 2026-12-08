#include <cstdio>

int main() {
    int s[4];
    for (int i = 0; i < 4; ++i) if (scanf("%d", &s[i]) != 1) return 0;
    long long total = 0;
    for (int t = 0; t < 4; ++t) {
        int a[25], sum = 0;
        for (int i = 0; i < s[t]; ++i) {
            if (scanf("%d", &a[i]) != 1) return 0;
            sum += a[i];
        }
        // is x achievable as the sum of one of the two halves?
        static bool dp[1305];
        for (int x = 0; x <= sum; ++x) dp[x] = false;
        dp[0] = true;
        for (int i = 0; i < s[t]; ++i)
            for (int x = sum; x >= a[i]; --x)
                if (dp[x - a[i]]) dp[x] = true;
        int best = sum;
        for (int x = 0; x <= sum; ++x)
            if (dp[x]) {
                int cur = x > sum - x ? x : sum - x;
                if (cur < best) best = cur;
            }
        total += best;
    }
    printf("%lld\n", total);
    return 0;
}
