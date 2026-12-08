/*
 * LOJ #2111  "JLOI2015 / War Deployment"
 * ------------------------------------------------------------------
 * Restated problem.
 *   Citizens form a perfect binary tree with n levels (root = 1 at
 *   level 0, leaves = 2^(n-1) .. 2^n-1).  Person i owns children 2i
 *   and 2i+1.  Every person chooses one of two jobs: WAR or FARM.
 *   A leaf (commoner) contributes to every one of its ancestors that
 *   chose the same job: if the leaf is WAR and the ancestor is WAR
 *   the contribution is w[leaf][ancestor], if both are FARM it is
 *   f[leaf][ancestor].  A pair with different jobs contributes 0.
 *   At most m leaves may be WAR.  Maximise the total contribution.
 *
 * Input.
 *   n m
 *   2^(n-1) lines, each with n-1 integers: the WAR values of leaf
 *      2^(n-1)-1+i for its ancestors, CLOSEST ancestor first
 *      (i.e. w[i][0] is the parent, w[i][n-2] the root).
 *   2^(n-1) lines with the FARM values f[i][j], same order.
 *   Limits: 2 <= n <= 10, 0 <= m <= 2^(n-1), 0 <= w,f <= 2000.
 *   Checker: lines, case sensitive.  Time 1000 ms, memory 256 MiB.
 *
 * --------------------------------------------------------------
 * Why the DP below is exact (proof).
 * --------------------------------------------------------------
 * Let A(leaf) be the bit string of the jobs of its ancestors ordered
 * from the parent upwards: bit j = 1 means the ancestor at distance
 * j+1 is WAR.  For a fixed state of every noble, the leaves are
 * independent, so the total is the sum over leaves of
 *
 *   gain(leaf, A, job) =  job == WAR  ?  sum_{j: A_j=1} w[leaf][j]
 *                                    :  sum_{j: A_j=0} f[leaf][j].
 *
 * Define f[u][mask][k] for a node u at depth d (root depth 0):
 *   mask (d bits) = jobs of the d ancestors of u, bit j = ancestor at
 *                   distance j+1 (bit 0 = parent of u),
 *   k             = number of WAR leaves in the subtree of u,
 *   value         = maximum total contribution produced by the leaves
 *                   of u's subtree, under those ancestor jobs.
 * This is the exact maximum, not a bound: only the leaves of u's
 * subtree are affected by u's subtree and by mask, and disjoint
 * subtrees add up.
 *
 * Base d = n-1 (u is a leaf): k is 0 (FARM) or 1 (WAR) and the value
 * is directly gain(u, mask, job) computed above.
 *
 * Step (internal u, d <= n-2): the subtree of u contains L = 2^(n-1-d)
 * leaves.  First fix u's own job s.  Then BOTH children of u see the
 * ancestor mask (mask << 1) | s: the shift pushes the existing
 * ancestors one level farther and bit 0 becomes u itself, exactly the
 * input order (parent first, then upwards).  For that child mask the
 * two child subtrees are independent, so for every split
 * k = k1 + k2 (k1 WAR leaves on the left, k2 on the right) the best
 * value is left[k1] + right[k2].  Taking the maximum over s gives
 * f[u][mask][k]; this is correct because u has exactly one job and
 * the two choices are exhausted.
 *
 * Answer: max over 0 <= k <= m of f[root][empty mask][k] -- the
 * constraint says "at most m", hence the maximum over all k <= m.
 *
 * Bits: masks at depth d have exactly d bits, so every reachable mask
 * is < 2^d and the shift never overflows.  No 32-bit shift by 32 or
 * more is performed (n <= 10).
 *
 * Complexity.  For one (node, mask) pair at depth d there are 2 job
 * choices of the node and each merge is O(L^2) with L=2^(n-1-d).
 * There are 2^d nodes * 2^d masks = 4^d pairs at that depth, so the
 * work per depth is 4^d * 2 * 4^(n-1-d) = 2 * 4^(n-1), and over the
 * n-1 internal depths:
 *   (n-1) * 2 * 4^(n-1) ~ 9 * 524288 = 4.7M int additions (n=10),
 * plus O(2^(n-1) * 2^(n-1) * n) for the leaf tables = 512*512*9 ~
 * 2.4M.  Memory: the flat dp array stores
 *   sum_d 2^d * 2^d * (2^(n-1-d)+1) < 9*10^5 ints < 4 MiB.
 *
 * Answer bound: at most 2^(n-1)*(n-1)*2000 <= 512*9*2000 = 9,216,000,
 * so signed 32-bit int is safe; -1e9 is used as "impossible".
 */
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

static const int NEG = -1000000000;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    const int leafCnt = 1 << (n - 1);   /* 2^(n-1) leaves            */
    const int ancCnt  = n - 1;          /* ancestors per leaf        */

    /* W[i][j], F[i][j]: leaf index i=0..leafCnt-1 (node 2^(n-1)+i),
       ancestor j = distance j+1 (j=0 parent, j=n-2 root).          */
    static int W[512][10], F[512][10];
    for (int i = 0; i < leafCnt; ++i)
        for (int j = 0; j < ancCnt; ++j)
            if (scanf("%d", &W[i][j]) != 1) return 0;
    for (int i = 0; i < leafCnt; ++i)
        for (int j = 0; j < ancCnt; ++j)
            if (scanf("%d", &F[i][j]) != 1) return 0;

    /* Flat dp storage.  Node u at depth d owns a block of
       (2^d masks) * (2^(n-1-d)+1 values of k) ints.  Blocks of one
       depth are consecutive, ordered by the node number.            */
    int base[11];
    int total = 0;
    for (int d = 0; d <= n - 1; ++d) {
        base[d] = total;
        int masks = 1 << d;
        int sz    = (1 << (n - 1 - d)) + 1;
        total += masks * sz * masks;
    }
    vector<int> dp(total, NEG);

    /* ---- leaves, depth n-1: fill both job choices ----------------- */
    {
        int d = ancCnt;
        int masks = 1 << d;
        for (int i = 0; i < leafCnt; ++i) {
            int off = base[d] + i * (masks * 2);
            for (int mask = 0; mask < masks; ++mask) {
                int warGain = 0, farmGain = 0;
                for (int j = 0; j < ancCnt; ++j) {
                    if ((mask >> j) & 1) warGain  += W[i][j];
                    else                 farmGain += F[i][j];
                }
                dp[off + mask * 2 + 0] = farmGain; /* leaf is FARM */
                dp[off + mask * 2 + 1] = warGain;  /* leaf is WAR  */
            }
        }
    }

    /* ---- internal nodes, depths n-2 .. 0 -------------------------- */
    for (int d = n - 2; d >= 0; --d) {
        int numNodes = 1 << d;
        int masks    = 1 << d;
        int Lsub     = 1 << (n - 1 - d);   /* leaves in this subtree   */
        int half     = Lsub >> 1;          /* leaves per child         */
        int childMasks = masks << 1;
        int childSz    = half + 1;

        for (int idx = 0; idx < numNodes; ++idx) {
            int off = base[d] + idx * (masks * (Lsub + 1));
            int childOff0 = base[d + 1] + (2 * idx)     * (childMasks * childSz);
            int childOff1 = base[d + 1] + (2 * idx + 1) * (childMasks * childSz);

            for (int mask = 0; mask < masks; ++mask) {
                int *out = &dp[off + mask * (Lsub + 1)];
                for (int k = 0; k <= Lsub; ++k) out[k] = NEG;

                for (int s = 0; s < 2; ++s) {        /* u's own job  */
                    int c = (mask << 1) | s;         /* child mask   */
                    const int *a = &dp[childOff0 + c * childSz];
                    const int *b = &dp[childOff1 + c * childSz];
                    for (int k1 = 0; k1 <= half; ++k1) {
                        if (a[k1] == NEG) continue;
                        for (int k2 = 0; k2 <= half; ++k2) {
                            if (b[k2] == NEG) continue;
                            int v = a[k1] + b[k2];
                            if (v > out[k1 + k2]) out[k1 + k2] = v;
                        }
                    }
                }
            }
        }
    }

    int ans = NEG;
    const int *root = &dp[base[0]];
    for (int k = 0; k <= leafCnt && k <= m; ++k)
        if (root[k] > ans) ans = root[k];
    printf("%d\n", ans);
    return 0;
}
