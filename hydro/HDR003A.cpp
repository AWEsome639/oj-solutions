#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long a, b, c, d;
        scanf("%lld %lld %lld %lld", &a, &b, &c, &d);
        long long dx = a > c ? a - c : c - a;
        long long dy = b > d ? b - d : d - b;
        long long M = max(dx, dy), m = min(dx, dy);
        long long diff = M - m;
        long long ans;
        if (M == 0) ans = 0;
        else if (diff <= 1) ans = M + m;
        else if ((diff & 1) == 0) ans = 2 * M;
        else ans = 2 * M - 1;
        printf("%lld\n", ans);
    }
    return 0;
}
