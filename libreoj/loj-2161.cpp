// LOJ 2161  "POI2011 R2" Difference
//
// Problem: given a string s of length n (lowercase letters), choose a substring t
// and maximize  max_c cnt_c(t) - min_{c: cnt_c(t) >= 1} cnt_c(t).
// Letters that do not occur in t are not counted; if t is made of one letter only,
// the maximum and the minimum are the same letter, so the value is 0.
//
// ---------------------------------------------------------------------------
// IDEA (ordered letter pairs + prefix sums)
//
// Let val(t) = max count in t - min positive count in t.
//
// Lemma 1 (reduction to ordered pairs).
//   (<=) For every substring t and every two letters a, b with cnt_b(t) >= 1:
//        cnt_a(t) - cnt_b(t) <= max_c cnt_c(t) - min_{c:cnt_c>0} cnt_c(t) = val(t),
//        because cnt_a <= max and cnt_b >= min.  Hence the maximum of
//        cnt_a - cnt_b over all ordered pairs (a,b) and all substrings that
//        contain at least one b is <= the answer.
//   (>=) For the optimal t pick a = a letter with maximum count and b = a letter
//        with minimum positive count. Then cnt_a - cnt_b = val(t), and t contains
//        at least one b, so the pair maximum is >= the answer.
//   Both directions give equality, and single-letter substrings give 0 anyway.
//
// Lemma 2 (fixed pair).
//   For a fixed ordered pair (a,b), map s to +1 at a, -1 at b, 0 elsewhere.
//   We need the maximum subarray sum of this sequence with at least one -1.
//   Only the positions of a and b matter (other letters add 0, so they never
//   change a sum and can be skipped). Let those positions, in increasing order,
//   form a compressed sequence of length L, and let P[0..L] be its prefix sums
//   (P[0] = 0). A substring ending at compressed index k (1-based) and starting
//   at compressed index t+1 has sum P[k] - P[t], and it contains a -1 iff
//   t <= lastB(k)-1, where lastB(k) is the index of the last -1 at or before k.
//   So for every k the best start is the minimum of P[t] over t <= lastB(k)-1.
//   Scanning left to right we keep
//     runMin   = min of P[0..k-1],
//     allowMin = that minimum snapshotted right after the most recent -1,
//   and update the answer with P[k] - allowMin once at least one -1 has been
//   seen.  This is O(cnt_a + cnt_b) per pair.
//
// Complexity: merging the two sorted position lists costs O(cnt_a + cnt_b) per
//   ordered pair; summed over all pairs with both letters present this is
//   O((K-1) * sum of counts * 2) <= 2*25*n = 5*10^7 steps for n = 10^6.
//   Memory: O(n) for the position lists.  1000 ms / 256 MiB are comfortable.
//
// Edge cases: n = 1, or a string made of a single letter -> no pair exists ->
//   answer 0.  There is no clamping anywhere: the answer is a plain maximum and
//   is printed as is.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>
#include <vector>

using namespace std;

static const int MAXN = 1000005;
static char s[MAXN];

int main(void) {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    if (scanf("%1000000s", s) != 1) return 0;
    int len = (int)strlen(s);
    // The statement guarantees len == n; the actual string is the authority for
    // every quantity we compute, so nothing below depends on n itself.
    (void)n;

    vector<int> pos[26];
    for (int i = 0; i < len; ++i) pos[s[i] - 'a'].push_back(i);

    int ans = 0;
    for (int a = 0; a < 26; ++a) {
        const int na = (int)pos[a].size();
        if (na == 0) continue;
        for (int b = 0; b < 26; ++b) {
            if (b == a) continue;
            const int nb = (int)pos[b].size();
            if (nb == 0) continue;
            const int *A = pos[a].data();
            const int *B = pos[b].data();
            int i = 0, j = 0;
            int pref = 0;      // current prefix sum P[k]
            int runMin = 0;    // min of P[0..k-1]
            int allowMin = 0;  // min of P[0..lastB-1], valid once hasB is true
            int best = 0;      // best subarray sum for this pair
            bool hasB = false;
            while (i < na || j < nb) {
                bool takeA;
                if (j >= nb) takeA = true;
                else if (i >= na) takeA = false;
                else takeA = (A[i] < B[j]);
                if (takeA) {
                    ++pref;
                    ++i;
                    if (hasB && pref - allowMin > best) best = pref - allowMin;
                } else {
                    ++j;
                    hasB = true;
                    allowMin = runMin;
                    --pref;
                    if (pref - allowMin > best) best = pref - allowMin;
                }
                if (pref < runMin) runMin = pref;
            }
            if (best > ans) ans = best;
        }
    }
    printf("%d\n", ans);
    return 0;
}
