// LibreOJ #2536 "CQOI2018" unlock screen (Android pattern count)
// Count ordered sequences of >= 4 distinct points such that for every
// consecutive pair (i, j), every point strictly between i and j on the
// segment has already occurred earlier in the sequence.
//
// DP over subsets: dp[mask][last] = number of valid prefixes that use exactly
// the points of `mask` and end at `last`.  Transition last -> nxt is legal iff
// between_mask[last][nxt] is a subset of `mask` (all crossed points are already
// used).  The empty prefix is not a state; every single point starts a path.
//
// Why this is correct:
//  * Every valid drawing is an ordered sequence p1..pk (k >= 4), and each
//    prefix is again legal, so the DP builds exactly the legal sequences.
//  * The transition test is exactly rule 4; rules 1-3 are enforced by k >= 4,
//    straight segments and the mask (no point used twice).
//  * Each sequence is counted once: at mask = set(p1..pk), last = pk, and the
//    answer adds dp[mask][pk] for every mask of size >= 4.
//
// Complexity: O(n^3) preprocessing, O(n^2 * 2^n) DP time, O(n * 2^n) memory
// (about 40 MB for n = 19, within the 256 MB limit).

#include <cstdio>

static const int MOD = 100000007;  // note: 1e8 + 7, NOT 1e9 + 7
static const int MAXN = 19;

static int dp[1 << MAXN][MAXN];
static int px[MAXN], py[MAXN];
static int between_mask[MAXN][MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%d %d", &px[i], &py[i]);

    // Fewer than 4 points: no drawing is accepted at all.
    if (n < 4) {
        printf("0\n");
        return 0;
    }

    // between_mask[i][j]: bit k is set iff point k lies strictly inside the
    // open segment i-j.  Collinear test via cross product, "strictly inside"
    // via (k-i) dot (k-j) < 0.  Coordinates are at most 1000 in absolute
    // value, but 64-bit intermediates are used to be safe.
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            between_mask[i][j] = 0;
            if (i == j) continue;
            int m = 0;
            for (int k = 0; k < n; ++k) {
                if (k == i || k == j) continue;
                long long cross = 1LL * (px[k] - px[i]) * (py[j] - py[i]) -
                                  1LL * (py[k] - py[i]) * (px[j] - px[i]);
                if (cross != 0) continue;
                long long dot = 1LL * (px[k] - px[i]) * (px[k] - px[j]) +
                                1LL * (py[k] - py[i]) * (py[k] - py[j]);
                if (dot < 0) m |= 1 << k;
            }
            between_mask[i][j] = m;
        }
    }

    const int full = 1 << n;
    for (int i = 0; i < n; ++i) dp[1 << i][i] = 1;

    long long ans = 0;
    for (int mask = 1; mask < full; ++mask) {
        const int used = __builtin_popcount((unsigned)mask);
        for (int last = 0; last < n; ++last) {
            const int cur = dp[mask][last];
            if (cur == 0) continue;
            // A finished prefix is a drawing only if it connects >= 4 points.
            if (used >= 4) {
                ans += cur;
                if (ans >= MOD) ans -= MOD;
            }
            // Iterate only over the not-yet-used points (bit trick).
            int avail = (full - 1) ^ mask;
            while (avail) {
                const int bit = avail & (-avail);
                const int nxt = __builtin_ctz((unsigned)bit);
                // Legal iff every point crossed by segment last-nxt is used.
                if ((between_mask[last][nxt] & ~mask) == 0) {
                    int &ref = dp[mask | bit][nxt];
                    ref += cur;
                    if (ref >= MOD) ref -= MOD;
                }
                avail -= bit;
            }
        }
    }

    printf("%lld\n", ans % MOD);
    return 0;
}
