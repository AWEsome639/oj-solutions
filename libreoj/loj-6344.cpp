#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

lll sub_f(lll a, lll b, lll c, lll n) {
    if (n <= 0) return 0;
    return n * (n - 1) / 2 * (a / c)
         + n * (b / c)
         + sub_f(c, (a * n + b) % c, a % c, (a % c * n + b % c) / c);
}
lll f(lll a, lll b, lll c, lll n) {
    if (c < 0) { c = -c; a = -a; b = -b; return f(a, b, c, n); }
    if (a < 0) { a = -a; return f(a, b - a * (n - 1), c, n); }
    if (b < 0) { b = -b; lll k = b / c + (b % c != 0); return f(a, k * c - b, c, n) - k * n; }
    return sub_f(a, b, c, n);
}

ll solve(ll n) {
    ll ans = 0;
    for (ll l = 1; l <= n; ) {
        ll q = n / l;
        ll r = n / q;
        ll L = r - l + 1;
        for (int b = 0; b <= 40; ++b) {
            lll M = (lll)1 << b;
            lll s = f(-q, n - q * l, M, L);
            if ((ll)(s & 1)) ans ^= (1LL << b);
        }
        l = r + 1;
    }
    return ans;
}

int main() {
    ll n;
    scanf("%lld", &n);
    printf("%lld\n", solve(n));
    return 0;
}
