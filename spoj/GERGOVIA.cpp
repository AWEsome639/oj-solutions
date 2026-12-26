#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    while (scanf("%d", &n) == 1 && n != 0) {
        ll s = 0, ans = 0;
        for (int i = 0; i < n; i++) {
            ll a;
            scanf("%lld", &a);
            s += a;
            ans += (s >= 0 ? s : -s);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
