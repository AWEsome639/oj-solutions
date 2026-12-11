// BZOJ 2560 / Luogu P5933 "Chuan Zhu Zi" -- count connected graphs.
//
// n labelled beads.  For every pair (i,j), i != j, we may either put no rope
// at all, or pick one of c[i][j] ropes of different colours.  Count the
// choices that make the whole graph connected, modulo 1000000007.  n <= 16.
//
// f[S] = number of all graphs on the vertex set S
//      = product over pairs {i,j} inside S of (c[i][j] + 1)
// g[S] = number of connected graphs on S
//      = f[S] - sum over proper subsets T of S with lowbit(S) in T of
//                g[T] * f[S \ T]
// Every disconnected graph on S is counted exactly once: in the term whose T
// is the connected component that contains the fixed lowest vertex of S.
//
// Complexity: O(n * 2^n + 3^n) time, O(2^n) memory (two int arrays, 32-bit).
#include <cstdio>

static const long long MOD = 1000000007LL;

static long long c[16][16];
static int f[1 << 16];
static int g[1 << 16];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) scanf("%lld", &c[i][j]);

    int full = 1 << n;

    f[0] = 1;
    for (int S = 1; S < full; S++) {
        int low = __builtin_ctz((unsigned)S);
        int rest = S ^ (1 << low);
        long long v = f[rest];
        for (int j = 0; j < n; j++)
            if ((rest >> j) & 1) v = v * ((c[low][j] + 1) % MOD) % MOD;
        f[S] = (int)v;
    }

    for (int S = 1; S < full; S++) {
        int low = S & (-S);
        int rest = S ^ low;
        long long res = f[S];
        if (rest != 0) {
            int sub = (rest - 1) & rest;    // largest proper subset of rest
            for (;;) {
                res -= (long long)g[sub | low] * f[rest ^ sub] % MOD;
                if (res < 0) res += MOD;
                if (sub == 0) break;
                sub = (sub - 1) & rest;
            }
        }
        g[S] = (int)res;
    }

    printf("%d\n", g[full - 1]);
    return 0;
}
