// LibreOJ 2544  JXOI2018 Game  (JXOI2018)
//
// Model
// -----
// Offices are numbered l..r, n = r - l + 1.  A permutation p of the offices
// is the checking order.  Checking office i makes every multiple of i that
// is an office number start working.  Hence office x works iff some checked
// office y in [l, r] divides x.  The first moment at which all offices work
// is therefore the position of the last office that cannot be covered by any
// other office.
//
// Call x ESSENTIAL when x has no proper divisor in [l, r].  Then
//
//     t(p) = max{ pos_p(x) : x essential }.
//
// Which offices are essential?
// For x >= 2 the largest proper divisor of x is x / spf(x), where spf(x) is
// the smallest prime factor of x; every proper divisor is at most that.  So
//
//     x >= 2 is essential  <=>  x / spf(x) < l,
//
// and x = 1 is essential by definition because it has no proper divisor.
//
// Counting the sum
// ----------------
// Let m be the number of essential offices.  In a uniform random permutation
// the positions of these m offices form a uniform m-subset of {1..n}.  With
// C(.,.) the binomial coefficient,
//
//     E[max] = sum_{k=m..n} k*C(k-1,m-1) / C(n,m)
//            = m*C(n+1,m+1) / C(n,m)        because k*C(k-1,m-1)=m*C(k,m)
//            = m*(n+1)/(m+1).
//
// Multiplying by the n! permutations,
//
//     answer = n! * m*(n+1)/(m+1) = (n+1)! * m / (m+1),
//
// which is an integer.  MOD = 1e9+7 is prime and m+1 <= 1e7+1 < MOD, so the
// division is done with a modular inverse (Fermat's little theorem).
//
// Complexity: O(r) time (linear sieve + one factorial pass), O(r) memory.

#include <cstdio>
#include <vector>

const long long MOD = 1000000007LL;

static long long powMod(long long b, long long e) {
    long long r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int l = 0, r = 0;
    if (std::scanf("%d %d", &l, &r) != 2) return 0;
    const int n = r - l + 1;

    // Smallest prime factor for every value up to r (linear sieve).
    std::vector<int> spf((size_t)r + 1, 0);
    std::vector<int> primes;
    primes.reserve((size_t)r / 12 + 16);
    for (int i = 2; i <= r; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            primes.push_back(i);
        }
        for (size_t j = 0; j < primes.size(); ++j) {
            const int p = primes[j];
            const long long v = (long long)p * i;
            if (v > (long long)r) break;
            spf[(size_t)v] = p;
            if (p == spf[i]) break;
        }
    }

    long long m = 0;  // number of essential offices
    for (int x = l; x <= r; ++x) {
        if (x == 1) {
            ++m;  // 1 has no proper divisor at all
            continue;
        }
        if ((long long)(x / spf[x]) < (long long)l) ++m;
    }

    long long fact = 1;  // n! mod MOD
    for (int i = 2; i <= n; ++i) fact = fact * (long long)i % MOD;

    long long ans = fact * (m % MOD) % MOD;
    ans = ans * (((long long)n + 1) % MOD) % MOD;
    ans = ans * powMod((m + 1) % MOD, MOD - 2) % MOD;
    std::printf("%lld\n", ans);
    return 0;
}
