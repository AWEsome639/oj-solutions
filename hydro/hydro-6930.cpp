// Hydro 6930 / luogu P2900 "[USACO08MAR] Land Acquisition G"
//
// PROBLEM
//   N rectangles (w_i, l_i), 1 <= N <= 5e4, 1 <= w_i, l_i <= 1e6.
//   Buy all of them in groups.  A group costs
//       (max width in the group) * (max length in the group).
//   Minimise the total cost.  Single test per file, one integer answer.
//
// DERIVATION
//   1. Dominance.  Call rectangle a dominated when some other rectangle b
//      satisfies w_b >= w_a and l_b >= l_a.  Then a can always be put into
//      b's group for free: adding a does not raise either maximum, so the
//      cost of that group is unchanged.  Removing all dominated rectangles
//      therefore cannot change the optimum.
//   2. Filter.  Sort by w ascending (ties: l ascending), scan from the back
//      and keep a rectangle only when its l is strictly larger than every l
//      seen so far.  What remains, read in ascending w, has
//          W[0] < W[1] < ... < W[m-1]      (strictly increasing widths)
//          L[0] > L[1] > ... > L[m-1]      (strictly decreasing lengths)
//      because equal widths keep only the largest length, and a kept
//      rectangle is never dominated by a later (wider) one.
//   3. Contiguous groups.  With widths sorted, an exchange argument shows
//      some optimum partitions the sorted sequence into contiguous blocks.
//      For a block [j, i-1] its cost is W[i-1] * max(L[j..i-1]); since L is
//      strictly decreasing on the filtered sequence, the maximum is L[j].
//      Hence
//          dp[0] = 0,
//          dp[i] = min_{0 <= j < i} ( dp[j] + W[i-1] * L[j] ),  1 <= i <= m.
//   4. Convex hull trick.  Line j is  y = L[j] * x + dp[j]  (slope L[j],
//      intercept dp[j]); query i asks for its value at x = W[i-1].  Slopes
//      are inserted in strictly decreasing order and query x is strictly
//      increasing, so one monotone deque gives O(1) amortised per step.
//      A middle line a2 between a1 and a3 (slopes m1 > m2 > m3) is useless
//      exactly when its intersection with a1 is not left of its
//      intersection with a3:
//          (b2-b1)/(m1-m2) >= (b3-b2)/(m2-m3)
//      <=> (b2-b1)*(m2-m3) >= (b3-b2)*(m1-m2)     (all denominators > 0).
//      Cross products are evaluated in __int128: dp differences reach 1e17
//      and a slope difference reaches 1e6, so a 64-bit product can overflow.
//   5. Answer dp[m], printed as a 64-bit integer (bounded by 5e4 * 1e12).
//
// COMPLEXITY
//   O(N log N) time (sorting dominates), O(N) memory, no recursion.
//
// INPUT / OUTPUT
//   One test per file:  N, then N lines "w l".  Output dp[m] + newline.

#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;

const int MAXN = 50005;

struct Rect {
    int w, l;
};

static Rect a[MAXN];   // raw input, sorted by w then l
static Rect b[MAXN];   // filtered: W increasing, L decreasing
static ll   dp[MAXN];  // dp[i] = best cost for the first i filtered plots
static ll   M[MAXN];   // slope of line j = L[j]
static ll   B[MAXN];   // intercept of line j = dp[j]
static int  q[MAXN];   // deque of line indices, slopes decreasing

static inline ll evalLine(int idx, ll x) {
    return M[idx] * x + B[idx];
}

// true when line a2 is redundant between a1 and a3 (slopes strictly
// decreasing, intercepts non-decreasing); see derivation step 4.
static inline bool redundant(int a1, int a2, int a3) {
    __int128 left  = (__int128)(B[a2] - B[a1]) * (M[a2] - M[a3]);
    __int128 right = (__int128)(B[a3] - B[a2]) * (M[a1] - M[a2]);
    return left >= right;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &a[i].w, &a[i].l);
    }

    sort(a, a + n, [](const Rect &p, const Rect &r) {
        if (p.w != r.w) return p.w < r.w;
        return p.l < r.l;
    });

    // Keep only non-dominated rectangles: scanning from the widest one,
    // a rectangle survives iff its length beats every wider rectangle.
    int m = 0;
    int maxL = -1;   // -1 also keeps width-0 / length-0 plots (harmless for positive input)
    for (int i = n - 1; i >= 0; --i) {
        if (a[i].l > maxL) {
            b[m++] = a[i];
            maxL = a[i].l;
        }
    }
    reverse(b, b + m);
    // b[0..m-1]: W strictly increasing, L strictly decreasing.

    int head = 0, tail = 0;
    M[0] = b[0].l;   // line j = 0: slope L[0], intercept dp[0] = 0
    B[0] = 0;
    q[tail++] = 0;

    for (int i = 1; i <= m; ++i) {
        ll x = b[i - 1].w;
        while (head + 1 < tail &&
               evalLine(q[head], x) >= evalLine(q[head + 1], x)) {
            ++head;
        }
        dp[i] = evalLine(q[head], x);

        if (i < m) {
            M[i] = b[i].l;
            B[i] = dp[i];
            while (tail - head >= 2 &&
                   redundant(q[tail - 2], q[tail - 1], i)) {
                --tail;
            }
            q[tail++] = i;
        }
    }

    printf("%lld\n", dp[m]);
    return 0;
}
