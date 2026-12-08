// LibreOJ #3387 -- "NOIP2020" String Matching
// displayId = 3387, API id = 40790.  fileIo: string.in / string.out.
// checker = lines (case-insensitive), 1000 ms, 512 MiB, no subtasks.
//
// ---------------------------------------------------------------------------
// 0. Problem (full statement in loj3387_statement.md)
//
//   S = (AB)^i C, i >= 1; A, B, C are all non-empty; F(X) = number of
//   characters of X whose occurrence count is odd.  Count the number of
//   decompositions (A, B, C, i) with F(A) <= F(C).  Multiple test cases:
//   1 <= T <= 5 and 1 <= |S| <= 2^20 for EVERY string (no sum bound).
//
// ---------------------------------------------------------------------------
// 1. Parametrization
//
//   Let n = |S|, L = |A| + |B| (so L >= 2) and let a = |A| (1 <= a <= L-1).
//   AB = S[0..L).  Then:
//     (AB)^i is a prefix of length p = i*L, and C = S[p..n) must be non-empty,
//   so p <= n-1.  The decomposition is fixed by (L, i, a), and different
//   triples give different (A,B,C) splits.  Hence
//
//     answer = sum over L=2..n-1, over i>=1 with i*L <= n-1 and
//              S[0..i*L) = (AB)^i,
//              of #{ a in [1, L-1] : F(S[0..a)) <= F(S[i*L..n)) }.
//
// ---------------------------------------------------------------------------
// 2. Periodicity check with the Z-function
//
//   S[0..i*L) = (AB)^i with AB = S[0..L) iff S[t] = S[t-L] for every
//   t in [L, i*L), i.e. iff LCP(S, S[L..]) >= (i-1)*L, i.e. z[L] >= (i-1)*L.
//   Therefore for this L the possible i are exactly 1 .. imax with
//       imax = min( 1 + z[L]/L , (n-1)/L ).
//   (integer divisions; the second bound keeps C non-empty.)
//
// ---------------------------------------------------------------------------
// 3. Counting the valid a's
//
//   F of a prefix/suffix only depends on the parity mask of the 26 letters.
//   Precompute pref[a] = parity mask of S[0..a) (a = 0..n) and
//   suf[p] = parity mask of S[p..n); then F = popcount of the mask, in [0,26].
//
//   For a fixed L the set of a is always {1, ..., L-1}, independent of i, and
//   its "threshold" t = F(S[i*L..n)) only depends on i.  So as L grows by 1 we
//   just insert the single new value g(L-1) = popcount(pref[L-1]) into a
//   histogram hist[0..26]; then cum[t] = #{a <= L-1 : g(a) <= t} is a prefix
//   sum of hist (27 additions per L).  Each pair (L,i) is then one O(1)
//   lookup ans += cum[ popcount(suf[i*L]) ].
//
//   Total work: O(n) for Z and masks, plus O(27*n) for the cum arrays, plus
//   sum_L imax(L) <= sum_L (n/L + 1) = O(n log n) for the pairs.
//   Overall O(n log n + 26n) per test, O(n) memory.
//
// ---------------------------------------------------------------------------
// 4. Why no double counting / no missing cases
//
//   - Every valid decomposition has unique (L = |A|+|B|, i, a = |A|), and we
//     enumerate every such triple that satisfies all conditions.
//   - (AB)^i condition is exactly the Z-condition; C non-empty is p <= n-1;
//     A non-empty is a >= 1; B non-empty is a <= L-1.
//   - answer can be as large as Theta(n^2) (about n^2/2 pairs of (L,i) times
//     the a's), n = 2^20, so 64-bit is used.  No clamping.
//
// ---------------------------------------------------------------------------
// 5. Edge cases checked
//
//   - n < 3: no valid L, answer 0.
//   - same letter repeated: z is large, imax hits the (n-1)/L bound.
//   - T up to 5, each |S| up to 2^20: all arrays are global, no reallocation.
//   - No floating point, no shifts >= 32, no modular inverse.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>

namespace {

const int MAXLEN = (1 << 20) + 5;

char s[MAXLEN];
int z[MAXLEN];
int prefMask[MAXLEN];
int sufMask[MAXLEN];
int hist[27];
int cum[27];

}  // namespace

int main() {
    // fileIo per judgeInfo: string.in / string.out (keep both lines!)
    if (freopen("string.in", "r", stdin) == NULL) return 0;
    if (freopen("string.out", "w", stdout) == NULL) return 0;

    int T = 0;
    if (scanf("%d", &T) != 1) return 0;

    while (T-- > 0) {
        if (scanf("%s", s) != 1) break;
        int n = (int)strlen(s);

        // ---- Z-function (standard linear version) ----
        z[0] = n;
        int l = 0, r = 0;
        for (int i = 1; i < n; ++i) {
            if (i < r) {
                int v = z[i - l];
                z[i] = (v < r - i) ? v : (r - i);
            } else {
                z[i] = 0;
            }
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
            if (i + z[i] > r) {
                l = i;
                r = i + z[i];
            }
        }

        // ---- parity masks ----
        prefMask[0] = 0;
        for (int i = 0; i < n; ++i)
            prefMask[i + 1] = prefMask[i] ^ (1 << (s[i] - 'a'));
        sufMask[n] = 0;
        for (int i = n - 1; i >= 0; --i)
            sufMask[i] = sufMask[i + 1] ^ (1 << (s[i] - 'a'));

        for (int t = 0; t < 27; ++t) hist[t] = 0;

        long long ans = 0;
        for (int L = 2; L <= n - 1; ++L) {
            // insert a = L-1: the a's currently in the histogram are 1..L-1
            ++hist[__builtin_popcount((unsigned)prefMask[L - 1])];

            long long imax = (long long)(1 + z[L] / L);  // z[L] < n, int safe
            long long bound = (n - 1) / L;
            if (imax > bound) imax = bound;
            if (imax < 1) continue;

            int running = 0;
            for (int t = 0; t < 27; ++t) {
                running += hist[t];
                cum[t] = running;
            }

            for (int i = 1; i <= (int)imax; ++i) {
                int t = __builtin_popcount((unsigned)sufMask[i * L]);
                ans += (long long)cum[t];
            }
        }

        printf("%lld\n", ans);
    }

    return 0;
}
