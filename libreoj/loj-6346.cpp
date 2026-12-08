// LOJ 6346 - "Segment Tree: About Time"
//
// Statement in brief:
//   Array a[1..n]. A list of triples (L,R,x) starts empty. There are m
//   operations, 1-based:
//     type 1 L R x : append (L,R,x) to the list;
//     type 2 L R   : print a[L] + ... + a[R].
//   AFTER each operation the whole list is replayed once: for every
//   triple currently in the list, add x on [L,R]. Replaying is not an
//   operation (it does not consume an index).
//
// Derivation (also the correctness argument):
//   A triple appended by the operation of index t is replayed after that
//   operation and after every later operation. A query is printed during
//   the operation of index T, BEFORE the replay that follows operation T
//   (official sample: after op1 a = [2,3,4] and op2 prints 2; had op2's
//   replay happened before printing, 3 would be printed). Hence the
//   triple of index t has been replayed exactly T-t times when the query
//   of index T is answered (t < T; a query operation appends nothing).
//   Therefore at query time T:
//       a[i] = a0[i] + sum_{t<T, i in [L_t,R_t]} (T-t) * x_t
//            = a0[i] + T * C[i] - D[i],
//       C[i] = sum x_t,   D[i] = sum t*x_t   (over triples covering i).
//   So an append is a range add of the pair (x, t*x); a query needs
//   sum(C[i]) and sum(D[i]) on [L,R]. One lazy segment tree keeps
//   (sumC, sumD) per node with lazy tags (lazyC, lazyD). Answer is
//   pref[R] - pref[L-1] + T*sumC - sumD.
//
// Overflow bounds (n,m <= 1e5, |x| <= 1e4):
//   C[i] <= 1e4 * 1e5 = 1e9, so sumC <= 1e14.
//   D[i] <= 1e4 * sum_{t=1..1e5} t ~ 5e13, so sumD <= 5e18 (int64 OK).
//   T*sumC <= 1e19 > 9.22e18, so that product is computed in __int128;
//   only the intermediate needs 128 bits: the true answer is
//   |ans| <= 1e5*(1e4 + 1e4*T^2/2) ~ 5e18, which fits int64.  (If the
//   product were 64-bit, two's-complement wrap would happen to cancel
//   in the subtraction, but it is still signed-overflow UB, which UBSan
//   flags on this very test.)
//
// Complexity: O((n+m) log n) time, O(n) memory.
// Pure ASCII; standard I/O (judgeInfo.fileIo is empty, no freopen).

#include <cstdio>
#include <cstring>

static const int MAXN = 100005;

static int n, m;
static long long a[MAXN];
static long long pref[MAXN];

// Segment tree over positions 1..n, storing sums of C and D, lazy adds.
static long long sc[MAXN << 2], sd[MAXN << 2];
static long long lc[MAXN << 2], ld[MAXN << 2];

static inline void applyTag(int o, int l, int r, long long vc, long long vd) {
    long long len = (long long)(r - l + 1);
    sc[o] += vc * len;
    sd[o] += vd * len;
    lc[o] += vc;
    ld[o] += vd;
}

static inline void pushDown(int o, int l, int r) {
    if (lc[o] == 0 && ld[o] == 0) return;
    int mid = (l + r) >> 1;
    applyTag(o << 1, l, mid, lc[o], ld[o]);
    applyTag(o << 1 | 1, mid + 1, r, lc[o], ld[o]);
    lc[o] = 0;
    ld[o] = 0;
}

static void rangeAdd(int o, int l, int r, int ql, int qr, long long vc, long long vd) {
    if (ql <= l && r <= qr) {
        applyTag(o, l, r, vc, vd);
        return;
    }
    pushDown(o, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeAdd(o << 1, l, mid, ql, qr, vc, vd);
    if (qr > mid) rangeAdd(o << 1 | 1, mid + 1, r, ql, qr, vc, vd);
    sc[o] = sc[o << 1] + sc[o << 1 | 1];
    sd[o] = sd[o << 1] + sd[o << 1 | 1];
}

static void rangeQuery(int o, int l, int r, int ql, int qr, long long &outC, long long &outD) {
    if (ql <= l && r <= qr) {
        outC += sc[o];
        outD += sd[o];
        return;
    }
    pushDown(o, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeQuery(o << 1, l, mid, ql, qr, outC, outD);
    if (qr > mid) rangeQuery(o << 1 | 1, mid + 1, r, ql, qr, outC, outD);
}

// ---- fast input ----
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int readChar() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static bool readInt(int &out) {
    int c = readChar();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = readChar();
    if (c == -1) return false;
    int sign = 1;
    if (c == '-') {
        sign = -1;
        c = readChar();
    }
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = readChar();
    }
    out = v * sign;
    return true;
}

// ---- fast output ----
static char obuf[1 << 16];
static int opos = 0;

static inline void flushOut() {
    if (opos > 0) {
        fwrite(obuf, 1, opos, stdout);
        opos = 0;
    }
}

static inline void writeLongLong(long long v) {
    if (opos > (1 << 15) - 32) flushOut();
    char tmp[24];
    int k = 0;
    unsigned long long u;
    if (v < 0) {
        obuf[opos++] = '-';
        u = (unsigned long long)(-(v + 1)) + 1ULL;  // safe for LLONG_MIN
    } else {
        u = (unsigned long long)v;
    }
    if (u == 0) tmp[k++] = '0';
    while (u > 0) {
        tmp[k++] = (char)('0' + (int)(u % 10));
        u /= 10;
    }
    while (k > 0) obuf[opos++] = tmp[--k];
    obuf[opos++] = '\n';
}

int main() {
    if (!readInt(n)) return 0;
    for (int i = 1; i <= n; ++i) {
        int v;
        readInt(v);
        a[i] = v;
        pref[i] = pref[i - 1] + a[i];
    }
    readInt(m);
    for (int t = 1; t <= m; ++t) {
        int type;
        readInt(type);
        if (type == 1) {
            int L, R, x;
            readInt(L);
            readInt(R);
            readInt(x);
            long long vc = x;
            long long vd = (long long)t * (long long)x;
            rangeAdd(1, 1, n, L, R, vc, vd);
        } else {
            int L, R;
            readInt(L);
            readInt(R);
            long long sumC = 0, sumD = 0;
            rangeQuery(1, 1, n, L, R, sumC, sumD);
            __int128 res = (__int128)(pref[R] - pref[L - 1])
                         + (__int128)t * (__int128)sumC
                         - (__int128)sumD;
            writeLongLong((long long)res);
        }
    }
    flushOut();
    return 0;
}
