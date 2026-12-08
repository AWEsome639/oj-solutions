// LibreOJ 2886 / APIO 2015 "Bali Sculptures" (Indonesian island of Bali)
//
// Problem: n sculptures in a row with non-negative ages Y_1..Y_n.  Cut the
// row into X contiguous non-empty groups with A <= X <= B.  For a cut let
// S_1..S_X be the group sums; the "beauty" is S_1 | S_2 | ... | S_X (bitwise
// OR).  Minimize the beauty.
// Constraints: 1 <= n <= 2000, 1 <= A <= B <= n, 0 <= Y_i <= 1e9.
// Official subtasks (APIO 2015):
//   #1  9 pts  n <= 20
//   #2 16 pts  n <= 50,  B <= min(20, n)
//   #3 21 pts  n <= 100, B <= min(20, n)
//   #4 25 pts  n <= 100
//   #5 29 pts  n <= 2000, A = 1
// Note: every subtask with n > 100 has A = 1, which is what makes the
// two-branch feasibility test below cover all official data.
//
// ---------------------------------------------------------------------------
// Algorithm
// ---------------------------------------------------------------------------
// Let T = Y_1 + ... + Y_n.  Every group sum is at most T, so no answer bit
// above the highest bit of T is ever set.  We decide the answer bits from the
// highest one down.
//
// Lemma 1 (bit greedy is exact).
// Keep a mask F of bits that the answer is forced to have equal to 0, and an
// accumulated answer `ans` for bits already decided to be 1.  For the current
// bit b (all bits > b already decided):
//   * Test whether some valid cut exists with every group sum S satisfying
//     (S & (F | 1<<b)) == 0.  Call this feasible(mask).
//   * If yes, the optimum can have bit b = 0; add b to F.
//   * If no, every cut that keeps all F bits zero has bit b = 1 (if a cut had
//     bit b = 0 there, it would satisfy the tested condition), so set bit b
//     of the answer.
// Why the already-decided 1-bits cannot silently become 0 inside a later
// test: when bit b' > b was rejected, F did not contain b', so the rejected
// test was feasible(F | 1<<b') = false.  Any cut satisfying the current F
// (which contains every bit added after that, and still does not contain b')
// with bit b' = 0 would also satisfy F | 1<<b', contradiction.  Hence every
// cut satisfying F has exactly the decided 1-bits set.  The greedy therefore
// produces the lexicographically smallest OR from the top bit, i.e. the
// minimum.
//
// Lemma 2 (feasibility, n <= 100).
// dp[j][i] = true iff the prefix Y_1..Y_i can be split into exactly j groups
// whose sums all avoid `mask`.  Base dp[0][0] = true.  Transition
//   dp[j][i] = OR over k in [j-1, i-1] of
//              dp[j-1][k] && ((pre[i] - pre[k]) & mask) == 0.
// Answer: any j in [A, B] with dp[j][n] true.  This is an exact DP over all
// cuts, O(B * n^2) per feasibility test.
//
// Lemma 3 (feasibility, A = 1, n <= 2000).
// When A = 1 any group count from 1 to B is allowed, so a cut is feasible
// iff the MINIMUM possible number of groups is at most B:
//   min groups g is feasible  =>  g <= B and A = 1 <= g;
//   a cut with X groups exists => min groups <= X <= B.
// Compute g with dp1[i] = minimum number of mask-valid groups covering the
// prefix i: dp1[0] = 0, dp1[i] = 1 + min{ dp1[k] : k < i, valid(k,i) }.
// O(n^2) per feasibility test.
// This shortcut is NOT valid for A > 1: the set of achievable group counts
// is not upward closed.  Example: mask = 1 (bit 0 forbidden), Y = (1, 1).
// The single group sum 2 avoids bit 0, but splitting into two groups gives
// sums 1 and 1, both containing bit 0.  So a cut with 1 group exists while no
// cut with 2 groups does, although 2 <= B.  Therefore the code uses the
// exact dp[j][i] DP whenever A > 1; official data guarantees n <= 100 there.
//
// Complexity: O(bits * B * n^2) for n <= 100 and O(bits * n^2) for the
// A = 1, n <= 2000 branch, where bits <= 41 (T <= 2e12 < 2^41).  Memory:
// O(B * n) bytes for the boolean DP plus O(n) integers.
//
// Submission self-checks:
//   * 36 complete testcase inputs from the public judge data (the sample plus
//     35 of the 92 official tests) all match; the remaining 57 official test
//     inputs are truncated by the public API and are not claimed as tested.
//   * exhaustive brute force over all 2^(n-1) cuts for n <= 12: 0 mismatch.
//   * an independent accepted source (bitset exact DP) used as oracle on
//     large random inputs: 0 mismatch.
//   * a full judge run of the same program: 93/93 test cases Accepted.
//   * mutation tests and negative controls in loj2886_verify.py.

#include <cstdio>
#include <cstring>

typedef long long ll;

static const int MAXN = 2000;

static int n, A, B;
static ll pre[MAXN + 5];          /* pre[i] = Y_1 + ... + Y_i */
static unsigned char dp2[105][105]; /* dp2[j][i]: groups x prefix */
static int dp1[MAXN + 5];           /* dp1[i]: minimum group count */

/* Can the array be cut into X in [A, B] groups so that every group sum S
   satisfies (S & mask) == 0 ? */
static bool feasible(ll mask) {
    if (n <= 100) {
        memset(dp2, 0, sizeof(dp2));
        dp2[0][0] = 1;
        for (int j = 1; j <= B; j++) {
            for (int i = j; i <= n; i++) {
                unsigned char v = 0;
                /* need at least one element per group: k >= j-1 */
                for (int k = j - 1; k < i; k++) {
                    if (dp2[j - 1][k] &&
                        ((pre[i] - pre[k]) & mask) == 0) {
                        v = 1;
                        break;
                    }
                }
                dp2[j][i] = v;
            }
        }
        for (int j = A; j <= B; j++) {
            if (dp2[j][n]) return true;
        }
        return false;
    }

    /* n > 100: by the official subtask constraints A == 1 here. */
    const int INF = n + 1;
    for (int i = 0; i <= n; i++) dp1[i] = INF;
    dp1[0] = 0;
    for (int i = 1; i <= n; i++) {
        int best = INF;
        for (int k = 0; k < i; k++) {
            int g = dp1[k];
            /* groups beyond B are useless; also prune non-improvements */
            if (g < B && g + 1 < best &&
                ((pre[i] - pre[k]) & mask) == 0) {
                best = g + 1;
            }
        }
        dp1[i] = best;
    }
    return dp1[n] <= B;
}

/* Minimum possible beauty for n_ sculptures with ages y[0..n_-1], using a
   number of groups in [A_, B_]. */
static ll solve(int n_, int A_, int B_, const ll *y) {
    n = n_;
    A = A_;
    B = B_;
    pre[0] = 0;
    for (int i = 1; i <= n; i++) pre[i] = pre[i - 1] + y[i - 1];

    ll total = pre[n];
    ll mask = 0; /* bits forced to 0 in every group sum */
    ll ans = 0;  /* bits decided to be 1 */
    if (total > 0) {
        int hb = 62;
        while (hb > 0 && ((total >> hb) & 1LL) == 0) hb--;
        for (int b = hb; b >= 0; b--) {
            ll nm = mask | (1LL << b); /* use 1LL: b can be >= 32 */
            if (feasible(nm)) {
                mask = nm;
            } else {
                ans |= (1LL << b);
            }
        }
    }
    return ans;
}

int main(void) {
    if (scanf("%d %d %d", &n, &A, &B) != 3) return 0;
    static ll y[MAXN + 5];
    for (int i = 0; i < n; i++) {
        if (scanf("%lld", &y[i]) != 1) return 0;
    }
    printf("%lld\n", solve(n, A, B, y));
    return 0;
}
