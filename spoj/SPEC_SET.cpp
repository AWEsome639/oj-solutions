#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long n, k;
        scanf("%lld %lld", &n, &k);
        if (k == 1) { puts("0"); continue; }
        long long ans = 0;
        long long p = 1;
        long long kk = k * k;
        while (p <= n) {
            long long pk = p * k;
            ans += n / p - n / pk;
            if (p > n / kk) break;
            p *= kk;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
