// LOJ 10245 「一本通 6.7 练习 2」巧克力棒 (BZOJ 1299)
// 先手必胜 <=> 整串巧克力棒中存在非空子集异或和为 0.
// 输出反着来: 先手胜输出 NO, 先手败输出 YES.
// N<=14 -> 枚举 2^N-1 个子集, 每轮 O(2^N * N)
#include <cstdio>

int main() {
    for (int round = 0; round < 10; ++round) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        static long long L[16];
        for (int i = 0; i < n; ++i) scanf("%lld", &L[i]);
        bool zero = false;
        for (int mask = 1; mask < (1 << n) && !zero; ++mask) {
            long long x = 0;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) x ^= L[i];
            if (x == 0) zero = true;
        }
        puts(zero ? "NO" : "YES");
    }
    return 0;
}
