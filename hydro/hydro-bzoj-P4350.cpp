#include <bits/stdc++.h>
using namespace std;
/*
 * bzoj-P4350  (bracket sequences, count mod 998244353)
 *
 * A valid bracket sequence with n pairs <-> an ordered forest of n nodes,
 * where node labels are the preorder (= order of opening brackets).
 * match_i = index (1-based) of the right bracket matched with the i-th left
 * bracket; right brackets appear in position order, so match_i < match_j means
 * node i closes before node j, i.e. postorder(i) < postorder(j).
 *
 * f[l][r] = number of forests (sequence of sibling subtrees) on preorder
 *           labels l..r, satisfying every constraint between labels in [l,r].
 * A subtree rooted at l covering exactly [l,k] is legal iff no constraint
 * (l,b) with l < b <= k exists (node l closes last inside its own block),
 * hence t[l][k] = f[l+1][k] when limn[l] > k, else 0.
 * Splitting [l,r] into first subtree [l,k] and the rest [k+1,r] is forbidden
 * when some constraint (a,b) has a in [k+1,r] and b in [l,k]: then the whole
 * right block closes after the left block.
 *
 * f[l][r] = sum_{k=l..min(r,limn[l]-1)} [Fmn[k][l] > r] * f[l+1][k]*f[k+1][r]
 * answer  = f[1][n]
 */
static const int MOD = 998244353;
static const int MAXN = 305;
int n, m;
static bool con[MAXN][MAXN];   // con[a][b]: match_a < match_b is required
static int limn[MAXN];         // limn[a] = min{ b > a : con[a][b] }, else n+1
static int gm[MAXN][MAXN];     // gm[b][k] = min{ a : con[a][b], a > k }
static int Fmn[MAXN][MAXN];    // Fmn[k][l] = min{ a : con[a][b], l<=b<=k, a>k }
static int f[MAXN][MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        if (scanf("%d %d", &n, &m) != 2) break;
        memset(con, 0, sizeof(con[0]) * (size_t)(n + 2));
        for (int i = 0; i < m; i++) {
            int a, b;
            scanf("%d %d", &a, &b);
            if (a >= 1 && a <= n && b >= 1 && b <= n) con[a][b] = true;
        }
        // limn[a] = min b > a with con[a][b]; a self-loop con[a][a] makes the
        // whole test unsolvable (limn[a] = a kills every subtree at a).
        int selfbad = 0;
        for (int a = 1; a <= n; a++) {
            int best = n + 1;
            for (int b = a + 1; b <= n; b++)
                if (con[a][b] && b < best) best = b;
            if (con[a][a]) selfbad = a;
            limn[a] = selfbad == a ? a : best;
        }
        // gm[b][k] = min{ a > k : con[a][b] }
        for (int b = 1; b <= n; b++) {
            int cur = n + 1;
            for (int k = n; k >= 0; k--) {
                if (k + 1 <= n && con[k + 1][b] && k + 1 < cur) cur = k + 1;
                gm[b][k] = cur;
            }
        }
        // Fmn[k][l] = min over b in [l,k] of gm[b][k]
        for (int k = 1; k <= n; k++) {
            int cur = n + 1;
            for (int l = k; l >= 1; l--) {
                if (gm[l][k] < cur) cur = gm[l][k];
                Fmn[k][l] = cur;
            }
        }
        // base: empty forest on l..l-1 has exactly one arrangement
        for (int x = 1; x <= n + 1; x++) f[x][x - 1] = 1;
        for (int len = 1; len <= n; len++) {
            for (int l = 1; l + len - 1 <= n; l++) {
                int r = l + len - 1;
                int kmax = limn[l] - 1 < r ? limn[l] - 1 : r;
                long long s = 0;   // <= 300 * (MOD-1) ~ 3e11, fits long long
                for (int k = l; k <= kmax; k++) {
                    if (Fmn[k][l] <= r) continue;  // right block points back
                    s += (long long)f[l + 1][k] * f[k + 1][r] % MOD;
                }
                f[l][r] = (int)(s % MOD);
            }
        }
        printf("%d\n", f[1][n]);
    }
    return 0;
}
