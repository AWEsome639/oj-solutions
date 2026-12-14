/*
 * Hydro 7426 / luogu#P3396 "Hash Collision"
 * ------------------------------------------------------------------
 * Sequence a[1..n].  Operations:
 *   A x y : sum of a[i] over 1 <= i <= n with i mod x == y   (1 <= x < n)
 *   C x y : a[x] = y
 * Constraints: n, m <= 150000, 1 <= a[i] <= 1000.
 *
 * DERIVATION (sqrt decomposition / threshold)
 *   A direct query for modulus x touches ceil(n/x) positions.
 *   - For small x this is too slow, so we keep a table
 *       tbl[x][r] = sum of a[i] with i mod x == r
 *     for every x <= T.  Then a small-modulus query is O(1), and an
 *     update costs O(T) (it changes exactly one residue class per x).
 *   - For x > T a query is done directly: n/x < n/T.
 *   Cost model:  build O(n*T)  +  updates O(m*T)  +  queries O(m*n/T).
 *   With n queries/updates in the worst case this is
 *       n*T + m*T + m*n/T.
 *   For n = m it is minimised at T = sqrt(n), giving O((n+m)*sqrt(n)).
 *   Here T = floor(sqrt(n)); for n = 150000, T = 387, so a direct
 *   query scans at most 150000/388 = 386 positions.
 *
 *   The table is built residue-class by residue-class with a stride
 *   loop (no modulo in the hot build loop).  An update needs one
 *   modulo per x <= T.  All arithmetic fits in signed 32-bit:
 *   max total sum = 150000 * 1000 = 1.5e8.
 *
 * ASCII only, C++14, scanf/printf, iterative (no recursion).
 */
#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;

static const int MAXN = 150000 + 5;
static const int MAXT = 405;          /* floor(sqrt(150000)) = 387 */

static int a[MAXN];
static int tbl[MAXT][MAXT];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    int T = (int)sqrt((double)n);
    if (T < 1) T = 1;
    if (T > MAXT - 1) T = MAXT - 1;

    /* tbl[x][r] for 1 <= x <= T, 0 <= r < x.
       For r == 0 the first valid 1-based index is x, not 0. */
    for (int x = 1; x <= T; ++x) {
        for (int r = 0; r < x; ++r) {
            int s = 0;
            int start = (r == 0) ? x : r;
            for (int i = start; i <= n; i += x) s += a[i];
            tbl[x][r] = s;
        }
    }

    for (int k = 0; k < m; ++k) {
        char cmd;
        int x, y;
        scanf(" %c %d %d", &cmd, &x, &y);
        if (cmd == 'C') {
            int delta = y - a[x];
            a[x] = y;
            /* Every small modulus has exactly one affected bucket. */
            for (int p = 1; p <= T; ++p) tbl[p][x % p] += delta;
        } else {
            int ans;
            if (x <= T) {
                ans = tbl[x][y];
            } else {
                ans = 0;
                /* i mod x == y with 1 <= i <= n; y == 0 starts at x. */
                int start = (y == 0) ? x : y;
                for (int i = start; i <= n; i += x) ans += a[i];
            }
            printf("%d\n", ans);
        }
    }
    return 0;
}
