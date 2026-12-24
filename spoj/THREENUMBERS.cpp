#include <bits/stdc++.h>
using namespace std;
static inline long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    char buf[32];
    while (T--) {
        long long a, b, n;
        scanf("%lld %lld %lld", &a, &b, &n);
        long long g = gcdll(a, b);
        long long ab = a / g * b;
        long long lo = 1, hi = min(a, b) * n, ans = hi;
        while (lo <= hi) {
            long long mid = lo + (hi - lo) / 2;
            long long cnt = mid / a + mid / b - mid / ab;
            if (cnt >= n) { ans = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
