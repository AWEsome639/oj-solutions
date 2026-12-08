// LOJ 3021 "CQOI2017 - Old C's Task"
//
// Problem (restated): n static weighted points (x, y, p), m axis-aligned
// rectangle queries. For each query [x1,x2] x [y1,y2], output the sum of p
// over all points inside the closed rectangle. Coordinates and p can be
// negative; |values| < 2^31.
//
// ---------------------------------------------------------------------------
// Algorithm: offline sweep line + Fenwick tree (2D prefix sums by inclusion-
// exclusion). No modification operations exist, so we do not need a real 2D
// data structure.
//
// Define F(X, Y) = sum of p over all points with x <= X and y <= Y.
// Then the answer for one query is
//     F(x2, y2) - F(x1-1, y2) - F(x2, y1-1) + F(x1-1, y1-1).
// A point contributes iff (x1-1 < x <= x2) and (y1-1 < y <= y2), i.e. iff it
// lies in the closed rectangle [x1,x2] x [y1,y2]; this is exactly the product
// of the two half-plane indicators, so the signed sum of the four corners
// telescopes to the rectangle sum.
//
// We create 4 events per query, each event = (X, Y, sign, query id). Sort all
// events by X ascending. Sort points by x ascending. Sweep X: before answering
// an event, insert into the Fenwick tree (indexed by compressed y) every point
// whose x <= X. Then F(X, Y) = Fenwick prefix sum over all compressed y <= Y.
// Y is mapped with upper_bound, so "y <= Y" is a prefix over compressed values.
//
// ---------------------------------------------------------------------------
// Correctness proof sketch:
//   * For a fixed event (X, Y, sign), at the moment of answering, the Fenwick
//     tree contains exactly the points with x <= X (monotone pointer + sorted
//     events), and the prefix query returns exactly the sum over those points
//     with y <= Y, i.e. exactly sign * F(X, Y).
//   * Each query's answer is the sum of its four events, which by the
//     inclusion-exclusion argument equals the sum over the rectangle.
//   * Points on the boundary are included because X and Y use <= (upper_bound
//     maps "value <= Y" to the full prefix; the sweep inserts x <= X).
//
// Overflow: |p| < 2^31, n <= 1e5, so |sum| <= 1e5 * (2^31) ~= 2.15e14,
// which fits in signed 64-bit (9.22e18). All sums (Fenwick, answers) use
// long long; x1-1 can be -2^31-1 and is also kept in long long.
//
// Complexity: O((n + m) log n) time (4m events, one Fenwick add per point and
// one prefix query per event), O(n + m) memory.
//
// ---------------------------------------------------------------------------
// Subtask coverage: the same O((n+m) log n) code handles every subtask:
//   1-2  (n,m <= 100)                -> fine
//   3-5  (n <= 5e4, m <= 1e4)        -> fine
//   6-10 (n,m <= 1e5)                -> fine
//
// No file IO is required (judgeInfo.fileIo is empty), so stdin/stdout are used.

#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

static const int MAXN = 100005;   // n <= 1e5
static const int MAXE = 400005;   // 4 events per query, m <= 1e5

struct Point {
    long long x;
    long long p;
    int yid;                      // 1-based compressed y index
    bool operator<(const Point &o) const { return x < o.x; }
};

struct Event {
    long long X;
    int yid;                      // number of distinct y values <= query Y
    int sign;                     // +1 or -1
    int qid;
    bool operator<(const Event &o) const { return X < o.X; }
};

static Point pts[MAXN];
static Event ev[MAXE];
static long long yRaw[MAXN];
static long long ySorted[MAXN];
static long long bitArr[MAXN];
static long long ans[MAXN];
static int bitN = 0;

static inline void bitAdd(int i, long long v) {
    for (; i <= bitN; i += i & (-i)) bitArr[i] += v;
}

static inline long long bitSum(int i) {
    long long s = 0;
    for (; i > 0; i -= i & (-i)) s += bitArr[i];
    return s;
}

// ---------------------------------------------------------------------------
// Fast input: fread buffer. Handles '-', returns -1 on EOF.
// ---------------------------------------------------------------------------
static char inBuf[1 << 16];
static int inLen = 0, inPos = 0;

static inline int gc() {
    if (inPos >= inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

static inline long long readInt() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    return neg ? -v : v;
}

// ---------------------------------------------------------------------------
// Fast output buffer (about 2 MB of text at m = 1e5).
// ---------------------------------------------------------------------------
static char outBuf[1 << 20];
static int outLen = 0;

static inline void flushOut() {
    if (outLen > 0) {
        fwrite(outBuf, 1, outLen, stdout);
        outLen = 0;
    }
}

static inline void writeLL(long long v) {
    if (outLen > (1 << 20) - 32) flushOut();
    char tmp[24];
    int t = 0;
    if (v == 0) {
        outBuf[outLen++] = '0';
    } else {
        if (v < 0) { outBuf[outLen++] = '-'; v = -v; }
        while (v > 0) {
            tmp[t++] = (char)('0' + (int)(v % 10));
            v /= 10;
        }
        while (t > 0) outBuf[outLen++] = tmp[--t];
    }
    outBuf[outLen++] = '\n';
}

int main() {
    long long nLL = readInt();
    long long mLL = readInt();
    if (nLL < 0 || mLL < 0) return 0;   // malformed / empty input: nothing to do
    int n = (int)nLL;
    int m = (int)mLL;

    for (int i = 0; i < n; i++) {
        pts[i].x = readInt();
        yRaw[i] = readInt();
        pts[i].p = readInt();
        ySorted[i] = yRaw[i];
    }

    // Coordinate-compress y of the points.
    sort(ySorted, ySorted + n);
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (i == 0 || ySorted[i] != ySorted[i - 1]) ySorted[k++] = ySorted[i];
    }
    for (int i = 0; i < n; i++) {
        int pos = (int)(lower_bound(ySorted, ySorted + k, yRaw[i]) - ySorted);
        pts[i].yid = pos + 1;     // 1-based
    }
    bitN = k;

    int ec = 0;
    for (int j = 0; j < m; j++) {
        long long x1 = readInt();
        long long y1 = readInt();
        long long x2 = readInt();
        long long y2 = readInt();

        // id2 = number of distinct point-y values <= y2 (prefix length)
        // id1 = number of distinct point-y values <= y1-1
        int id2 = (int)(upper_bound(ySorted, ySorted + k, y2) - ySorted);
        int id1 = (int)(upper_bound(ySorted, ySorted + k, y1 - 1) - ySorted);

        ev[ec].X = x2;     ev[ec].yid = id2; ev[ec].sign = 1;  ev[ec].qid = j; ec++;
        ev[ec].X = x1 - 1; ev[ec].yid = id2; ev[ec].sign = -1; ev[ec].qid = j; ec++;
        ev[ec].X = x2;     ev[ec].yid = id1; ev[ec].sign = -1; ev[ec].qid = j; ec++;
        ev[ec].X = x1 - 1; ev[ec].yid = id1; ev[ec].sign = 1;  ev[ec].qid = j; ec++;
    }

    sort(pts, pts + n);
    sort(ev, ev + ec);

    int pi = 0;
    for (int i = 0; i < ec; i++) {
        while (pi < n && pts[pi].x <= ev[i].X) {
            bitAdd(pts[pi].yid, pts[pi].p);
            pi++;
        }
        long long v = (ev[i].yid > 0) ? bitSum(ev[i].yid) : 0;
        ans[ev[i].qid] += (long long)ev[i].sign * v;
    }

    for (int j = 0; j < m; j++) writeLL(ans[j]);
    flushOut();
    return 0;
}
