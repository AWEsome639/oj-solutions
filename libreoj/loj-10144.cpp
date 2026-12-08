// LibreOJ 10144  "Pet Adoption Home"  (original: HNOI 2004)
// displayId = 10144, API id = 10144
// Tags: balanced BST / HNOI / before 2000.  Time 1000 ms, memory 512 MiB.
//
// ---------------------------------------------------------------------------
// Problem restatement.
// Events arrive in chronological order.  Each event is (t, v):
//   t = 0 -> a pet with characteristic value v arrives;
//   t = 1 -> an adopter who wants value v arrives.
// The waiting pool always contains unmatched arrivals of exactly one kind
// (this is guaranteed by the statement).  When an arrival of the other kind
// comes, it is matched with the waiting value closest to v; on a tie between
// v-d and v+d it takes the smaller value (v-d).  The dissatisfaction of a
// match between values v and u is |v-u|.  Output sum of all dissatisfaction
// values, modulo 10^6.
//
// ---------------------------------------------------------------------------
// Algorithm.
// Keep the waiting values in an ordered set S (std::set<int>), together with
// the kind currently waiting (kind = -1 when S is empty).
//   * S empty          : insert v, kind = t.
//   * t == kind        : insert v (same kind queues behind).
//   * t != kind        : v is matched now.  Let it = S.lower_bound(v).
//                        The closest element of a sorted set to v is either
//                        *it (smallest element >= v) or its predecessor
//                        (largest element < v); if *it == v the distance is 0
//                        and it is optimal.  So compare exactly these two.
//                        On equal distance take the predecessor (smaller
//                        value), which is the required tie-break.
//                        Add |v-u|, erase u; if S becomes empty, kind = -1.
//
// Why this is exactly the process described by the statement:
//   Invariant: S = set of unmatched arrivals, all of one kind.
//     Base: initially empty.  Step: same kind -> insert, invariant holds;
//     other kind -> remove exactly one element, the rest keep the same kind;
//     empty pool -> new element defines the kind.  QED.
//   The choice rule is implemented by the predecessor/successor comparison:
//   for a sorted set every element other than the predecessor and successor
//   of lower_bound(v) is at least as far from v as one of those two, and the
//   predecessor is the smaller of the two candidates, so "distance, then
//   smaller value" is precisely the stated rule.
//
// Complexity: O(n log n) time, O(n) memory (the pool never exceeds n, the
// statement even bounds it by 10^4).
//
// Numeric ranges: v < 2^31, so v fits in int.  A single difference is below
// 2^31, and the total is at most n * (2^31 - 1) < 8*10^4 * 2.15*10^9
// ~ 1.72*10^14, which needs (and uses) a 64-bit accumulator.  All terms are
// non-negative, so reducing modulo 10^6 once at the end is equivalent to
// reducing after every addition.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <set>

int main() {
    int n;
    if (std::scanf("%d", &n) != 1) return 0;

    std::set<int> pool;          // characteristic values currently waiting
    int kind = -1;               // 0 = pets waiting, 1 = adopters waiting, -1 = empty
    long long total = 0;         // sum of dissatisfaction, at most ~1.72e14

    for (int i = 0; i < n; ++i) {
        int t;
        long long v;
        if (std::scanf("%d %lld", &t, &v) != 2) break;

        if (pool.empty()) {
            kind = t;
            pool.insert(static_cast<int>(v));
            continue;
        }
        if (t == kind) {
            pool.insert(static_cast<int>(v));
            continue;
        }

        // Opposite kind: match v with the closest waiting value.
        std::set<int>::iterator it = pool.lower_bound(static_cast<int>(v));
        std::set<int>::iterator chosen;
        if (it == pool.end()) {
            chosen = it;
            --chosen;                        // only a predecessor exists
        } else if (it == pool.begin()) {
            chosen = it;                     // only a successor exists
        } else {
            std::set<int>::iterator pre = it;
            --pre;
            long long dist_pre = v - *pre;   // > 0
            long long dist_it = static_cast<long long>(*it) - v;
            // Strict "less or equal" keeps the smaller value on a tie.
            chosen = (dist_pre <= dist_it) ? pre : it;
        }

        long long u = *chosen;
        total += (v >= u) ? (v - u) : (u - v);
        pool.erase(chosen);
        if (pool.empty()) kind = -1;
    }

    std::printf("%lld\n", total % 1000000LL);
    return 0;
}
