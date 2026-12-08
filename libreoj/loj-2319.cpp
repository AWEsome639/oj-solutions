// Problem : LibreOJ #2319 (API id 2319) - NOIP2017 "Queue" (lie dui)
// Limits  : 900 ms / 512 MiB, checker = lines, standard IO (fileIo = null).
//           n,m <= 3e5, q <= 3e5.
//
// Model
// -----
// The board is n rows of m cells, cell (i,j) initially holds (i-1)*m + j.
// One event (x,y) is: the student at (x,y) leaves, the rest of row x shifts
// left, then the rest of column m shifts up, then the leaving student takes
// the single empty cell (n,m).  So the *relative order* of the students is
// always preserved inside every row and inside column m, and a student only
// ever moves from the tail of one sequence to the tail of another.
//
// Therefore the whole board is exactly these n+1 sequences:
//   R_i  (1 <= i <= n) : row i, columns 1..m-1, in column order;
//   C                  : column m, rows 1..n, in row order.
// An event (x,y) with y <  m is:  take rank y of R_x, take rank x of C,
//                                 push the C element to the tail of R_x,
//                                 push the R_x element to the tail of C.
// An event (x,y) with y == m is:  take rank x of C and push it back to the
//                                 tail of C (the column shifts up, then he
//                                 returns into (n,m)).
// The answer printed is always the element taken out of R_x (y < m) or out
// of C (y == m).
//
// Data structures
// ---------------
// C: a Fenwick tree of presence bits over slots 1..n+q+2.  Slot p <= n holds
//    value p*m; slot p > n is the (p-n)-th appended value, kept in lasTail.
//    "rank k of C" = Fenwick select.  Delete = add -1, append = set bit 1.
// R_i: one dynamically opened segment tree over positions 1..V, V = m-1+q+2.
//    Position p <= m-1 is the original cell (i-1)*m + p; position
//    p = m-1+1+t (t = 0,1,2,...) is the t-th appended value, kept in
//    rowTail[i].  A *missing* node means "all positions of this node that are
//    <= m-1 are present, the rest are absent" - so a fresh row needs no
//    memory at all and the tree is built lazily by update().  rank k of R_i
//    = descend with the left-count, O(log V).
//
// Correctness (induction on the events)
// -------------------------------------
// Invariant I: for every i, R_i lists exactly the students currently in row i
// columns 1..m-1 in column order, and C lists exactly the students currently
// in column m in row order.
// Base: initially R_i = [(i-1)m+1 .. (i-1)m+m-1] and C = [m,2m,...,nm], true.
// Step: the left-shift of row x deletes the y-th element of R_x and keeps the
// order of the others, which is exactly "delete rank y of R_x"; afterwards
// column m is C, whose rows x+1..n shifted up = "delete rank x of C"; the
// student that left R_x enters (n,m) = "append to C"; the student that left
// (x,m) enters the last cell of row x = "append to R_x".  Hence I is restored.
// For y == m the same two steps collapse to "delete rank x of C, append to C",
// which matches the two shifts of the real process.  So each printed value is
// the id of the student that leaves, as required.
//
// Complexity
// ----------
// Time  O((n + q) log(n + q)), memory O(n + q log(m + q)) integers
// (one new segment-tree node per level of each update, <= 42 per event).
//
// Subtask coverage (all with the same code path)
// ----------------------------------------------
//  1-6    n,m <= 1000, q <= 500      -> yes
//  7-10   n,m <= 5e4,  q <= 500      -> yes
//  11-16  all events have x = 1      -> yes (no special case needed)
//  17,18  n,m,q <= 1e5               -> yes
//  19,20  n,m,q <= 3e5               -> yes
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

static int n, m, q;

// ---------------- fast input / output ----------------
// The buffer size is a macro only so that the stress harness can rebuild the
// program with a tiny buffer (-DLOJ_READ_BUF=13) and prove that a number split
// across a buffer refill is still read correctly; the judge build keeps 64 KiB.
#ifndef LOJ_READ_BUF
#define LOJ_READ_BUF (1 << 16)
#endif
static char inBuf[LOJ_READ_BUF];
static int inPos = 0, inLen = 0;
static inline bool fillIn() {
    inLen = (int)fread(inBuf, 1, LOJ_READ_BUF, stdin);
    inPos = 0;
    return inLen > 0;
}
static inline int readInt() {
    int c;
    while (true) {
        if (inPos == inLen) { if (!fillIn()) return -1; }
        c = inBuf[inPos];
        if (c > ' ') break;
        ++inPos;
    }
    int sgn = 1;
    if (c == '-') { sgn = -1; ++inPos; }
    long long v = 0;
    while (true) {
        // refill *inside* the digit loop: a token may start near the buffer end
        if (inPos == inLen) { if (!fillIn()) break; }
        c = inBuf[inPos];
        if (c <= ' ') break;
        v = v * 10 + (c - '0');
        ++inPos;
    }
    return (int)(sgn * v);
}

static char outBuf[1 << 16];
static int outPos = 0;
static inline void flushOut() { fwrite(outBuf, 1, outPos, stdout); outPos = 0; }
static inline void writeLL(long long v) {
    if (outPos > (1 << 16) - 32) flushOut();
    if (v == 0) { outBuf[outPos++] = '0'; outBuf[outPos++] = '\n'; return; }
    char tmp[24];
    int t = 0;
    while (v > 0) { tmp[t++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (t > 0) outBuf[outPos++] = tmp[--t];
    outBuf[outPos++] = '\n';
}

// ---------------- last column: Fenwick over presence bits ----------------
static int *fw = 0;
static int FWn = 0;
static inline void fwAdd(int i, int v) {
    for (; i <= FWn; i += i & -i) fw[i] += v;
}
static int fwKth(int k) {  // smallest index with prefix sum >= k (1 <= k <= total)
    int idx = 0;
    int pw = 1;
    while ((pw << 1) <= FWn) pw <<= 1;
    for (; pw; pw >>= 1) {
        int nx = idx + pw;
        if (nx <= FWn && fw[nx] < k) { idx = nx; k -= fw[nx]; }
    }
    return idx + 1;
}

// ---------------- rows: dynamically opened segment tree ----------------
static int *segL = 0, *segR = 0, *segC = 0;
static int nodeTot = 0, nodeCap = 0;
static inline int newNode() {
    ++nodeTot;
    // capacity is proved sufficient (<= 42 nodes per event); never clamp silently
    if (nodeTot >= nodeCap) {
        fprintf(stderr, "segment tree node pool exhausted: %d\n", nodeTot);
        exit(1);
    }
    segL[nodeTot] = 0;
    segR[nodeTot] = 0;
    segC[nodeTot] = 0;
    return nodeTot;
}

static int V = 0;   // positions 1..V are addressable in a row tree
static int L0 = 0;  // initially present positions are exactly 1..L0 (= m-1)

static inline int fullCnt(int lo, int hi) {
    int h = hi < L0 ? hi : L0;
    return h >= lo ? h - lo + 1 : 0;
}
static inline int cntOf(int nd, int lo, int hi) {
    return nd ? segC[nd] : fullCnt(lo, hi);
}
static int kthPos(int nd, int k, int lo, int hi) {
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        int c = cntOf(nd ? segL[nd] : 0, lo, mid);
        if (k <= c) {
            nd = nd ? segL[nd] : 0;
            hi = mid;
        } else {
            k -= c;
            nd = nd ? segR[nd] : 0;
            lo = mid + 1;
        }
    }
    return lo;
}
static void update(int &nd, int lo, int hi, int pos, int delta) {
    if (!nd) {
        nd = newNode();
        segC[nd] = fullCnt(lo, hi);  // a node that was never opened is "full up to L0"
    }
    segC[nd] += delta;
    if (lo == hi) return;
    int mid = (lo + hi) >> 1;
    if (pos <= mid) update(segL[nd], lo, mid, pos, delta);
    else update(segR[nd], mid + 1, hi, pos, delta);
}

int main() {
    n = readInt();
    m = readInt();
    q = readInt();
    if (n < 0 || m < 0 || q < 0) return 0;

    L0 = m - 1;
    V = L0 + q + 2;
    if (V < 2) V = 2;

    nodeCap = 44 * (long long)q + 8 > 2147483000LL ? 2147483000 : (int)(44 * (long long)q + 8);
    segL = (int *)calloc((size_t)nodeCap, sizeof(int));
    segR = (int *)calloc((size_t)nodeCap, sizeof(int));
    segC = (int *)calloc((size_t)nodeCap, sizeof(int));
    if (!segL || !segR || !segC) { fprintf(stderr, "alloc failed\n"); return 1; }

    vector<int> root(n + 1, 0);
    vector<vector<long long> > rowTail(n + 1);

    FWn = n + q + 2;
    fw = (int *)calloc((size_t)FWn + 1, sizeof(int));
    if (!fw) { fprintf(stderr, "alloc failed\n"); return 1; }
    // initial presence: slots 1..n are present, everything after is empty
    for (int i = 1; i <= FWn; ++i) {
        int lo = i - (i & -i);
        int val = (i < n ? i : n) - lo;
        fw[i] = val > 0 ? val : 0;
    }

    vector<long long> lasTail;
    lasTail.reserve((size_t)q + 1);
    int lasCnt = 0;

    for (int e = 0; e < q; ++e) {
        int x = readInt();
        int y = readInt();
        // The statement guarantees 1 <= x <= n and 1 <= y <= m.  The next
        // three lines are a plain guard for that promised range (identity on every
        // legal input, no computed value is ever clamped); removing them is an
        // equivalent mutant, see the verification notes.
        if (x < 1) x = 1;
        if (x > n) x = n;
        if (y > m) y = m;
        long long ans;
        if (y >= m) {
            // the student leaves from column m: delete rank x of C, append to C
            int p = fwKth(x);
            if (p <= n) ans = (long long)p * m;
            else ans = lasTail[(size_t)(p - n - 1)];
            fwAdd(p, -1);
            lasTail.push_back(ans);
            ++lasCnt;
            fwAdd(n + lasCnt, 1);
        } else {
            // take rank y of row x
            int p = kthPos(root[x], y, 1, V);
            if (p <= L0) ans = (long long)(x - 1) * m + p;
            else ans = rowTail[x][(size_t)(p - L0 - 1)];
            update(root[x], 1, V, p, -1);
            // take rank x of the last column
            int p2 = fwKth(x);
            long long u;
            if (p2 <= n) u = (long long)p2 * m;
            else u = lasTail[(size_t)(p2 - n - 1)];
            fwAdd(p2, -1);
            // that student joins the tail of row x
            int np = L0 + (int)rowTail[x].size() + 1;
            update(root[x], 1, V, np, +1);
            rowTail[x].push_back(u);
            // the leaving student joins the tail of column m
            lasTail.push_back(ans);
            ++lasCnt;
            fwAdd(n + lasCnt, 1);
        }
        writeLL(ans);
    }
    flushOut();
    return 0;
}
