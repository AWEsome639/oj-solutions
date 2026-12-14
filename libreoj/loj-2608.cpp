#include <bits/stdc++.h>
using namespace std;

/* After 10^k rounds everybody moved m*10^k steps clockwise, so the answer is
   (x + m * 10^k) mod n. */

long long pw(long long b, long long e, long long mod) {
    long long r = 1 % mod;
    b %= mod;
    while (e > 0) {
        if (e & 1) r = r * b % mod;
        b = b * b % mod;
        e >>= 1;
    }
    return r;
}

int main() {
    long long n, m, k, x;
    if (scanf("%lld %lld %lld %lld", &n, &m, &k, &x) != 1 + 1 + 1 + 1) return 0;
    long long step = m % n * pw(10, k, n) % n;
    printf("%lld\n", (x + step) % n);
    return 0;
}
