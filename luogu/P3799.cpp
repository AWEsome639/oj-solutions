#include <cstdio>

const int MOD = 1000000007;
int cnt[5005];

static inline long long pairC2(long long x) {
    return x < 2 ? 0 : x * (x - 1) / 2 % MOD;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int mx = 0;
    for (int i = 0; i < n; ++i) {
        int a;
        if (scanf("%d", &a) != 1) return 0;
        ++cnt[a];
        if (a > mx) mx = a;
    }
    long long ans = 0;
    // two sides of the equilateral triangle are single sticks of length i,
    // the third side is made of two sticks j + k == i
    for (int i = 2; i <= mx; ++i) {
        if (cnt[i] < 2) continue;
        long long base = pairC2(cnt[i]);
        long long ways = 0;
        for (int j = 1; j <= i / 2; ++j) {
            int k = i - j;
            if (k > mx) continue;
            if (j == k) ways = (ways + pairC2(cnt[j])) % MOD;
            else ways = (ways + (long long)cnt[j] * cnt[k]) % MOD;
        }
        ans = (ans + base * ways) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
