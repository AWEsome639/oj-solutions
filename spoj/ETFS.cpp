#include <bits/stdc++.h>
using namespace std;

// Segmented sieve for Euler's totient function over [a, b]
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read input
    long long a, b;
    cin >> a >> b;
    long long n = b - a + 1;

    // Sieve primes up to sqrt(b)
    long long sq = sqrt(b) + 1;
    vector<char> is_prime(sq + 1, 1);
    vector<int> primes;
    is_prime[0] = is_prime[1] = 0;
    for (int i = 2; i <= sq; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= sq; j += i)
                is_prime[j] = 0;
        }
    }

    // Initialize val and phi arrays
    vector<long long> val(n), phi(n);
    for (long long i = 0; i < n; ++i) {
        val[i] = a + i;
        phi[i] = a + i;
    }

    // For each prime, process its multiples in [a, b]
    for (int p : primes) {
        // Find the first multiple of p in [a, b]
        long long start = ((a + p - 1) / p) * p;
        if (start < p * 2) start = p * 2; // skip p itself if p >= a
        for (long long m = start; m <= b; m += p) {
            long long idx = m - a;
            if (val[idx] < p) continue;
            phi[idx] = phi[idx] / p * (p - 1);
            while (val[idx] % p == 0)
                val[idx] /= p;
        }
    }

    // For remaining >1 factors
    for (long long i = 0; i < n; ++i) {
        if (val[i] > 1)
            phi[i] = phi[i] / val[i] * (val[i] - 1);
    }

    // Special case: phi(1) = 1
    if (a == 1)
        phi[0] = 1;

    // Output
    for (long long i = 0; i < n; ++i)
        cout << phi[i] << '\n';

    return 0;
}
