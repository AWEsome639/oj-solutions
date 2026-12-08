// LOJ 6342 "Jump" -- expected number of seconds until the man reaches square n.
//
// Model.  Let E_i be the expected remaining time from square i.  E_n = 0.
// From i < n a move picks uniformly one of the n-i+1 targets i, i+1, ..., n:
//     E_i = 1 + (E_i + E_{i+1} + ... + E_n) / (n-i+1).                  (1)
//
// Solve (1).  Let S_i = E_i + ... + E_n.  Multiplying (1) by n-i+1:
//     (n-i+1) E_i = (n-i+1) + S_i = (n-i+1) + E_i + S_{i+1}
//  => (n-i) E_i = (n-i+1) + S_{i+1}.                                   (2)
// Applying (2) at i+1 (valid for i+1 <= n-1) gives
//     (n-i-1) E_{i+1} = (n-i) + S_{i+2}.
// Since S_{i+1} = E_{i+1} + S_{i+2} = (n-i) E_{i+1} - (n-i), plugging
// this into (2) yields
//     (n-i) E_i = (n-i+1) + (n-i) E_{i+1} - (n-i) = 1 + (n-i) E_{i+1},
// i.e.
//     E_i = E_{i+1} + 1/(n-i)          for i = 1 .. n-2.                (3)
//
// Base.  (1) at i = n-1:  E_{n-1} = 1 + (E_{n-1} + 0)/2  =>  E_{n-1} = 2.
// Therefore, for n >= 2,
//     E_1 = E_{n-1} + sum_{i=1}^{n-2} 1/(n-i)
//         = 2 + (1/2 + 1/3 + ... + 1/(n-1)) = 1 + H_{n-1}.
// n = 1 is the only degenerate case: the man already stands on square n, so
// the answer is 0 (not 1 + H_0 = 1).
//
// So the answer is  (1 + H_{n-1}) mod 1e9+7  for n >= 2, and 0 for n = 1.
// All n <= 1e7 < 1e9+7, so every 1/k is invertible modulo the prime.
//
// Complexity: O(n) time, O(n) 32-bit words (40 MB at n = 1e7; the memory
// limit is 64 MiB).  The inverse table uses the standard recurrence
//     inv[k] = -(MOD/k) * inv[MOD mod k]  (mod MOD),  1 < k < MOD,
// which only looks up indices smaller than k, hence one small array.
//
// Verified: samples (n=1 -> 0, n=10000000 -> 406018741), exact rational
// cross-checks by Gaussian elimination for small n, independent closed-form
// recomputation of H_{n-1}, exhaustive n = 1..2000, mutation tests,
// ASan+UBSan at n = 1e7.  See work/easy/loj6342_verify.md.

#include <cstdio>

static const long long MOD = 1000000007LL;
static const int MAXN = 10000000;            // n <= 1e7, need inv[1..n-1]
static int inv[MAXN + 5];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    if (n == 1) {                            // already at square n
        printf("0\n");
        return 0;
    }

    int m = n - 1;                           // need H_m = 1 + 1/2 + ... + 1/m
    inv[1] = 1;
    long long h = 1;                         // H_1 = 1
    for (int k = 2; k <= m; ++k) {
        inv[k] = (int)(MOD - (MOD / k) * inv[MOD % k] % MOD);
        h += inv[k];
        if (h >= MOD) h -= MOD;
    }

    long long ans = h + 1;                   // E_1 = 1 + H_{n-1}
    if (ans >= MOD) ans -= MOD;
    printf("%lld\n", ans);
    return 0;
}
