// UOJ #637 【美团杯2021】A. 数据结构
// Standard (non-interactive) I/O.  n,m <= 1e6, 2s, 512MB.
//
// Each query [l,r] is independent: add 1 to a[l..r], ask the global number of
// distinct values, then undo.  Let cnt[v] be the global frequency of v and
// c_v the frequency of v inside [l,r].  After the shift, value v is present iff
//     cnt[v] - c_v + c_{v-1} >= 1 .
// With D = #distinct values of the original array, mn[v]/mx[v] = first/last
// position of v, this gives
//     answer(l,r) = D + G - L
// where
//     G = #{ w : cnt[w] > 0, cnt[w+1] == 0 (w == n counts), w occurs in [l,r] }
//         (values that are created: a block end whose block reaches into [l,r])
//     L = #{ v : cnt[v] > 0, mn[v] >= l, mx[v] <= r, v-1 does not occur in [l,r] }
//         (values that disappear: all copies inside the range, predecessor lost)
//
// Both are counted in one left-to-right sweep over r with two Fenwick trees:
//   * bitG (point update / prefix sum) keeps, for every "block end" w, its
//     latest occurrence <= r  ->  G = sum over positions [l,r].
//   * bitL (range add / point query) keeps, for every value v, the interval of
//     l for which v is currently lost.  With Q[v] = last occurrence of v-1
//     (<= current r), that interval is [Q[v]+1, mn[v]].  A value v becomes
//     active at r = mx[v] (add the interval) and its interval shrinks whenever
//     an occurrence of v-1 is met (remove the left part).
#include <cstdio>
#include <cstring>

static const int MAXN = 1000005;

// ---------------------------------------------------------------- fast input
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline int readChar() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
    return x;
}

// --------------------------------------------------------------- fast output
static char obuf[1 << 22];
static int opos = 0;

static inline void writeInt(int x) {
    char tmp[12];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
    if (opos > (int)sizeof(obuf) - 32) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}

// ---------------------------------------------------------------------- data
static int n, m;
static int a[MAXN];
static int mnv[MAXN], mxv[MAXN];      // first / last position of a value
static int Q[MAXN];                   // Q[v] = last occurrence of v-1 (<= r)
static int lastOcc[MAXN];             // last occurrence of a "block end" value
static char isBE[MAXN];               // value is a block end (cnt[w+1] == 0)
static int bitG[MAXN + 2];            // point add, prefix sum
static int bitL[MAXN + 2];            // difference BIT: range add, point query
static int qhead[MAXN], qnext[MAXN], ql[MAXN], qans[MAXN];

static inline void addG(int i, int v) {
    for (; i <= n; i += i & (-i)) bitG[i] += v;
}
static inline int sumG(int i) {
    int s = 0;
    for (; i > 0; i -= i & (-i)) s += bitG[i];
    return s;
}
static inline void addL(int i, int v) {
    const int lim = n + 1;
    for (; i <= lim; i += i & (-i)) bitL[i] += v;
}
static inline int getL(int i) {
    int s = 0;
    for (; i > 0; i -= i & (-i)) s += bitL[i];
    return s;
}
// range add +v on [lo, hi] of the "l" axis (1-based, hi may be n)
static inline void rangeAddL(int lo, int hi, int v) {
    if (lo > hi) return;
    addL(lo, v);
    addL(hi + 1, -v);
}

int main() {
    n = readInt();
    m = readInt();
    if (n <= 0) { return 0; }

    for (int i = 0; i <= n + 1; ++i) {
        mnv[i] = n + 1;
        mxv[i] = 0;
    }
    for (int i = 1; i <= n; ++i) {
        int v = readInt();
        a[i] = v;
        if (mnv[v] == n + 1) mnv[v] = i;
        mxv[v] = i;
    }

    int D = 0;
    for (int v = 1; v <= n; ++v) if (mxv[v] > 0) ++D;

    // block ends: present values w whose successor w+1 is absent (w == n always)
    for (int w = 1; w <= n; ++w) {
        if (mxv[w] == 0) { isBE[w] = 0; continue; }
        char be = (w == n || mxv[w + 1] == 0) ? 1 : 0;
        isBE[w] = be;
    }

    for (int i = 0; i <= n; ++i) qhead[i] = -1;
    for (int i = 0; i < m; ++i) {
        int l = readInt();
        int r = readInt();
        ql[i] = l;
        qnext[i] = qhead[r];
        qhead[r] = i;
    }

    for (int r = 1; r <= n; ++r) {
        const int u = a[r];

        // value u+1 gains/keeps the predecessor occurrence at r: its lost-interval
        // shrinks from [Q+1, mn] to [r+1, mn].
        if (u + 1 <= n && mxv[u + 1] > 0) {
            const int w = u + 1;
            if (mxv[w] <= r) {
                int hi = r < mnv[w] ? r : mnv[w];
                rangeAddL(Q[w] + 1, hi, -1);
            }
            Q[w] = r;
        }

        // value u becomes fully covered by the range starting at r = mx[u]
        if (mxv[u] == r) {
            rangeAddL(Q[u] + 1, mnv[u], +1);
        }

        // G: latest occurrence of this block-end, restricted to [l,r]
        if (isBE[u]) {
            if (lastOcc[u] > 0) addG(lastOcc[u], -1);
            addG(r, +1);
            lastOcc[u] = r;
        }

        for (int qi = qhead[r]; qi != -1; qi = qnext[qi]) {
            const int l = ql[qi];
            const int G = sumG(r) - sumG(l - 1);
            const int L = getL(l);
            qans[qi] = D + G - L;
        }
    }

    for (int i = 0; i < m; ++i) writeInt(qans[i]);
    if (opos > 0) fwrite(obuf, 1, opos, stdout);
    return 0;
}
