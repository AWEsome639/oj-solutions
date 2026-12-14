#include <bits/stdc++.h>
using namespace std;

int main() {
    long long d, l, r;
    scanf("%lld %lld %lld", &d, &l, &r);
    long long ans = 0;
    for (long long u = 1; u * u <= d; u++) {
        if (d % u != 0) continue;
        long long v = d / u;
        if (u >= v) continue;
        if (((u + v) & 1LL) != 0) continue;
        long long x = (u + v) / 2;
        long long y = (v - u) / 2;
        __int128 x2 = (__int128)x * x;
        __int128 y2 = (__int128)y * y;
        if (y2 >= l && x2 <= r) ans++;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(sqrt d), Memory: O(1)
