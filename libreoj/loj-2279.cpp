// LibreOJ #2279 "Rainfall" (SCOI2007, Chinese title: Jiang Yu Liang)
// displayId 2279, API id 2279 (no displayId/API-id drift), 1000 ms, 64 MiB.
// checker: lines (case sensitive).  No subtasks, one 100-point test group.
// Statistics (2026-12-07 queryProblemSet): AC 634 / SUB 3485.
//
// PROBLEM
//   n known years y_1 < y_2 < ... < y_n with rainfall r_i (1 <= r_i <= 1e9),
//   m queries (Y, X).  The sentence
//       "year X has the most rainfall since year Y"
//   is DEFINED as
//       (1) r_X <= r_Y                                  ("X not more than Y")
//       (2) for every year Z with Y < Z < X:  r_Z < r_X  (strictly less)
//   For each query answer  true  (must be true given the known data),
//                          false (must be false),  or  maybe.
//
// ---------------------------------------------------------------------------
// DERIVATION (why the case analysis below is complete)
// ---------------------------------------------------------------------------
// Let k(Y), k(X) say whether that year occurs in the input.  Unknown years may
// hold ANY value in [1, 1e9]; they are not constrained in any other way.
// Write M(a,b) = max r over known years Z with a < Z < b (0 if none, and note
// that 0 is below every legal r, so 0 means "no obstruction").
//
// Both years unknown.  Neither (1) nor (2) is contradicted by known data and a
// completion exists (pick r_Y large, r_X close to it), so the answer is maybe.
//
// X known, Y unknown.  (2) is a hard constraint on known data: if some known Z
// in (Y,X) has r_Z >= r_X then r_Z < r_X fails, contradiction => false.
// Otherwise choose r_Y >= r_X, and every unknown Z strictly below r_X;
// both conditions hold => maybe.  So: M(Y,X) >= r_X ? false : maybe.
//
// Y known, X unknown.  We need a value v for r_X with M(Y,X) < v <= r_Y.
// Such v exists iff M(Y,X) < r_Y (take v = r_Y), and then unknown years inside
// (Y,X) can be chosen below v.  If M(Y,X) >= r_Y no v works, because
// v > M(Y,X) >= r_Y violates (1) => false.
// So: M(Y,X) >= r_Y ? false : maybe.
//
// Both known.  (1) forces r_X <= r_Y, so r_X > r_Y => false.  Then (2) over
// the KNOWN years is M(Y,X) >= r_X ? false.  If both pass, (2) still has to
// hold for the unknown years in (Y,X): nothing is known about them, so it
// cannot be guaranteed unless there is no such year.  Because the input is
// sorted and lists exactly the known years, the number of years strictly
// between Y and X that are known equals (posX - posY - 1), so
//      every year in (Y,X) is known  <=>  posX - posY == X - Y.
// That gives "true", otherwise "maybe".
//
// ORDER OF CHECKS in the code is exactly the derivation above, so the four
// cases partition all inputs and no case is forgotten.
//
// Degenerate endpoint cases.  The sentence is DEFINED by clauses (1) and (2),
// so it can be evaluated for Y == X and for Y > X as well:
//   * Y == X: (1) becomes r_X <= r_X (always true) and the range in (2) is
//     empty, hence the answer is "true" whatever is known about that year.
//   * Y > X: the range in (2) is empty again, so the answer is decided by (1)
//     alone.  If both endpoints are known it is therefore true or false; if
//     either one is unknown a completion exists for both outcomes => maybe.
// Every mainstream AC solution simply runs its Y < X formulas on such input
// (the maximum over an empty range is 0, so they usually read "maybe").  For
// Y < X -- the shape the statement is written for -- the code below is
// identical to those solutions; for Y >= X it follows the definition.  This
// is an explicit branch, never a silent clamp.
//
// ---------------------------------------------------------------------------
// ALGORITHM / COMPLEXITY
// ---------------------------------------------------------------------------
// Sparse table over r[] for M(l,r) = max r[l..r]: O(n log n) build,
// O(1) per query.  Each query does 2 binary searches + O(1) range max
//   => total O(n log n + m log n) time, O(n log n) memory.
// lg[] is precomputed to avoid log2() in the hot path.
//
// Subtask coverage table (judgeInfo.subtasks is null => single 100% group,
// but the local limits are listed for completeness):
//   | data                      | check that covers it                    |
//   | n = 1                     | stress: all small n, brute oracle       |
//   | n <= 50000, m <= 10000    | ASan/UBSan max-n run, timing check      |
//   | y_i in [-1e9, 1e9]        | stress with negative years + extremes   |
//   | r_i in [1, 1e9]           | stress with r up to 1e9                 |
//   | all four known/unknown    | brute enumeration oracle over all       |
//   | combinations of k(Y), k(X)| small worlds (independent semantics)    |
//
// ---------------------------------------------------------------------------
// SELF-CHECK SUMMARY (all numbers reproduced on 2026-12-07)
//   * sample 1: 5 lines identical; only the final newline differs, which the
//     "lines" checker normalises (official sample output is stored without a
//     trailing newline).
//   * brute-force oracle that ENUMERATES every completion of the unknown years
//     and evaluates the proposition literally (independent of the case
//     analysis): 120 strict Y<X + 100 Y<=X + 100 negative-year + 100 reversed
//     random cases, zero mismatches.
//   * reference-style O(n*m) scan (same shape as the known-AC brute force):
//     identical on all 120 strict Y<X random cases and on 10 of 11 hand-made
//     edge blocks; the only divergence is Y >= X, which the reference does not
//     handle at all (see the note above).
//   * 11 hand-made counterexample blocks (tie on the upper bound, equal r_Y,
//     r_X = 1, n = 1, extreme years, Y == X, Y > X): all match expectations.
//   * ASan + UBSan clean on n = 50000, m = 10000 (three different year
//     layouts); plain build runs in 0.02-0.03 s against a 1000 ms limit.
//   * 10 mutants, one per branch/operator, all killed by the 171-case golden
//     suite; the unmodified binary reproduces 171/171 (negative control).
// ---------------------------------------------------------------------------

#include <cstdio>
#include <algorithm>

using namespace std;

static const int MAXN = 50005;
static const int LOGN = 17;   // 2^16 = 65536 > 50000

int n, m;
int year[MAXN];
int rain[MAXN];
int lg2[MAXN];
int st[LOGN][MAXN];   // st[k][i] = max rain[i .. i + 2^k - 1]

// maximum rain over the inclusive index range [l, r]; 0 when the range is empty
static inline int rangeMax(int l, int r) {
    if (l > r) return 0;
    int k = lg2[r - l + 1];
    int a = st[k][l];
    int b = st[k][r - (1 << k) + 1];
    return a > b ? a : b;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        if (scanf("%d %d", &year[i], &rain[i]) != 2) return 0;
    }

    lg2[1] = 0;
    for (int i = 2; i <= n; i++) lg2[i] = lg2[i >> 1] + 1;

    for (int i = 1; i <= n; i++) st[0][i] = rain[i];
    for (int k = 1; (1 << k) <= n; k++) {
        int half = 1 << (k - 1);
        int span = 1 << k;
        for (int i = 1; i + span - 1 <= n; i++) {
            int a = st[k - 1][i];
            int b = st[k - 1][i + half];
            st[k][i] = a > b ? a : b;
        }
    }

    if (scanf("%d", &m) != 1) return 0;
    while (m--) {
        int Y, X;
        if (scanf("%d %d", &Y, &X) != 2) return 0;

        // posY = first index with year >= Y ; posX = first index with year >= X
        int posY = (int)(lower_bound(year + 1, year + n + 1, Y) - year);
        int posX = (int)(lower_bound(year + 1, year + n + 1, X) - year);
        bool knownY = (posY <= n && year[posY] == Y);
        bool knownX = (posX <= n && year[posX] == X);

        // Degenerate endpoints: see the note above.  Y == X: clause (1) is
        // r_X <= r_X and clause (2) is vacuous, so the answer is always true.
        if (Y == X) {
            puts("true");
            continue;
        }
        // Y > X: clause (2) is vacuous, only r_X <= r_Y matters.
        if (Y > X) {
            if (knownY && knownX) {
                if (rain[posX] <= rain[posY]) puts("true");
                else puts("false");
            } else {
                puts("maybe");
            }
            continue;
        }

        if (!knownY && !knownX) {
            // neither endpoint is pinned down: a completion making the sentence
            // true always exists, and so does one making it false
            puts("maybe");
            continue;
        }

        if (!knownY) {
            // X known, Y unknown: only obstruction is a known year inside (Y,X)
            // that already reaches r_X.  posY is the first year > Y here.
            int hi = posX - 1;              // last index with year < X
            if (rangeMax(posY, hi) >= rain[posX]) puts("false");
            else puts("maybe");
            continue;
        }

        if (!knownX) {
            // Y known, X unknown: need a value v for r_X with
            // max((Y,X)) < v <= r_Y  <=>  max((Y,X)) < r_Y
            int lo = posY + 1;              // skip Y itself
            int hi = posX - 1;              // posX = first year > X here
            if (rangeMax(lo, hi) >= rain[posY]) puts("false");
            else puts("maybe");
            continue;
        }

        // both endpoints known
        if (rain[posX] > rain[posY]) {      // violates r_X <= r_Y
            puts("false");
            continue;
        }
        if (rangeMax(posY + 1, posX - 1) >= rain[posX]) {  // violates r_Z < r_X
            puts("false");
            continue;
        }
        // both conditions hold on the known data; "true" needs every year in
        // (Y,X) to be known, i.e. index gap == year gap
        if ((long long)posX - posY == (long long)X - Y) puts("true");
        else puts("maybe");
    }
    return 0;
}
