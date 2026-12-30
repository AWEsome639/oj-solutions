#include <cstdio>

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long p, q, z;
        scanf("%lld %lld %lld", &p, &q, &z);
        int N;
        scanf("%d", &N);
        long long rhs = p * p + q * q - 4 * z;   /* 4*R^2 */
        int cnt = 0;
        for (int i = 0; i < N; i++) {
            long long x, y;
            scanf("%lld %lld", &x, &y);
            long long dx = 2 * x - p, dy = 2 * y - q;
            if (dx * dx + dy * dy <= rhs) cnt++;
        }
        printf("%d\n", cnt);
    }
    return 0;
}
