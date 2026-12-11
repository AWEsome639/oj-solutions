#include <cstdio>

typedef long long i64;
typedef __int128 i128;
static const i64 MOD = 1000000007LL;

static i128 floor_sum(i128 n, i128 m, i128 a, i128 b) {
    i128 ans = 0;
    for (;;) {
        if (a >= m) {
            ans += (n - 1) * n * (a / m) / 2;
            a %= m;
        }
        if (b >= m) {
            ans += n * (b / m);
            b %= m;
        }
        i128 ymax = a * n + b;
        if (ymax < m) break;
        n = ymax / m;
        b = ymax % m;
        i128 t = m; m = a; a = t;
    }
    return ans;
}

int main() {
    i64 n, a, c;
    scanf("%lld%lld%lld", &n, &a, &c);
    i128 s = floor_sum((i128)n + 1, c, a, 0);
    i64 ans = (i64)(s % MOD);
    printf("%lld\n", ans);
    return 0;
}
