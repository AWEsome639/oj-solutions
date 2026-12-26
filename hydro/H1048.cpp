#include <bits/stdc++.h>
using namespace std;

int main() {
    unsigned long long n;
    if (scanf("%llu", &n) != 1) return 0;
    unsigned long long K = (unsigned long long)sqrt((long double)n);
    while ((K + 1) * (K + 1) <= n) K++;
    while (K * K > n) K--;
    vector<uint32_t> phi((size_t)K + 1, 0);
    vector<int> primes;
    primes.reserve((size_t)(K / 10 + 100));
    phi[1] = 1;
    unsigned long long ans = n; // k=1 term
    for (unsigned long long i = 2; i <= K; i++) {
        if (phi[i] == 0) {
            phi[i] = (uint32_t)(i - 1);
            primes.push_back((int)i);
        }
        uint32_t pi = phi[i];
        ans += 2ULL * (unsigned long long)pi * (n / (i * i));
        for (size_t j = 0; j < primes.size(); j++) {
            unsigned long long p = (unsigned long long)primes[j];
            unsigned long long v = i * p;
            if (v > K) break;
            if (i % p == 0) {
                phi[v] = pi * (uint32_t)p;
                break;
            } else {
                phi[v] = pi * (uint32_t)(p - 1);
            }
        }
    }
    printf("%llu\n", ans);
    return 0;
}
