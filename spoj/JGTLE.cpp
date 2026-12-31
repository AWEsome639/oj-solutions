#include <cstdio>
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        long long a, b, c;
        if (scanf("%lld %lld %lld", &a, &b, &c) != 3) break;
        long long sb = b * (b + 1) / 2;
        long long sc = c * (c + 1) / 2;
        printf("Case %d: %lld\n", tc, a * sb * sc);
    }
    return 0;
}
