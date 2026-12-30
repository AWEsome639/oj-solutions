#include <algorithm>
#include <cstdio>
typedef long long ll;
ll g(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    ll L, R;
    if (scanf("%lld %lld", &L, &R) != 2) return 0;
    ll ans = 0;
    for (int i = 0; i <= 10; i++)
        for (int j = 0; j <= 10; j++) {
            ll x = L + i, y = R - j;
            if (x < y && g(x, y) == 1) { ll d = y - x; if (d > ans) ans = d; }
        }
    if (ans == 0) ans = 1;
    printf("%lld\n", ans);
    return 0;
}
