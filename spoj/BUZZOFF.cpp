#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

// returns {F(n), F(n+1)} with F(0)=0, F(1)=1, fast doubling
static pair<long long, long long> fib(long long n) {
    if (n == 0) return make_pair(0LL, 1LL);
    pair<long long, long long> p = fib(n >> 1);
    long long a = p.first;   // F(k)
    long long b = p.second;  // F(k+1)
    long long c = a * ((2 * b - a + MOD) % MOD) % MOD; // F(2k)
    long long d = (a * a % MOD + b * b % MOD) % MOD;    // F(2k+1)
    if (n & 1) return make_pair(d, (c + d) % MOD);
    return make_pair(c, d);
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N;
        scanf("%lld", &N);
        pair<long long, long long> f = fib(N + 3);
        long long ans = (f.first - 2 + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
