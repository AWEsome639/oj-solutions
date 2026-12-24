#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        ll total = 0, cur = 0, best = 0;
        for (int i = 0; i < n; ++i) {
            ll x; scanf("%lld", &x);
            total += x;
            cur += x;
            if (cur < 0) cur = 0;
            if (cur > best) best = cur;
        }
        printf("%lld\n", 2 * best - total);
    }
    return 0;
}
