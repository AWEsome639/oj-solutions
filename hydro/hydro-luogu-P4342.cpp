// Hydro problem: luogu#P4342 [IOI 1998] Polygon
// URL: https://hk3.hydro.ac/p/luogu-P4342
//
// ---------------------------------------------------------------------------
// MODEL
// The input gives n groups; group i is (operator of edge i, value of vertex i).
// Per the statement, edge i joins vertex i-1 and vertex i (vertex 0 == vertex n),
// so edge i is the edge sitting "before" vertex i in the cyclic order
//     v1 -e2- v2 -e3- ... -en- vn -e1- v1 .
// (The official sample confirms this reading: with the opposite reading the
//  answer to the sample would be 7 / {4}, not 33 / {1 2}.)
//
// Removing edge k leaves a *linear* chain
//     v[k], v[k+1], ..., v[k+n-1]   (indices mod n)
// whose consecutive operators are edge k+1, k+2, ..., k+n-1.
// Every merge order of that chain is a binary bracketing of the chain, so the
// best score after removing edge k is an interval-DP value on the chain.
//
// ---------------------------------------------------------------------------
// DP
// Because values may be negative and an operator may be '*', the maximum of an
// interval is NOT built from the maximum of its parts alone: a very negative
// subinterval times a very negative subinterval can be the best choice.
// Therefore keep both extremes:
//     mx[i][j] = max achievable value of chain segment i..j
//     mn[i][j] = min achievable value of chain segment i..j
// Combine at split k (last merge uses the operator between k and k+1):
//     '+': mx = mxL+mxR,      mn = mnL+mnR          (monotone, no cross terms)
//     '*': mx = max of the four products mxL*mxR, mxL*mnR, mnL*mxR, mnL*mnR
//          mn = min of the same four products
// Base: mx[i][i] = mn[i][i] = val[i].
// Answer for edge k: mx[k][k+n-1]; take the maximum over k = 1..n and print
// every k attaining it, in increasing order.
//
// The chain is duplicated (2n vertices) so that every rotation is one interval,
// giving O(n^3) time and O(n^2) memory for n <= 50.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAXN = 55;
const long long BIG = 1000000000000000000LL;

int n;
long long val[2 * MAXN + 4];
char opOf[2 * MAXN + 4];              // operator on the edge right after position i
long long mx[2 * MAXN + 4][2 * MAXN + 4];
long long mn[2 * MAXN + 4][2 * MAXN + 4];

int main() {
    if (scanf("%d", &n) != 1) return 0;

    static long long v[MAXN + 2];
    static char op[MAXN + 2];         // op[i] = operator of edge i
    char tok[16];
    for (int i = 1; i <= n; i++) {
        if (scanf("%15s", tok) != 1) return 0;
        op[i] = tok[0];
        if (scanf("%lld", &v[i]) != 1) return 0;
    }

    int m = 2 * n;
    // Duplicate the polygon: val[i] = v[((i-1) mod n) + 1].
    for (int i = 1; i <= m; i++) val[i] = v[((i - 1) % n) + 1];
    // Edge between val[i] and val[i+1] is edge ((i mod n) + 1):
    //   i = 1  -> edge 2, ..., i = n-1 -> edge n, i = n -> edge 1.
    for (int i = 1; i < m; i++) opOf[i] = op[(i % n) + 1];

    for (int i = 1; i <= m; i++) { mx[i][i] = val[i]; mn[i][i] = val[i]; }

    for (int len = 2; len <= n; len++) {
        for (int i = 1; i + len - 1 <= m; i++) {
            int j = i + len - 1;
            long long best = -BIG, worst = BIG;
            for (int k = i; k < j; k++) {
                long long hi, lo;
                if (opOf[k] == 't') {           // '+' : monotone
                    hi = mx[i][k] + mx[k + 1][j];
                    lo = mn[i][k] + mn[k + 1][j];
                } else {                        // '*' : four cross products
                    long long a = mx[i][k] * mx[k + 1][j];
                    long long b = mx[i][k] * mn[k + 1][j];
                    long long c = mn[i][k] * mx[k + 1][j];
                    long long d = mn[i][k] * mn[k + 1][j];
                    hi = max(max(a, b), max(c, d));
                    lo = min(min(a, b), min(c, d));
                }
                if (hi > best) best = hi;
                if (lo < worst) worst = lo;
            }
            mx[i][j] = best;
            mn[i][j] = worst;
        }
    }

    long long ans = -BIG;
    for (int k = 1; k <= n; k++)
        if (mx[k][k + n - 1] > ans) ans = mx[k][k + n - 1];

    printf("%lld\n", ans);
    int printed = 0;
    for (int k = 1; k <= n; k++) {
        if (mx[k][k + n - 1] == ans) {
            if (printed) printf(" ");
            printf("%d", k);
            printed++;
        }
    }
    printf("\n");
    return 0;
}
