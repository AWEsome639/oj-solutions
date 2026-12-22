#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll power(ll x, ll n) {
    ll res = 1;
    while (n > 0) {
        if (n & 1)
            res *= x;
        x *= x;
        n >>= 1;
    }
    return res;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        ll x, n;
        scanf("%lld %lld", &x, &n);
        if (n >= 0) {
            printf("%lld\n", power(x, n));
        } else {
            ll p = power(x, -n);
            double result;
            if (p == 0) result = 0.000000;
            else result = 1.0 / p;
            printf("%.6f\n", result);
        }
    }
    return 0;
}