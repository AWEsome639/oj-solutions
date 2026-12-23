#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) {
        long long c, s, d;
        scanf("%lld %lld %lld", &c, &s, &d);
        long long ans;
        if (s == 0) {
            if (c == 0) ans = 0;
            else ans = (d == 0) ? (c + 1) : c;
        } else {
            ans = c + s / 2 + 1;
        }
        printf("Scenario #%d: %lld\n", i, ans);
    }
    return 0;
}
