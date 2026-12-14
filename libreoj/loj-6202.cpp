#include <bits/stdc++.h>
using namespace std;

static __int128 primeSum(long long n) {
    if (n < 2) return 0;
    long long r = (long long)sqrt((long double)n);
    while ((r + 1) * (r + 1) <= n) ++r;
    while (r * r > n) --r;

    vector<char> comp(r + 1, 0);
    vector<int> primes;
    for (long long i = 2; i <= r; ++i) {
        if (!comp[i]) {
            primes.push_back((int)i);
            for (long long j = i * i; j <= r; j += i) comp[j] = 1;
        }
    }

    vector<__int128> small(r + 1, 0), large(r + 1, 0);
    for (long long i = 1; i <= r; ++i)
        small[i] = (__int128)i * (i + 1) / 2 - 1;
    for (long long i = 1; i <= r; ++i) {
        long long v = n / i;
        large[i] = (__int128)v * (v + 1) / 2 - 1;
    }

    for (int p : primes) {
        if (1LL * p * p > n) break;
        __int128 sp = small[p - 1];
        long long lim = n / (1LL * p * p);
        if (lim > r) lim = r;
        for (long long i = 1; i <= lim; ++i) {
            long long v = n / i;
            long long x = v / p;
            __int128 gx = (x <= r) ? small[x] : large[n / x];
            large[i] -= (__int128)p * (gx - sp);
        }
        long long p2 = 1LL * p * p;
        if (p2 <= r) {
            for (long long v = r; v >= p2; --v)
                small[v] -= (__int128)p * (small[v / p] - sp);
        }
    }
    return large[1];
}

int main() {
    long long L, R;
    scanf("%lld %lld", &L, &R);
    __int128 ans = primeSum(R) - primeSum(L - 1);
    if (ans < 0) ans = 0;
    if (ans == 0) { printf("0\n"); return 0; }
    string out;
    while (ans > 0) { out.push_back((char)('0' + (int)(ans % 10))); ans /= 10; }
    reverse(out.begin(), out.end());
    printf("%s\n", out.c_str());
    return 0;
}
