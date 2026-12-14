// Hydro pid 14393 = luogu P10447 "Shortest Hamilton Path" (Chinese title:
// zui duan Hamilton lu jing).  n <= 20, complete undirected graph, a[i][i]=0,
// a[i][j]=a[j][i], and a[i][j] <= 1e7.  Output the minimum weight of a path
// that starts at vertex 0, ends at vertex n-1 and visits every vertex exactly
// once.
//
// Derivation.
// Let the visited set always contain vertex 0, and let S be the set of visited
// vertices among 1..n-1 (so S lives in n-1 bits).  For j in S put
//     dp[S][j] = minimum weight of a path 0 -> ... -> j
//                whose visited set is exactly {0} union S.
// The last but one vertex i of such a path lies in S \ {j}, hence
//     dp[S][j] = min_{i in S\{j}} ( dp[S\{j}][i] + a[i][j] ),
// and the base case is dp[empty][0] = 0 (the path is just vertex 0).
// The answer is dp[full][n-1] with full = all n-1 bits set, because the path
// must end at n-1 and must contain every vertex.
//
// Size: 2^(n-1) * n = 524288 * 20 = 10485760 ints = 40 MiB for n = 20.
// Values: a path uses n-1 <= 19 edges of weight <= 1e7, so every finite
// dp value is <= 1.9e8; 32-bit int holds it and INF = 1e9 is still below
// INT_MAX = 2147483647, so no overflow is possible.
//
// Complexity: O(2^(n-1) * n^2) time, O(2^(n-1) * n) memory.  With n = 20 the
// inner relaxation count is sum_S |S| (n-1-|S|) = about 5.0e7, so a plain
// forward DP is enough for the 1 s limit.  Everything is iterative (no
// recursion), and input is read with scanf only.

#include <cstdio>
#include <cstring>

static const int MAXN = 20;
static const int INF = 1000000000;

static int a[MAXN][MAXN];
static int dp[1 << (MAXN - 1)][MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) scanf("%d", &a[i][j]);

    if (n == 1) {                 // vertex 0 is both start and end
        printf("0\n");
        return 0;
    }

    const int FULL = (1 << (n - 1)) - 1;
    // dp[m][j] with j in 1..n-1 describes visited set {0} union m and last j.
    // Entry dp[0][0] is the only state that uses column 0 (last vertex 0).
    for (int m = 0; m <= FULL; m++)
        for (int j = 0; j < n; j++) dp[m][j] = INF;
    dp[0][0] = 0;

    for (int m = 0; m <= FULL; m++) {
        const int *row = dp[m];
        for (int j = 0; j < n; j++) {
            const int cur = row[j];
            if (cur >= INF) continue;          // unreachable prefix
            if (j == 0 && m != 0) continue;    // vertex 0 is the start only
            const int *aj = a[j];
            for (int k = 1; k < n; k++) {      // k = next vertex to append
                if (m & (1 << (k - 1))) continue;   // already visited
                const int nm = m | (1 << (k - 1));
                const int cand = cur + aj[k];
                if (cand < dp[nm][k]) dp[nm][k] = cand;
            }
        }
    }

    printf("%d\n", dp[FULL][n - 1]);
    return 0;
}
