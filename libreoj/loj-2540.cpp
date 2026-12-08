/* =====================================================================
 * LOJ 2540  PKUWC2018 "Random Algorithm"   (displayId = API id = 2540)
 * ---------------------------------------------------------------------
 * Task: n <= 20 vertices. A uniformly random permutation p[1..n] is
 * drawn; scanning p left to right we keep S, adding p[i] to S iff
 * S + {p[i]} is still independent. Report the probability that the
 * resulting (always maximal) independent set is a MAXIMUM one, mod
 * 998244353.
 *
 * ---------------------------------------------------------------------
 * STEP 0.  Notation
 * ---------------------------------------------------------------------
 * cn[v] = closed neighbourhood {v} union N(v), stored as a bit mask.
 * For a set of chosen vertices I, the COVERED set is
 *        cov(I) = UNION_{v in I} cn[v] = I union N(I).
 * Alpha = size of a maximum independent set of the whole graph.
 *
 * ---------------------------------------------------------------------
 * STEP 1.  The key observation (why the dynamics is memoryless)
 * ---------------------------------------------------------------------
 * Let S be the covered set at some moment and I the chosen set so far,
 * so S = cov(I).
 *
 *   (a) p[1] is always chosen.  (S is empty when p[1] is queried.)
 *   (b) For a vertex v OUTSIDE S: v is not in I and v has no neighbour
 *       in I (otherwise v would be covered).  Hence at v's turn no
 *       neighbour of v is chosen, so v is CHOSEN.
 *
 * So the only thing the future depends on is S itself: every vertex
 * outside S that is eventually met is chosen, and every vertex inside
 * S is not.  The relative order of the still-unplaced vertices is
 * uniform, therefore
 *
 *        next chosen vertex is uniform among the n - |S| vertices
 *        outside S,  each with probability 1/(n-|S|).
 *
 * When v is chosen the covered set becomes S union cn[v]; the vertices
 * that get covered in between never change it (they are not chosen).
 *
 * ---------------------------------------------------------------------
 * STEP 2.  Why the answer is exactly that probability
 * ---------------------------------------------------------------------
 * Fix a permutation and let v1,...,vk be I in order of appearance, and
 * S_j = cov(v1..vj).  For u outside I let e(u) = smallest j with
 * u in cn[vj] (v1 covers every non-chosen vertex that is met before it,
 * and nothing but v1 is met before v1, so e(u) is well defined).
 * A permutation induces exactly this I iff
 *
 *        v1 < v2 < ... < vk  (positions)  and  pos(u) > pos(v_e(u))
 *        for every u outside I.
 *
 * Those are the only constraints: every vj is automatically chosen
 * (I is independent, so no earlier chosen vertex is adjacent to it),
 * and every u outside I is automatically not chosen.  The resulting
 * poset is a rooted tree: v1 -> v2 -> ... -> vk is a path and each u
 * outside I hangs below v_e(u).  By the hook-length formula for trees
 * the number of permutations of that pattern is
 *
 *        n! / PRODUCT_{v} (subtree size of v).
 *
 * Subtree of vj = {vj,...,vk} + {u outside I : e(u) >= j}.  Because
 * j >= 1 and v1..v_{j-1} are exactly the chosen vertices covered by
 * S_{j-1} (and every other covered vertex is not chosen),
 *
 *        |{u outside I : e(u) >= j}| = (n - |S_{j-1}|) - (k - j + 1),
 *        subtree size of vj = (k-j+1) + (n-|S_{j-1}|) - (k-j+1)
 *                           = n - |S_{j-1}|.
 *
 * Summing over all patterns and dividing by n! the n! cancels, so
 *
 *        answer = SUM over patterns  PRODUCT_{j=0..k-1} 1/(n-|S_j|)
 *
 * which is literally P(k = Alpha) under the Markov chain of STEP 1.
 *
 * ---------------------------------------------------------------------
 * STEP 3.  Algorithm
 * ---------------------------------------------------------------------
 * (1) mis[S] = max independent set inside G[S] by the standard subset
 *     recurrence  mis[S] = max(mis[S\{v}], 1 + mis[S\cn[v]])  with v the
 *     lowest bit of S.  Alpha = mis[(1<<n)-1].   O(2^n).
 * (2) dp[S][j] = probability that the covered set is S and j vertices
 *     have been chosen so far.  Start dp[0][0] = 1; from (S,j) go to
 *     (S union cn[v], j+1) with weight 1/(n-|S|) for every v outside S.
 *     Vertices outside S that share the same target are grouped and
 *     multiplied by their multiplicity (same state, same weight).
 *     j never decreases and S only grows, so iterating S in increasing
 *     numeric order is a valid topological order.
 * (3) answer = dp[(1<<n)-1][Alpha].
 *
 * ---------------------------------------------------------------------
 * STEP 4.  Complexity
 * ---------------------------------------------------------------------
 * time  O(2^n * n * Alpha) worst case (in practice the (S,j) pairs are
 *       far fewer; benchmarks in loj2540_statement.md), memory
 *       O(2^n * (Alpha+1)).
 * n = 20, Alpha <= 20  =>  dp is at most 21 * 2^20 * 4 B = 88 MiB,
 * well inside the 512 MiB limit.
 *
 * ---------------------------------------------------------------------
 * STEP 5.  Correctness of the modulus work
 * ---------------------------------------------------------------------
 * Every denominator is n-|S| with |S| < n, hence in [1,20], and
 * 998244353 is prime and larger than 20, so every factor is invertible
 * (rule: never invert a non-invertible residue).  j is capped at Alpha
 * because j only increases and dp[full][j] with j > Alpha contributes
 * nothing; that is a pruning of provably dead states, not a clamp.
 *
 * ---------------------------------------------------------------------
 * STEP 6.  Edge cases
 * ---------------------------------------------------------------------
 *  n = 1, m = 0        -> Alpha = 1, answer 1 (only permutation).
 *  complete graph      -> Alpha = 1, answer 1 (p[1] is the only pick).
 *  empty graph         -> Alpha = n, answer 1 (everything is chosen).
 *  disconnected input  -> no special casing, cn[] is global.
 *  m = 0               -> no edge lines to read.
 * No shift larger than 19 is performed; all masks are int and fit.
 * ===================================================================== */

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

typedef long long ll;
typedef unsigned int u32;

static const int MOD = 998244353;
static const int MAXN = 20;
static const int MAXS = 1 << 20;

static int n, m;
static int cn[MAXN];          /* closed neighbourhood mask */
static unsigned char mis[MAXS];   /* max independent set of G[S] */
static u32 invv[MAXN + 2];

static u32 mpow(u32 a, u32 e) {
    u32 r = 1;
    while (e) {
        if (e & 1) r = (u32)((ll)r * a % MOD);
        a = (u32)((ll)a * a % MOD);
        e >>= 1;
    }
    return r;
}

int main(void) {
    if (scanf("%d %d", &n, &m) != 2) return 1;
    if (n < 0 || n > MAXN) return 1;   /* n == 0 is outside the constraints; the DP still answers 1 */

    int i, S, v;
    for (i = 0; i < n; ++i) cn[i] = 1 << i;
    for (i = 0; i < m; ++i) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 1;
        --a; --b;
        if (a < 0 || a >= n || b < 0 || b >= n || a == b) return 1;
        cn[a] |= 1 << b;
        cn[b] |= 1 << a;
    }

    const int FULL = (1 << n) - 1;

    /* ---- (1) maximum independent set over all induced subgraphs ---- */
    mis[0] = 0;
    for (S = 1; S <= FULL; ++S) {
        int low = S & (-S);
        v = __builtin_ctz((u32)S);
        int rest = S ^ low;
        unsigned char best = mis[rest];                 /* v not taken  */
        unsigned char with = (unsigned char)(1 + mis[S & (~cn[v])]); /* v taken */
        mis[S] = (best > with) ? best : with;
    }
    const int alpha = (int)mis[FULL];

    /* ---- (2) probability DP over covered sets ---- */
    for (i = 1; i <= n; ++i) invv[i] = mpow((u32)i, (u32)(MOD - 2));

    const int W = alpha + 1;
    const size_t total = (size_t)(FULL + 1) * (size_t)W;
    u32 *dp = (u32 *)calloc(total, sizeof(u32));
    if (!dp) return 1;
    dp[0] = 1;                       /* S = 0, j = 0 */

    int tg[MAXN], mul[MAXN];
    for (S = 0; S < FULL; ++S) {
        const size_t row = (size_t)S * (size_t)W;
        int jm = -1;
        for (int j = alpha - 1; j >= 0; --j) {
            if (dp[row + j]) { jm = j; break; }
        }
        if (jm < 0) continue;        /* nothing, or only dead j == alpha */

        const int unc = FULL ^ S;    /* S is a subset of FULL */
        const int cntu = n - __builtin_popcount((u32)S);
        const u32 invf = invv[cntu]; /* cntu >= 1 because S != FULL */

        /* group vertices outside S by their target covered set */
        int nq = 0;
        for (int t = unc; t != 0; t &= t - 1) {
            int w = __builtin_ctz((u32)t);
            int tar = S | cn[w];
            int q;
            for (q = 0; q < nq; ++q) if (tg[q] == tar) { mul[q]++; break; }
            if (q == nq) { tg[nq] = tar; mul[nq] = 1; ++nq; }
        }

        for (int q = 0; q < nq; ++q) {
            u32 *dst = dp + (size_t)tg[q] * (size_t)W;
            const u32 c = (u32)mul[q];
            for (int j = 0; j <= jm; ++j) {
                const u32 val = dp[row + j];
                if (!val) continue;
                u32 add = (u32)((ll)val * invf % MOD);
                add = (u32)((ll)add * c % MOD);
                u32 nv = dst[j + 1] + add;
                if (nv >= (u32)MOD) nv -= (u32)MOD;
                dst[j + 1] = nv;
            }
        }
    }

    const u32 ans = dp[(size_t)FULL * (size_t)W + (size_t)alpha];
    printf("%u\n", ans);
    free(dp);
    return 0;
}
