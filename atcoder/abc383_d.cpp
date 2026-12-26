#include <bits/stdc++.h>
using namespace std;

int main() {
    long long N;
    cin >> N;

    // A number has exactly 9 divisors iff it is of the form p^8 or p^2 * q^2
    // where p, q are distinct primes.

    // Count numbers of the form p^8 <= N
    long long ans = 0;
    {
        // p^8 <= N => p <= N^(1/8)
        // N <= 4e12, so N^(1/8) <= (4e12)^(1/8) ~ 21.5
        // just iterate small primes
        for (long long p = 2; ; p++) {
            // check p is prime
            bool prime = true;
            for (long long d = 2; d * d <= p; d++) {
                if (p % d == 0) { prime = false; break; }
            }
            if (!prime) continue;
            // compute p^8
            long long val = 1;
            bool overflow = false;
            for (int i = 0; i < 8; i++) {
                if (val > N / p) { overflow = true; break; }
                val *= p;
            }
            if (overflow) break;
            if (val <= N) ans++;
            else break;
        }
    }

    // Count numbers of the form p^2 * q^2 <= N with p < q primes
    // Equivalent to (p*q)^2 <= N => p*q <= sqrt(N)
    {
        long long limit = (long long)sqrt((long double)N);
        // adjust limit
        while ((limit + 1) * (limit + 1) <= N) limit++;
        while (limit * limit > N) limit--;

        // generate all primes up to limit
        vector<long long> primes;
        if (limit >= 2) {
            vector<bool> is_prime(limit + 1, true);
            is_prime[0] = is_prime[1] = false;
            for (long long i = 2; i <= limit; i++) {
                if (is_prime[i]) {
                    primes.push_back(i);
                    for (long long j = i * i; j <= limit; j += i) {
                        is_prime[j] = false;
                    }
                }
            }
        }

        // count pairs p < q with p*q <= limit
        int sz = (int)primes.size();
        for (int i = 0; i < sz; i++) {
            long long p = primes[i];
            if (p > limit / p) break; // p*p > limit, no q > p can satisfy
            // find largest j > i with primes[j] <= limit / p
            long long maxq = limit / p;
            // binary search for upper bound of maxq in primes
            int lo = i + 1, hi = sz;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (primes[mid] <= maxq) lo = mid + 1;
                else hi = mid;
            }
            // primes[i+1 .. lo-1] are valid q
            ans += (lo - 1 - i);
        }
    }

    cout << ans << endl;
    return 0;
}
