#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        if (N & 1) { puts("0"); continue; }
        long long x = 1LL * N * N / 2;
        long long ans = 1;
        for (long long p = 2; p * p <= x; ++p) {
            if (x % p == 0) {
                int c = 0;
                while (x % p == 0) { x /= p; ++c; }
                ans *= (c + 1);
            }
        }
        if (x > 1) ans *= 2;
        printf("%lld\n", ans);
    }
    return 0;
}
