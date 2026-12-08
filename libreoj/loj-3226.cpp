/* LOJ #3226 (api id 3226, displayId 3226)  "USACO 2019.12 Platinum" Greedy Pie Eaters
 *
 * Checker = lines, timeLimit = 1000 ms, memoryLimit = 256 MiB, samples: 1 group.
 * Submit NOT performed (task forbids submitting).
 *
 * ============================ DERIVATION (proof) ============================
 * [1] MODEL
 *   Pies 1..N, cow i likes [l_i, r_i], weight w_i.  A sequence c_1..c_K is legal
 *   iff for every i, at its turn at least one pie of [l_{c_i}, r_{c_i}] is still
 *   uneaten.  Cow c_i eats every still-present pie of its interval.  Therefore a
 *   pie present at step i is eaten by the first cow of the sequence whose
 *   interval contains it, and "at least one is left" means
 *        [l_i, r_i] is NOT a subset of the union of intervals of c_1..c_{i-1}.
 *   Maximize the sum of weights.
 *
 * [2] KEY LEMMA (peel the last cow)
 *   Look at the last cow c_K of any legal sequence.  There is a pie k with
 *   k in [l_K, r_K] that no earlier cow ate; by the rule above no earlier
 *   interval contains k.  Hence every earlier interval lies completely inside
 *   [1, k-1] or completely inside [k+1, N] (intervals are contiguous), and the
 *   earlier cows split into two groups that never touch each other.  The last
 *   cow is irrelevant to the legality of the others because it eats last.
 *   Conversely, for any k, any legal left sequence on [l, k-1], any legal right
 *   sequence on [k+1, r] and any one cow whose interval contains k and lies in
 *   [l, r], the concatenation left + right + that cow is legal: left/right
 *   intervals avoid k, and the last cow still owns pie k.
 *   Peeling the FIRST cow instead is WRONG: after it eats [a, b] the alive pies
 *   need not split into two independent pieces, because a later cow may extend
 *   left of a while eating on the right of b.  Smallest witness: N = 3, cows
 *   [1,1] w = 1 and [1,2] w = 1.  Order [1,1] then [1,2] is legal (pie 2 is
 *   still there) so the answer is 2, while w + dp[l][a-1] + dp[b+1][r] gives 1.
 *
 * [3] RECURRENCE
 *   dp[l][r] = best weight using only cows whose interval is inside [l, r]
 *              (empty sequence allowed, so dp >= 0)
 *   dp[l][r] = max( 0, max_{l <= k <= r} dp[l][k-1] + dp[k+1][r] + W[l][r][k] )
 *   W[l][r][k] = max w_i over cows with l <= l_i <= k <= r_i <= r
 *                (-1 / infeasible when no such cow exists; that k is skipped)
 *   Answer = dp[1][N].  Induction on length proves this is exactly the optimum:
 *   every legal sequence yields a split at its last cow, and every split built
 *   this way yields a legal sequence.
 *   Corollary (used as a bound check in the tests): one cow is charged to every
 *   split point k and the splits are disjoint, so at most N cows are used and
 *   answer <= N * max w <= 300 * 10^6 = 3*10^8 < 2^31-1.
 *
 * [4] W INCREMENTALLY, TRIANGULAR MEMORY
 *   For fixed l, r, k the set {a >= l, b <= r, a <= k <= b} equals
 *        {a >= l+1, b <= r}  U  {a >= l, b <= r-1}  U  {a = l, b = r},
 *   so
 *        W[l][r][k] = max( W[l+1][r][k], W[l][r-1][k], f[l][r] )
 *   where f[l][r] = w of the cow whose interval is exactly [l, r] (not -1)
 *   and a term is skipped when its index is out of range (empty set).
 *   Only lengths d-1 are needed, but dp for all (l, r) of length d needs all k,
 *   so the whole triangle is stored: sum_d d*(N-d+1) = C(N+2,3) = 4,545,050
 *   ints = 18.2 MB for N = 300, far below 256 MiB.
 *   Time: O(N^3) = 4.5*10^6 cell updates, well inside 1000 ms.
 *
 * [5] EDGES / TRAPS
 *   - Input order is  w_i  l_i  r_i  (weight FIRST), see sample "100 1 2".
 *   - f[l][r] takes max over duplicates for robustness (the statement forbids
 *     two cows with the same range; even if given, two equal intervals can
 *     never both be used, so one value per interval is enough).
 *   - Skipping infeasible k is mandatory: -1 is "no cow", not a weight.
 *   - dp[l][l-1] and dp[r+1][r] are the valid empty ranges (row/column kept 0).
 *   - Sums are accumulated in long long.  Under the stated limits the answer
 *     fits in int (see [3]), but no silent clamp / wrap is ever allowed.
 *   - No shifts, no floating point, no modular arithmetic here.
 * ============================================================================
 */
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

int main(void) {
    int N = 0, M = 0;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    if (N <= 0) return 0;

    /* f[l][r] = weight of the unique cow with exact interval [l,r], -1 = none */
    vector<vector<int> > f(N + 2, vector<int>(N + 2, -1));
    for (int i = 0; i < M; ++i) {
        int w, l, r;
        if (scanf("%d %d %d", &w, &l, &r) != 3) return 0;
        if (w > f[l][r]) f[l][r] = w;
    }

    /* triangular offsets for W[l][r][k], k - l in [0, r-l] */
    vector<vector<int> > off(N + 2, vector<int>(N + 2, -1));
    long long total = 0;
    for (int d = 1; d <= N; ++d)
        for (int l = 1; l + d - 1 <= N; ++l) {
            off[l][l + d - 1] = (int)total;
            total += d;
        }
    vector<int> W((size_t)total, -1);

    vector<vector<long long> > dp(N + 2, vector<long long>(N + 2, 0));

    for (int d = 1; d <= N; ++d) {
        for (int l = 1; l + d - 1 <= N; ++l) {
            int r = l + d - 1;
            int *cur = W.data() + off[l][r];
            /* W[l][r][k] = max(W[l+1][r][k], W[l][r-1][k], f[l][r]) */
            for (int i = 0; i < d; ++i) {
                int v = -1;
                if (i >= 1) v = max(v, W[(size_t)off[l + 1][r] + (i - 1)]);
                if (i <= d - 2) v = max(v, W[(size_t)off[l][r - 1] + i]);
                v = max(v, f[l][r]);
                cur[i] = v;
            }
            long long best = 0;
            for (int i = 0; i < d; ++i) {
                if (cur[i] < 0) continue;          /* no cow covers this k */
                long long v = dp[l][l + i - 1] + dp[l + i + 1][r] + cur[i];
                if (v > best) best = v;
            }
            dp[l][r] = best;
        }
    }

    printf("%lld\n", dp[1][N]);
    return 0;
}
