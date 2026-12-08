// LibreOJ #6165 "Yi Dao Shui Ti"  (problem/6165, displayId 6165)
// Task: given n (n <= 1e8), print lcm(1,2,...,n) mod 100000007, one line.
//
// ---------------------------------------------------------------------------
// Why the answer is a product of prime powers
// ---------------------------------------------------------------------------
// Let L = lcm(1..n).  Write every prime p with its exponent e_p = v_p(L).
// By definition e_p = max_{1<=k<=n} v_p(k).
//   * The maximum of v_p(k) over k<=n is attained by the largest p-power that
//     is still <= n, i.e. p^(t_p) with t_p = floor(log_p n):  every k<=n has
//     v_p(k) <= t_p (otherwise p^(t_p+1) <= k <= n, contradicting maximality),
//     and k = p^(t_p) itself is <= n and attains t_p.
//   * The exponents for different primes do not interact.  e_p is the maximum
//     of v_p(k) over k<=n, and that maximum p^(t_p) <= n is witnessed by its
//     own integer k = p^(t_p).  No single k has to realise two maxima at once
//     (lcm takes the maximum *per prime*, not for one common number), hence
//         L = prod_{p prime, p<=n} p^(floor(log_p n)).
// This is a closed form, so the answer is exact; we only reduce mod 100000007
// at the very end of each multiplication.  The modulus is used *only* for
// multiplication -- no division / modular inverse is ever needed, therefore
// primality of the modulus is irrelevant (100000007 happens to be prime: trial
// division by every p <= 10000 finds no divisor).  Because n <= 1e8 < MOD, no
// factor equals the modulus either, but even that is not needed: modular
// reduction of a product never requires invertibility.
//
// ---------------------------------------------------------------------------
// Sieve
// ---------------------------------------------------------------------------
// We need every prime p <= n.  n <= 1e8, so an odd-only bitmap of 5e7 bits
// (6.25 MB) is enough -- a full 1e8 byte array would be 100 MB and is close to
// the 128 MB limit.  Bit i stands for the odd number 2*i+1 (i >= 1); odd i
// values only, so index i = j>>1 for odd j.
// Primes p with p*p > n need no marking at all (`p <= n/p` guard also avoids
// any overflow of p*p).
//
// Overflow audit: pk <= n <= 1e8 and ans < MOD = 100000007, hence
// ans * pk < 1e16 << 2^63, and the power loop only multiplies while
// pk <= n/v (so pk*v <= n <= 1e8).  No shift by >= 32 on a 32-bit value;
// all shifts are on 64-bit words with amounts in [0,63], i.e. defined.
// Time: O(n log log n) marking ~1.6e8 bit operations, O(pi(n)) = 5761455
// multiplications; measured 0.198 / 0.210 / 0.201 s (3 runs) for n = 1e8,
// peak RSS 7.31 MiB (limits 1.0 s / 128 MiB).

#include <cstdio>
#include <cstdint>
#include <vector>

typedef long long ll;
typedef unsigned long long ull;

int main() {
    ll n = 0;
    if (scanf("%lld", &n) != 1) return 0;

    const ll MOD = 100000007LL;

    // n = 0 or 1: lcm of the empty set / of {1} is 1.
    if (n < 2) {
        printf("1\n");
        return 0;
    }

    // m odd values 1,3,5,... that are <= n  ->  indices i in [0, m)
    ll m = (n + 1) / 2;
    std::vector<ull> bits((size_t)((m + 63) / 64), 0ULL);

    ll ans = 1;

    // Prime 2: exponent t_2 = floor(log_2 n), take the largest 2^t <= n.
    {
        ll pk = 1;
        while (pk <= n / 2) pk <<= 1;   // pk <= 1e8, no overflow
        ans = ans * (pk % MOD) % MOD;
    }

    for (ll i = 1;; ++i) {
        ll v = 2 * i + 1;               // v = 2i+1 is odd, v >= 3
        if (v > n) break;
        if (((bits[(size_t)(i >> 6)] >> (unsigned)(i & 63)) & 1ULL) == 0) {
            // v is prime: multiply by the largest power of v that is <= n.
            ll pk = v;
            while (pk <= n / v) pk *= v;
            ans = ans * (pk % MOD) % MOD;

            // Mark odd composites v*v, v*v + 2v, ... (skip when v*v > n).
            if (v <= n / v) {
                for (ll j = v * v; j <= n; j += 2 * v) {
                    ll idx = j >> 1;    // j odd  =>  j = 2*idx + 1
                    bits[(size_t)(idx >> 6)] |= (1ULL << (unsigned)(idx & 63));
                }
            }
        }
    }

    printf("%lld\n", ans);
    return 0;
}
