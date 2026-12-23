#include <bits/stdc++.h>
using namespace std;
static long long gcdll(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }
static long long divisors(long long x) {
    long long tau = 1;
    int e = 0;
    while ((x & 1LL) == 0) { x >>= 1; ++e; }
    if (e) tau *= (e + 1);
    for (long long p = 3; p * p <= x; p += 2) {
        if (x % p == 0) {
            e = 0;
            while (x % p == 0) { x /= p; ++e; }
            tau *= (e + 1);
        }
    }
    if (x > 1) tau *= 2;
    return tau;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N, R;
        scanf("%lld %lld", &N, &R);
        long long tau = divisors(R - 1);
        long long p = N - tau, q = N;
        long long g = gcdll(p, q);
        printf("%lld/%lld\n", p / g, q / g);
    }
    return 0;
}
