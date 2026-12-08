// LOJ 2424 "NOIP2015" Substring
// ---------------------------------------------------------------------------
// Task.  A and B are lowercase strings with |A| = n, |B| = m.  Count the ways
// to pick k pairwise disjoint non-empty substrings of A, in their order inside
// A, such that the concatenation of the k picked strings equals B.  Output the
// count modulo 1,000,000,007.
//
// Idea: left-to-right DP over A with two states for the last position.
//   f[j][c]  after scanning A[1..i]: number of partial choices that match
//            B[1..j] with exactly c substrings and A[i] IS used (so A[i] is
//            matched with B[j] and is the right end of the c-th substring).
//   g[j][c]  the same, but A[i] is NOT used.
//   Base i = 0: g[0][0] = 1, every other entry is 0.
//
// Transition for the next character a = A[i+1] (all additions are mod MOD):
//   g'[j][c] = g[j][c] + f[j][c]                    (a is skipped)
//   f'[j][c] = 0                                     if a != B[j]
//            = f[j-1][c] + f[j-1][c-1] + g[j-1][c-1] if a == B[j]
//     * f[j-1][c]   : a extends the c-th substring (A[i] was its right end);
//     * f[j-1][c-1] : a starts a new substring while A[i] was used, so the
//                     boundary between A[i] and a closes the (c-1)-th one;
//     * g[j-1][c-1] : a starts a new substring after an unused A[i].
//   Answer: f[m][k] + g[m][k] (A[n] used or not).
//
// Correctness.  Take any valid choice of c substrings matching B[1..j] inside
// A[1..i+1] in which A[i+1] is used.  Position i+1 lies in exactly one
// substring and, being the last matched character, it is the right end of the
// c-th substring.  Its left neighbour i is either (1) inside that same
// substring, (2) used and the right end of the (c-1)-th substring, or
// (3) unused.  The three cases are mutually exclusive and exhaustive.  Deleting
// A[i+1] from a choice of case (1) gives a choice counted by f[j-1][c], from
// case (2) one counted by f[j-1][c-1], from case (3) one counted by
// g[j-1][c-1].  The map is reversible: f[j-1][c] already guarantees A[i]
// matched B[j-1] (so extending is legal) and a new substring is non-empty
// because its only character is A[i+1].  Skipping A[i+1] is the g' recurrence.
// Induction on i therefore proves the DP counts exactly the required choices.
//
// Complexity: O(n*m*k) time, O(m*k) memory.  Worst case n=1000, m=k=200 gives
// about 4e7 dp entries; the i dimension is rolled with two buffers.
//
// Modular arithmetic: additions only, so no inverse is used and no primality
// argument is needed (MOD = 1e9+7 is prime anyway, but this fact is unused).
// Overflow: every stored value is below MOD, each sum is formed in int with a
// conditional subtraction before the next addition, hence < 2*MOD < 2^31 and
// no overflow occurs.  There is no clamp anywhere: output is exactly the DP
// value reduced mod MOD.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>

const int MOD = 1000000007;
const int MAXM = 205;

static char A[1005], B[MAXM];

// f1/g1: state after the previous position, f2/g2: buffer for the new one.
static int f1[MAXM][MAXM], g1[MAXM][MAXM];
static int f2[MAXM][MAXM], g2[MAXM][MAXM];

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    if (scanf("%s", A + 1) != 1) return 0;
    if (scanf("%s", B + 1) != 1) return 0;

    int (*F)[MAXM] = f1, (*G)[MAXM] = g1;    // state for i-1
    int (*NF)[MAXM] = f2, (*NG)[MAXM] = g2;  // state for i

    G[0][0] = 1;

    for (int i = 1; i <= n; ++i) {
        int jmax = i < m ? i : m;  // B[1..j] needs at least j characters
        for (int j = 0; j <= jmax; ++j) {
            int cmax = j < k ? j : k;  // c non-empty substrings need c chars
            for (int c = 0; c <= cmax; ++c) {
                int v = G[j][c] + F[j][c];
                if (v >= MOD) v -= MOD;
                NG[j][c] = v;
                NF[j][c] = 0;
            }
        }
        for (int j = 1; j <= jmax; ++j) {
            if (A[i] != B[j]) continue;
            int cmax = j < k ? j : k;
            for (int c = 1; c <= cmax; ++c) {
                int v = F[j - 1][c] + F[j - 1][c - 1];
                if (v >= MOD) v -= MOD;
                v += G[j - 1][c - 1];
                if (v >= MOD) v -= MOD;
                NF[j][c] = v;
            }
        }
        // Stale cells outside the written region were never written before
        // (jmax and cmax only grow with i), so they are still zero; no clear
        // of the buffers is needed beyond this monotone index property.
        int (*t)[MAXM];
        t = F; F = NF; NF = t;
        t = G; G = NG; NG = t;
    }

    int ans = F[m][k] + G[m][k];
    if (ans >= MOD) ans -= MOD;
    printf("%d\n", ans);
    return 0;
}
