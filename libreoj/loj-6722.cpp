#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static vector<ll> a;
ll calc(ll K, ll n) {
    ll t = n + K;
    a.assign(n + 1, 0);
    for (ll i = 1; i <= n && t; i++) {
        ll p = (t - 1) % (i + 1);
        a[i] = i - p;
        t -= (t + i) / (i + 1);
    }
    return t;
}
int main() {
    ll K;
    if (scanf("%lld", &K) != 1) return 0;
    const double PI = acos(-1.0);
    double val = (PI + sqrt(PI * PI + 4.0 * (double)K * PI)) / 2.0;
    ll N = (ll)llround(val);
    ll found = -1;
    int ord[] = {-2, -1, 0, 1, -3, 2, -4, 3, 4};
    for (int oi = 0; oi < 9 && found == -1; oi++) {
        ll n = N + ord[oi];
        if (n < 1) continue;
        ll t = calc(K, n);
        if (t == 0 && a[n] != 0) found = n;
    }
    if (found == -1) {
        for (ll d = -20; d <= 20 && found == -1; d++) {
            ll n = N + d;
            if (n < 1) continue;
            ll t = calc(K, n);
            if (t == 0 && a[n] != 0) found = n;
        }
    }
    if (found == -1) { puts("Daydream!"); return 0; }
    calc(K, found);
    printf("%lld\n", found);
    for (ll i = 1; i <= found; i++) {
        if (i > 1) putchar(' ');
        printf("%lld", a[i]);
    }
    putchar('\n');
    return 0;
}
