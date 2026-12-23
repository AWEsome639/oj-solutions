#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        long long Hx, Hy, Kx, Ky;
        scanf("%lld %lld %lld %lld", &Hx, &Hy, &Kx, &Ky);
        long double dx = (long double)Hx + (long double)Kx;
        long double dy = (long double)Hy + (long double)Ky;
        long double ans = sqrtl(dx * dx + dy * dy);
        printf("Case %d: %.6Lf\n", tc, ans);
    }
    return 0;
}
