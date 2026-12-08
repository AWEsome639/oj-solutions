// LOJ #3819 / API id 42100  "SDOI2012 Longge's problem"
// Task: given n (1 <= n < 2^32), output sum_{i=1..n} gcd(i, n).
//
// Derivation (also serves as the correctness proof):
//   Group the i by the value of gcd(i, n).  For every divisor d of n the set
//   { i : 1 <= i <= n, gcd(i, n) = d } has exactly phi(n/d) elements: write
//   i = d*j, then gcd(j, n/d) = 1 and 1 <= j <= n/d.  Hence
//       answer = sum_{d | n} d * phi(n / d).
//   No double counting: the groups are disjoint and cover 1..n.
//   For n = 1 the only divisor is d = 1, phi(1) = 1, answer = 1 (matches the
//   empty product convention).  Sanity check n = 6: divisors 1,2,3,6 give
//   1*phi(6) + 2*phi(3) + 3*phi(2) + 6*phi(1) = 2+4+3+6 = 15.
//
// Implementation:
//   * factor n by trial division.  Since n < 2^32, after removing all factors
//     p with p*p <= x the remaining x is 1 or prime (a composite remainder
//     would have a factor <= sqrt(x) < 2^16 that was already removed).
//   * enumerate all divisors of n from the prime factorization.
//   * for every divisor d compute phi(n/d) directly from the distinct prime
//     factors of n: phi(m) = m * prod_{p | m} (p-1)/p, tested with m % p == 0.
//
// Complexity: O(sqrt(n) + tau(n) * omega(n)) time, O(tau(n) + omega(n)) memory.
// For n < 2^32: at most ~2^16 = 65536 trial divisions; tau(n) <= 1536 and
// omega(n) <= 10, so the second part is negligible.
//
// Overflow: every partial product is <= n < 2^32, and the answer is bounded by
// n * tau(n) < 2^32 * 1536 < 2^45, so signed 64-bit integers are sufficient.
// The trial-division bound uses long long for p*p to avoid 32-bit overflow.
#include <cstdio>
#include <vector>

typedef long long ll;

int main() {
    ll n;
    if (scanf("%lld", &n) != 1) return 0;

    // Distinct prime factors of n.
    std::vector<ll> primes;
    {
        ll x = n;
        for (ll p = 2; p * p <= x; ++p) {
            if (x % p == 0) {
                primes.push_back(p);
                while (x % p == 0) x /= p;
            }
        }
        if (x > 1) primes.push_back(x);
    }

    // All divisors of n.
    std::vector<ll> divisors;
    divisors.push_back(1);
    for (size_t i = 0; i < primes.size(); ++i) {
        ll p = primes[i];
        int exponent = 0;
        for (ll t = n; t % p == 0; t /= p) ++exponent;
        size_t base = divisors.size();
        ll power = 1;
        for (int k = 1; k <= exponent; ++k) {
            power *= p;
            for (size_t j = 0; j < base; ++j) divisors.push_back(divisors[j] * power);
        }
    }

    ll answer = 0;
    for (size_t i = 0; i < divisors.size(); ++i) {
        ll d = divisors[i];
        ll m = n / d;            // partner divisor, m divides n
        ll phi = m;
        for (size_t j = 0; j < primes.size(); ++j) {
            ll p = primes[j];
            if (m % p == 0) phi = phi / p * (p - 1);
        }
        answer += d * phi;
    }

    printf("%lld\n", answer);
    return 0;
}
