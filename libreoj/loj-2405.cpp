#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll a, b;
    if (scanf("%lld %lld", &a, &b) != 2) return 0;

    ll T = a + b;
    if (T <= 0) { puts("No"); return 0; }

    /* n(n+1)/2 must equal T */
    long double sq = sqrtl((long double)8 * T + 1);
    ll n = (ll)((sq - 1) / 2);
    if (n < 0) n = 0;
    while (n * (n + 1) / 2 < T) ++n;
    while (n > 0 && n * (n + 1) / 2 > T) --n;

    if (n * (n + 1) / 2 != T || n > 100000 || a > T) { puts("No"); return 0; }

    static char take[100005];
    ll rem = a;
    for (ll i = n; i >= 1 && rem > 0; --i) {
        if (rem >= i) { take[i] = 1; rem -= i; }
    }
    if (rem != 0) { puts("No"); return 0; }

    string out;
    out += to_string(n);
    for (ll i = 1; i <= n; ++i)
        if (take[i]) { out += ' '; out += to_string(i); }
    puts(out.c_str());
    return 0;
}
