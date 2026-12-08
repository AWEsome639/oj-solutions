/*
 * UOJ #206  【APIO2016】Gap
 *
 * Submission form: FUNCTION-ONLY (interactive / grader style).
 * The judge supplies "gap.h" and links its own grader:
 *     void MinMax(long long s, long long t, long long *mn, long long *mx);
 * We must implement:
 *     long long findGap(int T, int N);
 * Do NOT write main().  Do NOT read from stdin.
 *
 * MinMax(s,t,mn,mx): mn/mx = smallest / largest element of the sequence that
 * lies in [s,t]; both are -1 if the range holds no element.  Requires s <= t.
 *
 * Cost model: T = 1 -> every call costs 1, budget M <= (N+1)/2.
 *             T = 2 -> a call on a range holding k elements costs k+1,
 *                      budget M <= 3N.
 *
 * Subtask 1 idea: peel the sequence from both ends.  After the first query
 * every call MinMax(lo+1, hi-1) hands back the smallest still-unknown element
 * and the largest still-unknown element, i.e. two new values per query, so
 * ceil(N/2) <= (N+1)/2 queries reconstruct the whole sequence and the answer
 * is the largest adjacent difference.
 *
 * Subtask 2 idea: the first query gives a1 = a_1 and aN = a_N.  The answer is
 * at least d = ceil((aN-a1)/(N-1)) (average of the N-1 gaps), so a gap whose
 * two endpoints sit in one block of length d is strictly smaller than the
 * answer and can be ignored.  Query the blocks [a1+i*d, a1+(i+1)*d-1]; only
 * the jump "min of this non-empty block - max of the previous non-empty
 * block" matters.  The number of blocks B satisfies B <= N-1 (and in the one
 * degenerate case span == (N-1)*d the single-element last block is handled
 * without a query), so the cost is (N+1) + (N + B) <= 3N.
 */

#include "gap.h"

#include <algorithm>
#include <vector>

namespace {

const long long kLimit = 1000000000000000000LL; /* 0 <= a_i <= 10^18 */

/* ------------------------------ T = 1 ------------------------------ */
long long solveSubtask1(int N)
{
    std::vector<long long> a;
    a.reserve(static_cast<size_t>(N));

    long long lo = 0, hi = 0;
    MinMax(0, kLimit, &lo, &hi); /* lo = a_1, hi = a_N */
    a.push_back(lo);
    a.push_back(hi);

    while (static_cast<int>(a.size()) < N && hi - lo >= 2) {
        long long mn = -1, mx = -1;
        MinMax(lo + 1, hi - 1, &mn, &mx);
        if (mn == -1) break; /* nothing unknown remains in the open interval */
        a.push_back(mn);
        if (mx != mn) a.push_back(mx);
        lo = mn;
        hi = mx;
    }

    std::sort(a.begin(), a.end());
    long long best = 0;
    for (size_t i = 1; i < a.size(); ++i) {
        long long g = a[i] - a[i - 1];
        if (g > best) best = g;
    }
    return best;
}

/* ------------------------------ T = 2 ------------------------------ */
long long solveSubtask2(int N)
{
    long long a1 = 0, aN = 0;
    MinMax(0, kLimit, &a1, &aN); /* a1 = a_1, aN = a_N */

    const long long d = (aN - a1 + (N - 2)) / (N - 1); /* ceil(span/(N-1)) */

    long long best = d; /* the answer is always at least d */
    long long prevMax = 0;
    bool havePrev = false;

    for (long long l = a1; l <= aN;) {
        if (l == aN) { /* lone last element: known already, save a query */
            if (havePrev && aN - prevMax > best) best = aN - prevMax;
            break;
        }
        long long r = l + d - 1;
        if (r > aN) r = aN;

        long long mn = -1, mx = -1;
        MinMax(l, r, &mn, &mx);

        if (mn != -1) {
            if (havePrev && mn - prevMax > best) best = mn - prevMax;
            prevMax = mx;
            havePrev = true;
        }
        l = r + 1;
    }
    return best;
}

} /* namespace */

long long findGap(int T, int N)
{
    if (T == 1) return solveSubtask1(N);
    return solveSubtask2(N);
}
