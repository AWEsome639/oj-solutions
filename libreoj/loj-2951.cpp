// LibreOJ #2951 "NOIP2018" Currency System (money system)
// displayId = 2951, API id = 2951.  ac 554 / sub 1508 = 36.7%.
// tags: file IO, DP, knapsack DP, NOIP, 2018.  (Traditional, checker=lines)
//
// ---------------------------------------------------------------------------
// 0. Problem
//    Given n denominations a[1..n] (unlimited copies of each), find the smallest
//    m such that some m denominations are *equivalent* to them: for every
//    non-negative integer x, x is representable by one system iff by the other.
//
// 1. Notation
//    S(A) = { sum_i t_i*a_i : t_i >= 0 } (0 included: all t_i = 0).
//    Then "equivalent" <==> S(A) = S(B), and S(A) is a submonoid of (N,+).
//
// 2. Theorem (the minimal generating set is unique)
//    Call c in A *reducible* if c in S(A\{c}), otherwise *irreducible*.
//    Then every equivalent system B must contain each irreducible element as an
//    element of B, and the irreducible elements generate S(A).  Hence
//    m = #{ c in A : c is irreducible }.
//
// 2.1 Lemma 1: every irreducible element of S lies in any generating set.
//     Define x in S\{0} irreducible if x cannot be written as y+z with
//     y,z in S, y,z > 0.  Let B generate S and take irreducible x.
//     x = sum_{b in B} t_b*b, t_b >= 0.  If sum_b t_b >= 2, split that sum into
//     two groups with a non-zero coefficient each: x = y+z with y,z in S and
//     y,z > 0, contradiction.  So sum_b t_b = 1, i.e. x = b for some b in B.
//     => |B| >= #irreducible elements of S.
//
// 2.2 Lemma 2: c in A is irreducible in S <==> c not in S(A\{c}).
//     (=>) If c = sum of >=2 coins (none equal to c, all positive), then
//          c = (first coin) + (sum of the rest) with both positive elements of S,
//          so c is reducible in S.
//     (<==) If c = y+z, y,z in S positive, then y,z < c.  Expanding y and z into
//          sums of denominations uses only coins <= y < c or <= z < c, so the
//          expansion never uses c and c in S(A\{c}).
//     The two statements are complementary, hence equivalent.
//
// 2.3 Lemma 3: the irreducible elements of S generate S.
//     Induction on x in S, x > 0.  If x is not irreducible, x = y+z with
//     y,z in S, 0 < y,z < x; by induction y and z are in the span of the
//     irreducible ones, hence so is x.  The smallest positive element of S is
//     irreducible (it cannot be split into two smaller positive elements), so
//     the induction starts.  Combined with 2.1/2.2: m = #{c in A : c not in
//     S(A\{c})}.  QED.
//
// 3. Algorithm (unbounded knapsack decides "representable by smaller coins")
//    Sort a ascending.  Keep reach[0..mx]: reach[x] = x is representable as a
//    non-negative combination of the *accepted* (irreducible) coins seen so far.
//    For each c in ascending order:
//       if reach[c] is true  -> c is a combination of accepted coins -> reduce;
//       else                 -> c is irreducible: ans++, then add coin c to the
//                               knapsack: for v = c..mx: reach[v] |= reach[v-c].
//    Why reach[c] is exactly "c in S(A\{c})" (the key invariant):
//       * When c is processed, every coin < c was processed earlier.  A skipped
//         (reducible) coin was already representable by the then-accepted coins,
//         and the accepted set only grows; hence every coin < c lies in the span
//         of the current accepted set.
//       * So c in S(A\{c}) <==> c in span(accepted) <==> reach[c].
//         (<=) is trivial; (=>) any representation of c uses only coins < c and
//         each of them can be replaced by a combination of accepted coins.
//    Skipped coins never enter the knapsack, which is safe: every reducible coin
//    is a sum of smaller coins, and by induction only irreducible coins are
//    needed as "seeds".
//
// 4. Complexity
//    O(n log n + n*mx) time, O(mx) space; mx <= 2.5e4, n <= 100, T <= 20,
//    so at most 20*100*25000 = 5e7 byte writes.  No floating point, no modulus,
//    no modular inverse (rules 378/379 are not involved).
//
// 5. Boundary cases checked by hand
//    n = 1                 -> answer 1 (the only coin is irreducible).
//    min coin = 1          -> 1 is irreducible, then every other coin is a sum
//                             of 1's -> answer 1.
//    {2,4}                 -> 4 = 2+2 reducible -> 1.
//    {6,9,12}              -> 12 = 6+6 reducible -> 2 (12 is not a multiple of 9).
//    {4,6,9,19}            -> 19 = 4+6+9 (three terms!) reducible -> 3; a solver
//                             that only checks sums of exactly two coins fails.
//
// 6. File IO (this is a LOJ fileIo task: money.in / money.out)
//    Redirect only when money.in really exists in the current directory, so the
//    official samples (fed through stdin) also work.  Same guard style as the
//    already-ACcepted work/easy/loj-4001.cpp and loj-4334.cpp on LOJ.
//
// 7. Old draft note (rule 381)
//    work/uoj/uoj-437.cpp is an AC submission of the same problem on UOJ.  Per
//    "already solved is judged on LOJ only", LOJ #2951 is still unsolved.  This
//    file is an independent rewrite (LOJ file IO guard + self-contained proof +
//    own test harness); that draft was not copied.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <algorithm>
#include <vector>

int main() {
    // LOJ fileIo: money.in / money.out.  Redirect only if the file exists so
    // that the official samples can be run through stdin locally.
    if (FILE *f = fopen("money.in", "r")) {
        fclose(f);
        freopen("money.in", "r", stdin);
        freopen("money.out", "w", stdout);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        std::vector<int> a(n);
        int mx = 0;
        for (int i = 0; i < n; ++i) {
            scanf("%d", &a[i]);
            if (a[i] > mx) mx = a[i];
        }
        std::sort(a.begin(), a.end());
        std::vector<char> reach(mx + 1, 0);
        reach[0] = 1;
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            int c = a[i];
            if (reach[c]) continue;   // c is a combination of smaller coins
            ++ans;                    // c is irreducible, keep it
            for (int v = c; v <= mx; ++v)
                if (reach[v - c]) reach[v] = 1;
        }
        printf("%d\n", ans);
    }
    return 0;
}
