#include <bits/stdc++.h>
using namespace std;

static vector<int> primes;
static bool comp[1000001];

void sieve() {
    for (int i = 2; i <= 1000000; ++i) {
        if (!comp[i]) primes.push_back(i);
        for (size_t j = 0; j < primes.size(); ++j) {
            long long v = 1LL * i * primes[j];
            if (v > 1000000) break;
            comp[v] = true;
            if (i % primes[j] == 0) break;
        }
    }
}

static long long icbrt(long long x) {
    if (x <= 1) return x;
    long long lo = 1, hi = 1000000;
    while (lo < hi) {
        long long mid = (lo + hi + 1) / 2;
        __int128 c = (__int128)mid * mid * mid;
        if (c <= x) lo = mid; else hi = mid - 1;
    }
    return lo;
}

int main() {
    sieve();
    int n;
    scanf("%d", &n);
    while (n--) {
        long long x;
        scanf("%lld", &x);
        long long rem = x, ans = 1;
        for (size_t i = 0; i < primes.size(); ++i) {
            long long p = primes[i];
            if (p * p * p > rem) break;
            if (rem % p == 0) {
                int e = 0;
                while (rem % p == 0) { rem /= p; ++e; }
                int k = e / 3;
                for (int t = 0; t < k; ++t) ans *= p;
            }
        }
        long long y = icbrt(rem);
        __int128 c = (__int128)y * y * y;
        if (c == rem) ans *= y;
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(n * pi(x^(1/3)) + n * log 1e6), Memory: O(1e6)
