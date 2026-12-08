// ===========================================================================
// LOJ 2141  "SHOI 2017" Final Exams
// ---------------------------------------------------------------------------
// Problem (full text in work/easy/loj2141_statement.md).
//   n students; student i wants ALL m course results no later than day t_i.
//   Course j is originally scheduled to publish on day b_j.
//   If T = the last publication day, student i is unhappy by C per day of
//   max(0, T - t_i).  Two operations, usable any number of times:
//     op1  move some teachers from course X to course Y:
//          X is postponed by 1 day, Y is advanced by 1 day, cost A.
//     op2  add teachers to course Z: Z is advanced by 1 day, cost B.
//   Minimise  (student unhappiness) + (operation cost).
//   Constraints (subtask table in the statement):
//     n, m <= 1e5, t_i, b_i <= 1e5, 0 <= A, B <= 1e5,
//     0 <= C <= 1e5 normally, C = 1e16 in subtasks 13/14.
//   judgeInfo: timeLimit 1000 ms, memoryLimit 512 MiB, checker "lines",
//   there is NO fileIo field => standard stdin/stdout (rule 385 checked).
//
// Why this problem was chosen (ledger + API, not other sites):
//   ledger grep "loj-2141" -> no hit; work/easy/loj-2141.cpp -> absent;
//   api.loj.ac querySubmission(problemId=2141, submitter=Andrew_Oscar)
//   -> {"submissions":[]}   (never submitted, rule 387)
//   accepted/submitted = 466/1409 = 33.1 %, submissions 1409 >= 250,
//   tags are "greedy / binary search / SHOI" (no bad tag, rule 366).
//   Here displayId == API id == 2141 (rule 367).
//
// ---------------------------------------------------------------------------
// MODEL AND PROOF.
//
// Let c_j be the final publication day of course j and T = max_j c_j.
// Fact 0.  The student cost depends only on T:
//          SC(T) = C * sum_i max(0, T - t_i).
//          (student i is done on day T and waits T - t_i days when T > t_i)
//
// Lemma 1 (cost of a fixed final vector c).  Define
//          P = sum_j max(0, c_j - b_j)   (days pushed later)
//          D = sum_j max(0, b_j - c_j)   (days pulled earlier)
//        then  #op2 = D - P  and  #op1 = P, hence
//          ops(c) = A*P + B*(D-P),   feasible iff 0 <= P <= D.
//   Proof.  op2 lowers the total sum of days by exactly 1, op1 keeps it
//   unchanged, so sum_j (c_j - b_j) = -#op2, i.e. P - D = -#op2.  Every
//   single day of "pulled earlier" must be created either by op2 or by the
//   Y-side of an op1; every day of "pushed later" is exactly the X-side of an
//   op1, so #op1 = P and #op1 <= D is necessary.  Sufficiency: pair each +1
//   with an unused -1 of another course (a pure cycle is a no-op and never
//   helps); one can order the pairs so that no intermediate value exceeds T
//   (use a course that still has to come down as the Y side).           QED
//
// Lemma 2 (bounds for a fixed T, i.e. all c_j <= T).
//          D >= X(T) := sum_{b_j > T} (b_j - T)
//          P <= Y(T) := sum_{b_j < T} (T - b_j)
//   Proof.  For b_j > T we have c_j <= T, so c_j - b_j <= T - b_j, giving at
//   least (b_j - T) units of D from that course.  For b_j >= T the course can
//   only be pushed later if c_j > T, impossible, so it contributes nothing to
//   P; for b_j < T at most (T - b_j) units of pushing.               QED
//
// Lemma 3 (optimal ops cost for a fixed T).
//   (a) A >= B :  ops(T) = B * X.
//       Proof.  ops = B*D + (A-B)*P >= B*D >= B*X since D >= X and A >= B,
//       P >= 0.  Equality with c_j = min(b_j, T) (P = 0, D = X).     QED
//   (b) A <  B :  ops(T) = A*u + B*(X - u),  u = min(X, Y).
//       Proof.  ops = B*D - (B-A)*P.  For D >= X: if D <= Y then
//       cost(D) = B*D - (B-A)*D = A*D is non-decreasing, so D = X; if D > Y
//       then cost = B*D - (B-A)*Y is increasing in D, so D = X again.
//       With D = X, cost = B*X - (B-A)*P is decreasing in P, and P <= Y,
//       P <= D = X give P = min(X, Y).  Achievable: start from
//       c_j = min(b_j, T) (this realises D = X, P = 0) and additionally push
//       min(X,Y) days among the courses with b_j < T (each at most up to T);
//       this raises P by that amount, keeps D = X, and the op1 count P never
//       exceeds D.                                                   QED
//
//   Also D = X is the best choice in both cases (see (b) for the only
//   non-obvious step; in (a) ops grows with D at rate B > 0).
//
// Theorem.  answer = min over T in [1, max_b] of
//             C*SC(T) + [ A >= B ? B*X(T) : A*min(X,Y)+B*(X-min(X,Y)) ].
//   Proof.  Any solution has T = max c_j <= max_b (a publication day above
//   max_b can be cancelled: it only costs A and increases SC, so T = max_b
//   with no ops is never worse).  For each T Lemma 1-3 give the exact minimum
//   over all c with max c = T; the construction in Lemma 3 realises max c = T
//   whenever 1 <= T <= max_b (if T < max_b some course is pulled down to T,
//   if T = max_b nothing is pulled).  Taking the minimum over T is exact. QED
//
// Where to look for T (this cost me one wrong draft, see below).
//   As a function of the real variable T, cost(T) is piecewise linear.  Its
//   breakpoints are:
//     - every t_i       (SC changes slope),
//     - every b_j       (X and Y change slope),
//     - the crossing of X and Y (only when A < B).  X is non-increasing and
//       Y is non-decreasing, so X - Y is non-increasing and the crossing is
//       unique; there cost = B*X - (B-A)*min(X,Y) has a CONVEX kink, which
//       may be an interior minimum.  The breakpoint set {t_i} u {b_j} alone is
//       NOT sufficient: with A=3, B=1e9, C=100, t={1}, b={1,1,5} the optimum
//       is T=3 (206) while the pure-breakpoint set {1,5} gives 400.
//   A linear piece takes its minimum at an endpoint, so over the integer
//   domain it suffices to test: 1, max_b, every t_i / b_j in [1,max_b], and
//   both integers adjacent to the crossing.  The crossing is found with a
//   binary search on the monotone predicate X(T) <= Y(T).
//   (Looping T = 1..max_b would also pass, but max_b is only bounded by the
//   statement's 1e5; the breakpoint version does not depend on that range.)
//
// Complexity:  sorting O((n+m) log(n+m)); O(n+m) candidate evaluations, each
//   O(log n + log m); crossing search O(log(max_b) * (log n + log m)).
//   Memory O(n+m).
//
// Subtask coverage (from the statement's table):
//   1-2    A=B=1e9, C<=100      -> A>=B branch, ops = B*X; B*X <= 1e5*1e10
//                                  would overflow ll, i128 is used.
//   3-4    B=1e9, A,C<=100      -> A<B branch, op1 used up to min(X,Y).
//   5-8    B<=A<=100            -> A>=B branch.
//   9-12   A,B,C<=100           -> general branch, tiny values.
//   13-14  C=1e16               -> C*SC <= 1e16*1e10 = 1e26, i128 (below).
//   15-20  A,B,C<=1e5, n,m=1e5  -> general branch, max X=Y=1e10 fits ll; all
//                                  products are done in i128.
// Endpoint checks of the closed formula (rule 6):
//   T = 1      : SC = 0, X = sum(b_j)-m, Y = 0  -> ops = B*X (both branches
//                give B*X because u = min(X,0) = 0).
//   T = max_b  : X = 0, Y = sum(max_b-b_j)       -> ops = 0, answer candidate
//                = C*SC(max_b) (no operation at all).
//   Sample 1 (A=B=100, C=2, t={5,1,2,3}, b={1,1,2,3,3}): T=3 gives
//     SC = 2+1 = 3, X = 0 -> 6.  Matches.
//   Sample 2 (A=3, B=5, C=4, t={1,1,4,7,8}, b={2,3,3,1,8,2}): T=3 gives
//     SC = 2+2 = 4 -> 16; X = 8-3 = 5, Y = (3-2)+(3-1)+(3-2) = 4,
//     A<B -> 3*4 + 5*(5-4) = 17; total 33.  Matches.
//
// Overflow (rules 7/10): no clamps anywhere.  X, Y <= m*max_b <= 1e10 fit in
//   long long; every product and every comparison is done in __int128, whose
//   range 1.7e38 covers C*SC <= 1e26 and A*X <= 1e19.  The printed answer is
//   at most B*X(1) <= 1e5 * 1e10 = 1e15, but it is printed via __int128 so no
//   assumption about the magnitude is baked in.
//
// Self-made counterexamples (rule 356), all checked against an independent
//   Dijkstra-over-day-vectors oracle (/tmp/loj2141t/brute.py):
//   CX1  A=1 B=10 C=100, n=1 t={1}, m=4 b={1,2,100,100}.
//        At T=2: X=196, Y=1.  A naive "ops = min(A,B)*X" answers 196 (+100
//        student = 296) but only ONE day of op1 is possible (Y=1), the other
//        195 days cost B each: 1 + 1950 = 1951 (+100 = 2051).  The true
//        optimum is T=1: 1990 (Y=0, all 199 days at B).
//   CX2  A=1 B=100 C=1000, n=1 t={5}, m=2 b={1,100}.
//        "always op2" -> T=5: 95*100 = 9500 (or T=1: 9900); correct is
//        T=5: Y=4, 4*1 + 91*100 = 9104.
//   CX3  A=B=1 C=0, n=1 t={1}, m=1 b={100}: optimum T=max_b=100 costs 0;
//        an implementation that only loops T up to max(t) returns 99.
//   CX4  A=3 B=1e9 C=100, n=1 t={1}, m=3 b={1,1,5}: optimum T=3 = 206,
//        which is the X=Y crossing kink; breakpoint-only candidates give 400.
//        This is the counterexample the random oracle test caught first.
//   CX5  n=m=1e5, t_i=1, b_i=1e5, C=1e16: C*SC(max_b) = 1e26; a long long
//        implementation overflows into a negative number and "wins" falsely.
// ===========================================================================
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

typedef long long i64;
typedef __int128 i128;

static const int MAXN = 100005;

static int tDead[MAXN];
static int bDay[MAXN];
static i64 preT[MAXN + 1];
static i64 preB[MAXN + 1];

static void printI128(i128 x) {
    if (x == 0) { putchar('0'); return; }
    if (x < 0) { putchar('-'); x = -x; }
    char buf[64];
    int len = 0;
    while (x > 0) {
        buf[len++] = (char)('0' + (int)(x % 10));
        x /= 10;
    }
    while (len > 0) putchar(buf[--len]);
}

int main(void) {
    i64 A, B, C;
    if (scanf("%lld %lld %lld", &A, &B, &C) != 3) return 1;
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 1;
    // Out-of-contract input: fail loudly instead of clamping (rule 7).
    if (n < 1 || n > MAXN - 1 || m < 1 || m > MAXN - 1) return 1;
    if (A < 0 || B < 0 || C < 0) return 1;
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &tDead[i]) != 1) return 1;
        if (tDead[i] < 1) return 1;
    }
    for (int i = 0; i < m; i++) {
        if (scanf("%d", &bDay[i]) != 1) return 1;
        if (bDay[i] < 1) return 1;
    }

    sort(tDead, tDead + n);
    sort(bDay, bDay + m);
    preT[0] = 0;
    for (int i = 0; i < n; i++) preT[i + 1] = preT[i] + tDead[i];
    preB[0] = 0;
    for (int i = 0; i < m; i++) preB[i + 1] = preB[i] + bDay[i];

    const int maxB = bDay[m - 1];

    // X(T) = sum_{b_j > T} (b_j - T),  Y(T) = sum_{b_j < T} (T - b_j).
    // Both are monotone in T, so X - Y is non-increasing.
    auto calcXY = [&](int T, i128 &X, i128 &Y) {
        int bl = (int)(lower_bound(bDay, bDay + m, T) - bDay);   // b < T
        int bu = (int)(upper_bound(bDay, bDay + m, T) - bDay);   // b <= T
        X = (i128)(preB[m] - preB[bu]) - (i128)T * (m - bu);
        Y = (i128)T * bl - (i128)preB[bl];
    };

    // Locate the unique crossing of X and Y: smallest integer T in [1,maxB]
    // with X(T) <= Y(T).  If the predicate is false everywhere, lo == maxB,
    // and only the harmless endpoint maxB is added below.
    int lo = 1, hi = maxB;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        i128 x = 0, y = 0;
        calcXY(mid, x, y);
        if (x <= y) hi = mid; else lo = mid + 1;
    }
    const int Tcross = lo;

    // Candidate final days: interval ends, every breakpoint, crossing +- 1.
    vector<int> cand;
    cand.reserve((size_t)n + (size_t)m + 6);
    cand.push_back(1);
    cand.push_back(maxB);
    for (int i = 0; i < m; i++) cand.push_back(bDay[i]);
    for (int i = 0; i < n; i++)
        if (tDead[i] <= maxB) cand.push_back(tDead[i]);
    for (int dt = -1; dt <= 1; dt++) {
        int T = Tcross + dt;
        if (T >= 1 && T <= maxB) cand.push_back(T);
    }
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());

    i128 best = 0;
    bool have = false;
    for (size_t ci = 0; ci < cand.size(); ci++) {
        const int T = cand[ci];
        if (T < 1 || T > maxB) continue;          // filtered, not clamped

        // SC(T) = sum_{t_i < T} (T - t_i)
        int ct = (int)(lower_bound(tDead, tDead + n, T) - tDead);
        i128 SC = (i128)T * ct - (i128)preT[ct];

        i128 X = 0, Y = 0;
        calcXY(T, X, Y);

        i128 ops;
        if (A >= B) {
            ops = (i128)B * X;
        } else {
            i128 u = (X < Y) ? X : Y;
            ops = (i128)A * u + (i128)B * (X - u);
        }
        i128 total = (i128)C * SC + ops;
        if (!have || total < best) { best = total; have = true; }
    }

    printI128(best);
    putchar('\n');
    return 0;
}
