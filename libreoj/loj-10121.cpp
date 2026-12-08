// LOJ #10121 -- "Yi Ben Tong 4.2 Example 3"  (distinct / perfect subarray)
// ===========================================================================
// Statement (as fetched verbatim from api.loj.ac/problem/getProblem id=10121):
//   Given a[0..n-1] and m queries [L,R] with 0 <= L <= R <= n-1, output the
//   length of the longest contiguous subarray of a[L..R] whose elements are
//   pairwise distinct ("perfect sequence").
//   Limits: 1 <= n,m <= 2e5, |a_i| <= 1e6, 1000 ms, 512 MiB,
//   checker = lines, standard IO (no fileIo), no subtasks.
//
// Algorithm: precomputation + sparse table + binary search, O((n+m) log n).
//
// Step 1. pre[i] = last position j < i with a[j] == a[i] (or -1).
//
// Step 2. s[i] = the SMALLEST start of a perfect subarray ending at i.
//            s[0] = pre[0] + 1 = 0,
//            s[i] = max(s[i-1], pre[i] + 1)          for i >= 1.
//   Claim A: [s[i], i] is perfect, and every perfect [x, i] has x >= s[i].
//   Proof by induction on i:
//     * Minimality: a perfect [x, i] must satisfy x > pre[i] (otherwise both
//       pre[i] and i lie in it and are equal), i.e. x >= pre[i]+1; also [x,i-1]
//       is perfect, hence x >= s[i-1].  So x >= max(s[i-1], pre[i]+1) = s[i].
//     * Perfectness of [s[i], i]:
//         - if s[i] = s[i-1] (and s[i-1] >= pre[i]+1): [s[i-1], i-1] is
//           perfect and a[i] has no occurrence there (its last one is
//           pre[i] <= s[i-1]-1), so appending i keeps it perfect;
//         - if s[i] = pre[i]+1 > s[i-1]: [s[i], i-1] is a subinterval of the
//           perfect [s[i-1], i-1], and a[i] does not occur in it (its last
//           occurrence is s[i]-1 = pre[i]), so appending i keeps it perfect.
//   Therefore g[i] = i - s[i] + 1 is the longest perfect suffix ending at i,
//   and s[0] <= s[1] <= ... <= s[n-1] is non-decreasing (s[i] >= s[i-1]).
//
//   Counterexample warning (a trap I first fell into): the longest perfect
//   suffix ending at i is NOT [pre[i]+1, i].  For a = [1,2,2,1] we have
//   pre = [-1,-1,1,0] and [pre[3]+1, 3] = [1,3] = [2,2,1] is not perfect;
//   the correct s[3] = max(s[2], pre[3]+1) = max(2, 1) = 2.  Using pre alone
//   would answer 3 for query [1,3], while the true answer is 2 ([2,1]).
//
// Step 3. Query [L,R].
//   Any perfect subarray inside [L,R] ends at some y in [L,R] and starts at
//   x >= L, so its length is <= min(g[y], y-L+1).
//   Conversely, for every y in [L,R], [max(L, s[y]), y] is a subinterval of
//   the perfect [s[y], y] (hence perfect) and has length min(g[y], y-L+1).
//   Thus   answer(L,R) = max_{y in [L,R]} min(g[y], y-L+1).
//
//   Since s is non-decreasing, { y in [L,R] : s[y] >= L } is a suffix [p,R],
//   where p = first index with s[p] >= L (p >= L because s[y] <= y).  Split:
//     * y in [p,R]  (s[y] >= L): min = g[y]      -> max g over [p,R];
//     * y in [L,p-1]            : min = y-L+1    -> maximal at y = min(R,p-1),
//                                                  value y-L+1 if y >= L.
//   answer is the larger of the two (at least one class is non-empty).
//   p comes from std::lower_bound on s (binary search), the range maximum of g
//   from an O(1) sparse-table query.
//
// No file IO, no modular arithmetic, no floating point, no shift >= 32,
// no clamping of any value: every branch is justified above.
// ===========================================================================

#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 200005;
static const int MAXLG = 19;   // 2^18 = 262144 > 2e5

int n, m;
int a[MAXN];
int pre_[MAXN];
int s_[MAXN];
int g_[MAXN];
int lg_[MAXN];
int sp_[MAXLG][MAXN];
int b_[MAXN];                  // compression buffer

// ---------------- fast input ----------------
static const int IBUF = 1 << 23;
static char ibuf[IBUF];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}

int main() {
    n = readInt();
    m = readInt();
    for (int i = 0; i < n; i++) { a[i] = readInt(); b_[i] = a[i]; }

    // ---- coordinate compression of values (|a_i| <= 1e6 but negatives are
    //      allowed and duplicates must be detected) ----
    sort(b_, b_ + n);
    int distinct = (int)(unique(b_, b_ + n) - b_);
    // last occurrence of each compressed value, -1 initially
    static int last[MAXN];
    for (int i = 0; i < distinct; i++) last[i] = -1;
    for (int i = 0; i < n; i++) {
        int id = (int)(lower_bound(b_, b_ + distinct, a[i]) - b_);
        pre_[i] = last[id];
        last[id] = i;
    }

    // ---- s[i], g[i] ----
    s_[0] = pre_[0] + 1;                 // = 0, since pre_[0] = -1
    g_[0] = 0 - s_[0] + 1;
    for (int i = 1; i < n; i++) {
        s_[i] = s_[i - 1];
        if (pre_[i] + 1 > s_[i]) s_[i] = pre_[i] + 1;
        g_[i] = i - s_[i] + 1;
    }

    // ---- log table and sparse table for range max of g ----
    lg_[1] = 0;
    for (int i = 2; i <= n; i++) lg_[i] = lg_[i >> 1] + 1;
    for (int i = 0; i < n; i++) sp_[0][i] = g_[i];
    for (int k = 1; k < MAXLG; k++) {
        int len = 1 << k;
        int half = len >> 1;
        if (len > n) break;
        for (int i = 0; i + len <= n; i++) {
            int u = sp_[k - 1][i];
            int v = sp_[k - 1][i + half];
            sp_[k][i] = (u > v) ? u : v;
        }
    }

    // ---- answer queries ----
    for (int q = 0; q < m; q++) {
        int L = readInt(), R = readInt();
        // p = first index with s[p] >= L  (s is non-decreasing)
        int p = (int)(lower_bound(s_, s_ + n, L) - s_);
        int ans = 0;
        if (p <= R) {                       // class A: y in [p,R], take max g
            int k = lg_[R - p + 1];
            int u = sp_[k][p];
            int v = sp_[k][R - (1 << k) + 1];
            ans = (u > v) ? u : v;
        }
        int t = R;
        if (p - 1 < t) t = p - 1;           // class B: largest y < p, y <= R
        if (t >= L) {
            int cand = t - L + 1;
            if (cand > ans) ans = cand;
        }
        printf("%d\n", ans);
    }
    return 0;
}
