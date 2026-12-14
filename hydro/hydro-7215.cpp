/* HNOI2007 Split Game  (Hydro pid 7215 / luogu P3185)
 *
 * Game: n bottles 0..n-1, bottle i holds p[i] beans.
 * A move picks i<j<=k with p[i]>0, removes one bean from i
 * and adds one bean to each of j and k (j may equal k).
 * Player unable to move loses.  Need: win/lose, lexicographically
 * smallest winning first move (i,j,k), and number of winning moves.
 *
 * Model: every single bean is an independent token game G_i.
 * A token at i can be replaced by two tokens at j,k (i<j<=k),
 * so G_i's options are exactly G_j + G_k, therefore
 *      sg[i] = mex{ sg[j] xor sg[k] : i < j <= k < n }.
 * The whole position is the disjoint sum of p[i] copies of G_i, so
 *      total = xor over i of (p[i] odd ? sg[i] : 0).
 * (Xoring the same value p[i] times keeps it only when p[i] is odd.)
 *
 * A first move (i,j,k) wins iff it leaves total xor 0:
 *      total xor sg[i] xor sg[j] xor sg[k] == 0.
 * When j == k two beans are added to the same bottle, which changes
 * the parity by 0, and indeed sg[j] xor sg[k] == 0 there, so the
 * same formula covers it.
 *
 * Scanning i,j,k in increasing order yields the lexicographically
 * smallest winning triple; the same loops count all winning triples.
 * sg[i] is a mex of at most C(n,2) <= 210 values, so it is small.
 */
#include <cstdio>
#include <cstring>

int p[32];
int sg[32];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        for (int i = 0; i < n; ++i) scanf("%d", &p[i]);

        /* sg[n-1] = mex(empty) = 0; walk leftwards because every
         * option of i uses only positions strictly to its right. */
        for (int i = n - 1; i >= 0; --i) {
            bool seen[512];
            memset(seen, 0, sizeof(seen));
            for (int j = i + 1; j < n; ++j)
                for (int k = j; k < n; ++k)
                    seen[sg[j] ^ sg[k]] = true;
            int g = 0;
            while (g < 512 && seen[g]) ++g;
            sg[i] = g;
        }

        int total = 0;
        for (int i = 0; i < n; ++i)
            if (p[i] & 1) total ^= sg[i];

        if (total == 0) {
            printf("-1 -1 -1\n0\n");
            continue;
        }

        int bi = -1, bj = -1, bk = -1;
        long long cnt = 0;
        for (int i = 0; i < n; ++i) {
            if (p[i] == 0) continue;
            for (int j = i + 1; j < n; ++j) {
                for (int k = j; k < n; ++k) {
                    if ((total ^ sg[i] ^ sg[j] ^ sg[k]) == 0) {
                        if (bi < 0) { bi = i; bj = j; bk = k; }
                        ++cnt;
                    }
                }
            }
        }
        if (bi < 0) { /* cannot happen: a non-zero xor always has a move */
            printf("-1 -1 -1\n0\n");
        } else {
            printf("%d %d %d\n%lld\n", bi, bj, bk, cnt);
        }
    }
    return 0;
}
