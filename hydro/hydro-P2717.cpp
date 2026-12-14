// Hydro pid: luogu-P2717  "Winter Homework"
//
// Task: given n positive integers a[1..n] and k, count the contiguous
// subarrays whose arithmetic mean is >= k.  n <= 1e5, 1 <= a[i], k <= 1e4.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Shift every element by k:  b[i] = a[i] - k,  and let S[0] = 0,
// S[i] = b[1] + ... + b[i]  (S is the prefix sum of the shifted sequence).
//
// For a subarray [l, r] (1 <= l <= r <= n) with P[i] = a[1] + ... + a[i]:
//
//   mean(l..r) >= k
//     <=> (P[r] - P[l-1]) / (r - l + 1) >= k
//     <=> P[r] - P[l-1] >= k * (r - l + 1)          (positive denominator)
//     <=> (P[r] - k*r) - (P[l-1] - k*(l-1)) >= 0
//     <=> S[r] - S[l-1] >= 0
//     <=> S[r] >= S[l-1].
//
// So the answer is exactly the number of index pairs 0 <= i < j <= n with
// S[j] >= S[i]:  a pure "count pairs" problem on the n+1 prefix values.
//
// ---------------------------------------------------------------------------
// Counting pairs, O(n log n)
// ---------------------------------------------------------------------------
// Use a bottom-up (iterative) merge sort.  At every pass the array is split
// into sorted runs of width w; merging two neighbouring runs [l, mid) and
// [mid, r) is the moment when cross-half pairs become countable: the right
// run is sorted, so for a fixed left value a[i] all its admissible partners
// form a SUFFIX of the right run.  Sweeping i upwards lets the right pointer
// j only move forward, hence the whole cross count of one merge is O(len).
//
//   for i in [l, mid):  advance j while val[j] < val[i];  ans += r - j
//
// Ties matter: the condition is val[j] >= val[i], never ">".  Forgetting the
// equality is the single most common wrong answer here (see the negative
// control in the report).
//
// Iterative merging is used on purpose: no recursion, so no stack depth
// concern at n = 1e5.
//
// ---------------------------------------------------------------------------
// Types / bounds
// ---------------------------------------------------------------------------
// The answer for n = 1e5 can be n*(n+1)/2 = 5000050000, which overflows a
// 32-bit int, so the counter is long long.  The prefix values themselves are
// bounded by n*max|b| = 1e5 * 9999 ~ 1e9, which fits in 32 bits, but they are
// stored as long long anyway to keep the arithmetic obviously exact.
//
// Complexity: O(n log n) time, O(n) memory.

#include <cstdio>
#include <algorithm>

using namespace std;

static const int MAXN = 100005;

static long long val[MAXN];   // the shifted prefix sums S[0..n]
static long long buf[MAXN];   // merge buffer

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    int m = n + 1;            // number of prefix values, indices 0..n

    val[0] = 0;
    for (int i = 1; i <= n; i++) {
        int a;
        if (scanf("%d", &a) != 1) return 0;
        val[i] = val[i - 1] + (long long)(a - k);
    }

    long long ans = 0;

    for (int w = 1; w < m; w <<= 1) {
        for (int l = 0; l < m; l += 2 * w) {
            int mid = l + w;
            int r = l + 2 * w;
            if (mid > m) mid = m;
            if (r > m) r = m;
            if (mid >= r) continue;   // no right half: nothing to count or merge

            // Count cross pairs (i, j), i in [l, mid), j in [mid, r), val[j] >= val[i].
            // Both runs are already sorted ascending.
            int j = mid;
            for (int i = l; i < mid; i++) {
                while (j < r && val[j] < val[i]) j++;
                ans += (long long)(r - j);
            }

            // Merge the two runs into buf, then copy back.
            int p = l, q = mid, t = l;
            while (p < mid && q < r) {
                if (val[p] <= val[q]) buf[t++] = val[p++];
                else                   buf[t++] = val[q++];
            }
            while (p < mid) buf[t++] = val[p++];
            while (q < r)   buf[t++] = val[q++];
            for (int x = l; x < r; x++) val[x] = buf[x];
        }
    }

    printf("%lld\n", ans);
    return 0;
}
