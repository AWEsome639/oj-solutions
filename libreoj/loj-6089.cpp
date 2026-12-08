// LOJ 6089 "Little Y's knapsack counting problem"
// Display id = API id = 6089 (verified via getProblem meta.id == meta.displayId).
// Standard IO, 1000 ms, 256 MiB, checker = lines (integer answer).
//
// Problem restated:
//   Items are indexed 1..n.  Item i has volume i and AT MOST i copies.
//   Count the number of multisets (order does not matter) whose total volume
//   is exactly n, modulo MOD = 23333333 (which is NOT prime: no division is
//   allowed anywhere).
//
// Decomposition (threshold S = floor(sqrt(n))):
//   Small items i <= S : keep the "at most i copies" bound explicit.
//   Large items i >  S : the number of chosen parts is k <= n/(S+1) <= S,
//                       and for every large item i we have i > S >= k, so the
//                       "at most i copies" bound can NEVER bind.  Hence the
//                       large half is simply: multisets of parts taken from
//                       {S+1, S+2, ...} with no repeated-size restriction.
//
// Small half:
//   G_small = prod_{i=1..S} (1 + x^i + x^(2i) + ... + x^(i*i)).
//   For each item i, new[j] = sum_{t=0..i} old[j - t*i].  For every residue
//   class modulo i we keep a sliding window of at most i+1 old terms, so one
//   item costs O(n) and the whole half costs O(S*n).
//
// Large half:
//   Let g[k][j] = number of ways to write j as a sum of EXACTLY k parts, each
//   part >= S+1 (part sizes are unbounded above; total parts k <= S).
//   Recurrence  g[k][j] = g[k-1][j-(S+1)] + g[k][j-k],  g[0][0] = 1.
//   Proof: split the partitions counted by g[k][j] into two disjoint classes.
//     (a) at least one part equals S+1: remove one such part; this is a
//         bijection with the g[k-1][j-(S+1)] partitions;
//     (b) every part is >= S+2: subtract 1 from every part; this is a
//         bijection with the g[k][j-k] partitions (parts stay >= S+1).
//   The two classes are disjoint and cover everything, so the recurrence is
//   exact.  Only g[k-1][*] and g[k][*] are alive, so O(n) memory suffices.
//
// Combine:
//   answer = sum_{j=0..n} G_small[j] * G_large[n-j],
//   G_large[j] = sum_{k=0..S} g[k][j].
//   Every full multiset has a unique split into parts <= S and parts > S,
//   and inside each half the representation is unique, so no double counting.
//
// Complexity: O(n*sqrt(n)) time, O(n) memory.  For n = 1e5 the inner work is
// about 3.2e7 (small half) + 1.6e7 (large recurrence) + 3.2e7 (merging the
// large layers) simple int operations.
//
// All values stay below MOD after every operation; sums of two values are at
// most 2*MOD-2 < 2^31, so int is safe.  The only products (the final merge)
// are computed in long long (max ~ (2.3e7)^2 = 5.4e14 < 9.2e18).  Because MOD
// is composite, the solution never divides and never needs an inverse.

#include <algorithm>
#include <cstdio>
#include <vector>

using namespace std;

static const int MOD = 23333333;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    // S = floor(sqrt(n)), computed without floating point.
    int S = 0;
    while ((long long)(S + 1) * (S + 1) <= (long long)n) ++S;

    // ---------- small items: 1..S, at most i copies ----------
    vector<int> dp(n + 1, 0), ndp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= S; ++i) {
        fill(ndp.begin(), ndp.end(), 0);
        int lim = min(i, n + 1);
        for (int r = 0; r < lim; ++r) {
            int w = 0;   // window sum, always kept in [0, MOD)
            int idx = 0; // position inside this residue class
            for (int j = r; j <= n; j += i) {
                w += dp[j];
                if (w >= MOD) w -= MOD;
                if (idx > i) {                 // drop old[j-(i+1)*i]
                    w -= dp[j - (i + 1) * i];
                    if (w < 0) w += MOD;
                }
                ndp[j] = w;
                ++idx;
            }
        }
        dp.swap(ndp);
    }

    // ---------- large items: parts >= S+1, exactly k parts ----------
    vector<int> big(n + 1, 0), prev(n + 1, 0), cur(n + 1, 0);
    prev[0] = 1;
    big[0] = 1; // k = 0: the empty multiset
    for (int k = 1; k <= S; ++k) {
        int lo = k * (S + 1);
        if (lo > n) break;
        fill(cur.begin(), cur.end(), 0);
        for (int j = lo; j <= n; ++j) {
            int v = prev[j - (S + 1)] + cur[j - k];
            if (v >= MOD) v -= MOD;
            cur[j] = v;
        }
        for (int j = lo; j <= n; ++j) {
            int v = big[j] + cur[j];
            if (v >= MOD) v -= MOD;
            big[j] = v;
        }
        prev.swap(cur);
    }

    // ---------- merge ----------
    long long ans = 0;
    for (int j = 0; j <= n; ++j) {
        ans = (ans + (long long)dp[j] * big[n - j]) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
