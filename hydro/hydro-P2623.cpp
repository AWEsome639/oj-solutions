/* Luogu P2623  "Item Selection"
 *
 * n items, knapsack of capacity m (n <= 100, m <= 2000, 0 <= A,B,C <= 200).
 * Three kinds of items, all read as:  1 A B | 2 A B C | 3 A B
 *
 *   kind 1 ("jia"): the value depends on the volume x given to the item,
 *                   v(x) = A*x*x - B*x, the item may be used at most once
 *                   and x is an integer in [0, m];
 *   kind 2 ("yi") : value A, volume B, at most C copies (bounded);
 *   kind 3 ("bing"): value A, volume B, unlimited copies (complete);
 *                   the statement guarantees B > 0 for this kind.
 *
 * Observation (convexity).  For kind 1, v(x) = A*x^2 - B*x with A >= 0 is
 * convex, so for two different kind-1 items holding x_i and x_j volume the
 * function g(t) = v_i(x_i+t) + v_j(x_j-t) is convex in t; a convex function
 * takes its maximum over an interval at an end point.  Moving all volume of
 * one of the two items to the other (t = -x_i or t = x_j) therefore never
 * lowers the total value.  Applying this repeatedly shows that SOME optimal
 * solution uses at most one kind-1 item.
 *
 * Hence: run an ordinary knapsack over kind-2/kind-3 items only, with
 * dp[j] = best value using total volume <= j, then try every kind-1 item i
 * together with every volume x it could receive:
 *
 *     answer = max( dp[m],  max over (i, x) of dp[m-x] + v_i(x) )
 *
 * Items of volume 0 (allowed by the constraints) are free value, their total
 * is kept in `bonus` and added once at the end.
 *
 * Complexity: O(m * sum(log2 C over kind 2) + m * #kind3 + m * #kind1),
 * i.e. about O(n * m * log C) time and O(m) memory.
 */

#include <cstdio>
#include <algorithm>

typedef long long ll;

static ll dp[2005];          /* dp[j]: best value with total volume <= j */
static int jaA[105], jaB[105];

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (m < 0) return 0;

    for (int j = 0; j <= m; ++j) dp[j] = 0;

    int nj = 0;
    ll bonus = 0;

    for (int i = 0; i < n; ++i) {
        int t;
        if (scanf("%d", &t) != 1) return 0;
        if (t == 1) {
            int A, B;
            if (scanf("%d %d", &A, &B) != 2) return 0;
            jaA[nj] = A;
            jaB[nj] = B;
            ++nj;
        } else if (t == 2) {
            int A, B, C;
            if (scanf("%d %d %d", &A, &B, &C) != 3) return 0;
            if (B <= 0) {
                /* zero volume: every one of the C copies is free value */
                bonus += (ll)A * (ll)C;
                continue;
            }
            /* binary splitting of the C copies into 0/1 groups */
            int left = C;
            int k = 1;
            while (left > 0) {
                int take = (k < left) ? k : left;
                left -= take;
                ll w = (ll)take * (ll)B;
                ll v = (ll)take * (ll)A;
                if (w <= (ll)m) {
                    for (int j = m; j >= (int)w; --j) {
                        ll cand = dp[j - (int)w] + v;
                        if (cand > dp[j]) dp[j] = cand;
                    }
                }
                k *= 2;
            }
        } else {
            int A, B;
            if (scanf("%d %d", &A, &B) != 2) return 0;
            if (B <= 0) {
                /* unreachable for valid input (statement: kind 3 has B > 0);
                   kept so the program never divides by a zero volume */
                bonus += A;
                continue;
            }
            for (int j = B; j <= m; ++j) {
                ll cand = dp[j - B] + A;
                if (cand > dp[j]) dp[j] = cand;
            }
        }
    }

    ll ans = dp[m];
    for (int i = 0; i < nj; ++i) {
        ll A = jaA[i], B = jaB[i];
        for (int x = 1; x <= m; ++x) {
            ll val = A * (ll)x * (ll)x - B * (ll)x;
            ll cand = dp[m - x] + val;
            if (cand > ans) ans = cand;
        }
    }

    printf("%lld\n", ans + bonus);
    return 0;
}
