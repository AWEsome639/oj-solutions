// LOJ 2402  "THUPC 2017" Shooting
//
// Task
//   n planks, plank i occupies the x-interval [x1_i, x2_i] and needs s_i
//   bullets to pass through it before it disappears.  m bullets are fired
//   one by one at given x positions.  A bullet passes a plank iff its x
//   lies inside the closed interval (touching an end also counts).  A
//   plank vanishes right after the s_i-th bullet that passed it.  For
//   every bullet j print how many planks vanish exactly at bullet j.
//
// Reduction
//   Bullets are processed in time order, so for one plank the bullets that
//   ever hit it are exactly those whose x is in [x1,x2]; the plank breaks
//   at the time of the s_i-th hit.  Let T be the sorted list of firing
//   times of all bullets with x in [x1,x2].  If |T| < s_i the plank never
//   breaks, otherwise it breaks at the s_i-th smallest element of T.
//   Hence every plank asks one "s-th smallest value in a subarray" query.
//
// Data structure
//   Sort the bullets by x.  Then the bullets with x in [x1,x2] form one
//   contiguous block [L,R) of that order.  Build a persistent segment tree
//   (chairman tree) over the time axis 1..m where version i stores the
//   time values of the first i bullets in x-order.  The s-th smallest
//   time inside the block is the classic k-th-smallest range query on
//   versions root[L] and root[R].
//
// Correctness sketch
//   * The block [L,R) contains every bullet inside the interval and no
//     bullet outside it, because the x-order is sorted and the query
//     bounds are inclusive (lower_bound(x1), upper_bound(x2)).
//   * Version difference root[R]-root[L] is exactly the multiset of times
//     in that block; the k-th-smallest walk returns its k-th order
//     statistic, which is the breaking time by the reduction above.
//   * Summing answers per time gives, for each bullet, the number of
//     planks whose breaking time equals it.
//
// Complexity
//   O((n+m) log m) time, O(m log m) memory.
//
// Implementation notes
//   * Pure ASCII, standard IO only.
//   * Static arrays: m <= 200000, at most ceil(log2(m))+1 = 19 nodes per
//     insertion, so <= 19*m+1 = 3800001 nodes; 4200005 is a safe cap.
//   * No negative / zero time values; all indices are 1-based on times.

#include <cstdio>
#include <cstring>
#include <algorithm>

namespace fastin {
static const int INBUF = 1 << 16;
static char buf[INBUF];
static int len = 0, pos = 0;

static inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, INBUF, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return (unsigned char)buf[pos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}
}  // namespace fastin

namespace fastout {
static const int OUTBUF = 1 << 16;
static char buf[OUTBUF];
static int len = 0;

static inline void flush() {
    if (len > 0) { fwrite(buf, 1, len, stdout); len = 0; }
}

static inline void putInt(int x) {
    char tmp[16];
    int n = 0;
    if (x == 0) tmp[n++] = '0';
    while (x > 0) { tmp[n++] = (char)('0' + x % 10); x /= 10; }
    while (n > 0) {
        if (len == OUTBUF) flush();
        buf[len++] = tmp[--n];
    }
    if (len == OUTBUF) flush();
    buf[len++] = '\n';
}
}  // namespace fastout

static const int MAXN = 200005;
static const int MAXNODES = 4200005;

static int lc[MAXNODES];
static int rc[MAXNODES];
static int cnt[MAXNODES];
static int rootv[MAXN];
static int tot = 0;

static int px1[MAXN];
static int px2[MAXN];
static int ps[MAXN];
static int sx[MAXN];

struct Shot {
    int x;
    int t;
};

static Shot shots[MAXN];
static int ansv[MAXN];

static bool cmpShot(const Shot& a, const Shot& b) {
    if (a.x != b.x) return a.x < b.x;
    return a.t < b.t;
}

// Insert value pos into version pre over [l,r]; returns the new root.
static int insertNode(int pre, int l, int r, int pos) {
    int cur = ++tot;
    lc[cur] = lc[pre];
    rc[cur] = rc[pre];
    cnt[cur] = cnt[pre] + 1;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = insertNode(lc[pre], l, mid, pos);
    else            rc[cur] = insertNode(rc[pre], mid + 1, r, pos);
    return cur;
}

// k-th smallest value in (version v) minus (version u), over [l,r].
static int kthSmallest(int u, int v, int l, int r, int k) {
    while (l < r) {
        int mid = (l + r) >> 1;
        int c = cnt[lc[v]] - cnt[lc[u]];
        if (k <= c) {
            u = lc[u];
            v = lc[v];
            r = mid;
        } else {
            k -= c;
            u = rc[u];
            v = rc[v];
            l = mid + 1;
        }
    }
    return l;
}

int main() {
    int n = fastin::readInt();
    int m = fastin::readInt();

    for (int i = 0; i < n; ++i) {
        px1[i] = fastin::readInt();
        px2[i] = fastin::readInt();
        ps[i] = fastin::readInt();
    }
    for (int i = 0; i < m; ++i) {
        shots[i].x = fastin::readInt();
        shots[i].t = i + 1;
    }

    std::sort(shots, shots + m, cmpShot);
    for (int i = 0; i < m; ++i) sx[i] = shots[i].x;

    rootv[0] = 0;
    for (int i = 0; i < m; ++i) {
        rootv[i + 1] = insertNode(rootv[i], 1, m, shots[i].t);
    }

    for (int i = 0; i < n; ++i) {
        int L = (int)(std::lower_bound(sx, sx + m, px1[i]) - sx);
        int R = (int)(std::upper_bound(sx, sx + m, px2[i]) - sx);
        if (R - L < ps[i]) continue;  // fewer than s hits: never breaks
        int t = kthSmallest(rootv[L], rootv[R], 1, m, ps[i]);
        ++ansv[t];
    }

    for (int i = 1; i <= m; ++i) fastout::putInt(ansv[i]);
    fastout::flush();
    return 0;
}
