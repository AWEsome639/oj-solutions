// LOJ 10242 「一本通 6.7 例 2」取石子游戏 2
// 标准 Nim: 每堆可任取, 异或和 != 0 先手必胜, 否则必败
#include <cstdio>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long x = 0, v;
    for (int i = 0; i < n; ++i) {
        if (scanf("%lld", &v) != 1) return 0;
        x ^= v;
    }
    puts(x ? "win" : "lose");
    return 0;
}
