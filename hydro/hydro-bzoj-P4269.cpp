// bzoj#P4269 Goodbye Xor (ZaiJian Xor)
// Given n non-negative ints, any value obtainable as the xor of a chosen
// multiset (choosing a value twice cancels) is a subset xor.  Print the
// maximum subset xor and the strict second maximum.
//
// Build a xor linear basis: basis[p] != 0 has its highest set bit at p.
// Then reduce it so that every basis vector has a zero in every pivot column
// below it (process pivots in increasing order, clear pivot p from all higher
// vectors).  After that reduction the reachable values are exactly the xors
// of subsets of the basis and the ordering of values is the lexicographic
// order of their pivot bits, hence:
//   max    = basis[p_1] xor basis[p_2] xor ... (all basis vectors)
//   second = max xor basis[pmin], pmin = lowest pivot in use
// because any other value below max differs from max first at some pivot
// >= pmin, while max xor basis[pmin] differs only at pmin.
#include <cstdio>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static long long basis[63];
    for (int i = 0; i < n; i++) {
        long long x;
        if (scanf("%lld", &x) != 1) return 0;
        for (int p = 62; p >= 0; p--) {
            if (((x >> p) & 1LL) == 0) continue;
            if (basis[p] == 0) { basis[p] = x; break; }
            x ^= basis[p];
        }
    }
    // make the basis diagonal: clear pivot p from every vector above it
    for (int p = 0; p <= 62; p++) {
        if (basis[p] == 0) continue;
        for (int q = p + 1; q <= 62; q++) {
            if ((basis[q] >> p) & 1LL) basis[q] ^= basis[p];
        }
    }
    long long mx = 0;
    for (int p = 0; p <= 62; p++) mx ^= basis[p];
    int low = -1;
    for (int p = 0; p <= 62; p++) {
        if (basis[p] != 0) { low = p; break; }
    }
    long long second = (low >= 0) ? (mx ^ basis[low]) : 0;
    // trailing space kept on purpose: statement sample output is "6 5 \n"
    printf("%lld %lld \n", mx, second);
    return 0;
}
