#include <bits/stdc++.h>
using namespace std;

static const int MOD = 100003;

long long power_mod(long long base, long long exp)
{
    long long res = 1 % MOD;
    base %= MOD;
    while (exp > 0)
    {
        if (exp & 1LL) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int main()
{
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;

    vector<int> lamp(n + 2, 0);
    for (int i = 1; i <= n; ++i) scanf("%d", &lamp[i]);

    /* Pressing switch i flips exactly the lamps whose index divides i.
       Scanning i from n down to 1, switch i is the last remaining one that
       can still flip lamp i (all larger switches are already fixed), so a lit
       lamp i forces us to press i.  Thus the cheapest set of switches is
       unique; let need be its size. */
    int need = 0;
    for (int i = n; i >= 1; --i)
    {
        if (lamp[i] == 0) continue;
        ++need;
        for (int d = 1; d * d <= i; ++d)
        {
            if (i % d != 0) continue;
            lamp[d] ^= 1;
            if (d != i / d) lamp[i / d] ^= 1;
        }
    }

    /* f[i] = expected random presses needed to bring the minimal count from
       i down to i-1.  One random press is useful (count i-1) with
       probability i/n and useless (count i+1) otherwise:
       f[i] = 1 + (n-i)/n * (f[i+1] + f[i])  =>  f[i] = (n + (n-i)*f[i+1]) / i */
    vector<long long> f(n + 2, 0);
    for (int i = n; i >= 1; --i)
    {
        long long t = (n + (long long)(n - i) * f[i + 1]) % MOD;
        f[i] = t * power_mod(i, MOD - 2) % MOD;
    }

    long long ans;
    if (need <= k)
    {
        ans = need % MOD;
    }
    else
    {
        ans = k % MOD;
        for (int i = k + 1; i <= need; ++i) ans = (ans + f[i]) % MOD;
    }

    /* The answer is the expectation multiplied by n! */
    for (int i = 2; i <= n; ++i) ans = ans * i % MOD;

    printf("%lld\n", ans % MOD);
    return 0;
}
