#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, Sa, Sb, Sc, Sd, A1, Mod;
    if (scanf("%lld %lld %lld %lld %lld %lld %lld", &n, &Sa, &Sb, &Sc, &Sd, &A1, &Mod) != 7)
        return 0;

    auto F = [&](long long x) -> long long {
        x %= Mod;
        long long x2 = x * x % Mod;
        long long x3 = x2 * x % Mod;
        long long r = (Sa % Mod) * x3 % Mod;
        r = (r + (Sb % Mod) * x2) % Mod;
        r = (r + (Sc % Mod) * x) % Mod;
        r = (r + Sd % Mod) % Mod;
        return r;
    };

    long long ans = 0;
    long long pmax = -1;
    long long prev2 = 0, prev1 = A1 % Mod;

    for (long long i = 1; i <= n; ++i) {
        long long a;
        if (i == 1) {
            a = prev1;
        } else {
            a = (F(prev1) + F(prev2)) % Mod;
            prev2 = prev1;
            prev1 = a;
        }
        if (a > pmax) pmax = a;
        long long need = (pmax - a + 1) / 2;   /* ceil((max prefix - a)/2) */
        if (need > ans) ans = need;
        long long need2 = 1 - a;               /* keep B_i >= 1 */
        if (need2 > ans) ans = need2;
    }

    printf("%lld\n", ans);
    return 0;
}
