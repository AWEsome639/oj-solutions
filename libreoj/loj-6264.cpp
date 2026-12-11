#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
static pair<long long, long long> fib(long long n) {
    if (n == 0) return make_pair(0LL, 1LL);
    pair<long long, long long> p = fib(n >> 1);
    long long a = p.first, b = p.second;
    long long c = a * ((2 * b % MOD - a + MOD) % MOD) % MOD;
    long long d = (a * a % MOD + b * b % MOD) % MOD;
    if (n & 1) return make_pair(d, (c + d) % MOD);
    return make_pair(c, d);
}
int main() {
    long long n;
    if (!(cin >> n)) return 0;
    pair<long long, long long> r = fib(n);
    cout << r.first * r.second % MOD << "\n";
    return 0;
}
