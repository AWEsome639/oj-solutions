// LOJ 2758 - "JOI 2014 Final" Baumkuchen (ring cake)
// ---------------------------------------------------------------------------
// Problem: a ring is split by N pre-cut notches into N arcs A[0..N-1], where
// A[i] is the arc between notch i and notch i+1.  We must cut at exactly 3
// notches, producing 3 non-empty consecutive arcs, and maximise the size of
// the smallest arc.
//
// Algorithm: binary search the answer x, then test whether the ring can be
// cut into 3 arcs each of size at least x.
//
// Test(x): duplicate the ring (a[i+N] = a[i]) and build prefix sums
// pre[0..2N], pre[t] = a[0] + ... + a[t-1].  Any 3-cut partition is described
// by i < j < k < i+N with 0 <= i < N; the arcs are [i,j), [j,k), [k,i+N) and
// their sizes are pre[j]-pre[i], pre[k]-pre[j], pre[i+N]-pre[k].
//
// For a fixed i, let j be the smallest index with pre[j]-pre[i] >= x and then
// let k be the smallest index with pre[k]-pre[j] >= x.  This choice is optimal
// for that i:
//   * every triple (j',k') that works for i has j' >= j, and pre is strictly
//     increasing (all A[i] >= 1), so the smallest feasible k for j is <= k';
//     hence the last arc pre[i+N]-pre[k] is at least pre[i+N]-pre[k'] >= x;
//   * for a fixed j, a smaller k always leaves a larger last arc.
// So x is feasible iff some start i survives this greedy check.
//
// Both "smallest j" and "smallest k" are non-decreasing as i grows (the
// targets pre[i]+x and pre[j]+x only increase, and pre is strictly
// increasing), therefore two monotone pointers make one test O(N).
// Total time O(N log(sum A)), memory O(N).  sum A <= 1e5 * 1e9 = 1e14, so
// every prefix sum fits in a signed 64-bit integer.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <vector>

static int n;
static std::vector<long long> pre;  // pre[t] = a[0] + ... + a[t-1], t in [0, 2n]

// Can the ring be cut into 3 non-empty arcs of size at least x?
static bool feasible(long long x) {
    int j = 1;  // smallest end of the first arc for the current start
    int k = 2;  // smallest end of the second arc for the current start
    for (int i = 0; i < n; ++i) {
        if (j <= i) j = i + 1;
        while (j <= i + n && pre[j] - pre[i] < x) ++j;
        if (j > i + n) return false;  // whole cake < x; unreachable for x <= total
        if (k <= j) k = j + 1;
        while (k <= i + n && pre[k] - pre[j] < x) ++k;
        // last arc = pre[i+n] - pre[k]; it must also be at least x
        if (k <= i + n && pre[i + n] - pre[k] >= x) return true;
    }
    return false;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    std::vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (scanf("%lld", &v) != 1) return 0;
        a[i] = v;
    }
    pre.assign(2 * n + 1, 0);
    for (int i = 0; i < 2 * n; ++i) pre[i + 1] = pre[i] + a[i % n];

    long long total = pre[n];
    long long lo = 0;                 // feasible (three cuts always exist)
    long long hi = total / 3 + 1;     // infeasible: 3 * hi > total
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid;
    }
    printf("%lld\n", lo);
    return 0;
}
