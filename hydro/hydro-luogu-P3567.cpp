// luogu#P3567. [POI 2014] KUR-Couriers   (Hydro pid 7595 / luogu-P3567)
//
// Task: array a[1..n] (n <= 5e5), m <= 5e5 queries [l,r].  For every query
// decide whether some value occurs strictly more than half of the positions
// of a[l..r]; print that value, otherwise print 0.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// A range of length len has at most one value with frequency > len/2, so the
// task is: find the strict-majority candidate and confirm it.
//
// Counting view (chairman-tree formulation).  Build a persistent segment tree
// over the compressed value domain: version i stores the multiset of the
// prefix a[1..i], and a node covering a value interval stores how many prefix
// elements fall into it.  For [l,r] the number of values of interval I is
//      cnt(version r, I) - cnt(version l-1, I),
// and we can descend the value domain: the two children of a node partition
// the interval, so at most one child can contain > len/2 elements.  Walk into
// the side that does; if neither side does, no value is a strict majority.
//
// Memory.  A pointer-based persistent tree needs about n*(log2 n+1) nodes of
// 12 bytes = ~120 MB for n = 5e5, which is uncomfortably close to the
// original 125 MB limit.  The very same descent can be stored level by level:
// run one stable partition per bit of the compressed value, from the highest
// bit down, and keep for every level and every position i
//      pref[level][i] = number of elements whose current bit is 0 among the
//                       first i elements of that level.
// Then "zeros in a subrange" is one subtraction - exactly the counter a
// persistent node would hold, but shared by all positions of one level.  This
// is the wavelet matrix.  Total memory is LOG*(n+1) ints (~38 MB at n=5e5)
// and the descent is identical:
//      zeros = pref[R] - pref[L]
//      ones  = (R - L) - zeros
//      if zeros*2 > len  -> majority has bit 0, recurse into the zeros block
//      else if ones*2 > len -> majority has bit 1, recurse into the ones block
//      else -> 0
// The range length len never changes during a query: we only narrow the range
// to the elements that share one more bit of the candidate value.
//
// Why the descent is correct:
//   * If a value v has frequency > len/2, then at every split its own side
//     contains more than half of the current range, so the walk always picks
//     v's side and the assembled bit pattern is v.
//   * If the walk survives all LOG levels, the final range is non-empty and
//     every element there has the assembled bit pattern, i.e. one single
//     value; its count is the range length, which was > len/2 at every step
//     (in particular at the last one).
//   * Two different values cannot both exceed half, so the answer is unique.
//
// Value compression: the test data guarantees 1 <= a[i] <= n, but sorting the
// distinct values costs O(n log n) and removes even that assumption; the
// inverse mapping restores the original value for output.
//
// Complexity: O((n + m) * LOG) time, O(n * LOG) ints of memory,
// LOG = ceil(log2(sigma)) <= 19 for sigma <= 5e5.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <vector>
#include <algorithm>

static int readInt() {
    static char buf[1 << 16];
    static int len = 0, pos = 0;
    int sign = 1;
    int x = 0;
    bool neg = false;
    // skip non-digits (and remember a sign)
    for (;;) {
        if (pos == len) {
            len = (int)fread(buf, 1, sizeof(buf), stdin);
            pos = 0;
            if (len <= 0) return 0;
        }
        char c = buf[pos];
        if (c == '-') { neg = true; ++pos; break; }
        if (c >= '0' && c <= '9') break;
        ++pos;
    }
    for (;;) {
        if (pos == len) {
            len = (int)fread(buf, 1, sizeof(buf), stdin);
            pos = 0;
            if (len <= 0) break;
        }
        char c = buf[pos];
        if (c < '0' || c > '9') { ++pos; break; }
        x = x * 10 + (c - '0');
        ++pos;
    }
    sign = neg ? -1 : 1;
    return x * sign;
}

static char outBuf[1 << 16];
static int outLen = 0;

static inline void outFlush() {
    if (outLen > 0) { fwrite(outBuf, 1, outLen, stdout); outLen = 0; }
}

static inline void outInt(int x) {
    if (x == 0) {
        if (outLen + 2 > (int)sizeof(outBuf)) outFlush();
        outBuf[outLen++] = '0';
        outBuf[outLen++] = '\n';
        return;
    }
    if (x < 0) {                       // not needed by the task, kept safe
        if (outLen + 1 > (int)sizeof(outBuf)) outFlush();
        outBuf[outLen++] = '-';
        x = -x;
    }
    char tmp[16];
    int k = 0;
    while (x > 0) { tmp[k++] = (char)('0' + x % 10); x /= 10; }
    if (outLen + k + 1 > (int)sizeof(outBuf)) outFlush();
    while (k > 0) outBuf[outLen++] = tmp[--k];
    outBuf[outLen++] = '\n';
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    int m = readInt();
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) a[i] = readInt();

    std::vector<int> vals(a);
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    int sigma = (int)vals.size();

    std::vector<int> cur(n);
    for (int i = 0; i < n; ++i)
        cur[i] = (int)(std::lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());
    std::vector<int>().swap(a);

    int LOG = 0;
    while ((1 << LOG) < sigma) ++LOG;

    if (LOG == 0) {
        // A single distinct value: it occurs len > len/2 times in every
        // non-empty range, so every answer is that value.
        for (int q = 0; q < m; ++q) {
            readInt(); readInt();      // l, r (unused)
            outInt(vals[0]);
        }
        outFlush();
        return 0;
    }

    // ---- build the level-wise partitions and zero-prefix counts ----
    const size_t stride = (size_t)n + 1;
    std::vector<int> pref((size_t)LOG * stride);
    std::vector<int> zerosTotal(LOG, 0);
    std::vector<int> nxt(n);

    for (int t = 0; t < LOG; ++t) {
        int bit = LOG - 1 - t;
        int* P = pref.data() + (size_t)t * stride;
        int z = 0;
        P[0] = 0;
        for (int i = 0; i < n; ++i) {
            if (((cur[i] >> bit) & 1) == 0) ++z;
            P[i + 1] = z;
        }
        zerosTotal[t] = z;
        int p0 = 0, p1 = z;
        for (int i = 0; i < n; ++i) {
            int v = cur[i];
            if (((v >> bit) & 1) == 0) nxt[p0++] = v;
            else nxt[p1++] = v;
        }
        cur.swap(nxt);
    }

    // ---- answer queries ----
    for (int q = 0; q < m; ++q) {
        int l = readInt();
        int r = readInt();
        int L = l - 1;                 // half-open [L, R)
        int R = r;
        int len = R - L;
        int val = 0;
        bool ok = true;
        for (int t = 0; t < LOG; ++t) {
            const int* P = pref.data() + (size_t)t * stride;
            int zl = P[L], zr = P[R];
            int zeros = zr - zl;
            int ones = (R - L) - zeros;
            if (zeros * 2 > len) {
                L = zl;
                R = zr;
            } else if (ones * 2 > len) {
                val |= 1 << (LOG - 1 - t);
                int z = zerosTotal[t];
                int nl = z + (L - zl);
                int nr = z + (R - zr);
                L = nl;
                R = nr;
            } else {
                ok = false;
                break;
            }
        }
        outInt(ok ? vals[val] : 0);
    }
    outFlush();
    return 0;
}
