// LOJ 503 - "ZQC's Classroom" (LibreOJ beta Round)
//
// ---------------------------------------------------------------------------
// 1. Reduction
// ---------------------------------------------------------------------------
// Let the i-th vector be (ax[i], ay[i]); all components are even.
// Define Px[0] = 1, Px[i] = 1 + ax[1] + ... + ax[i]  (and Py the same with ay).
// Every Px/Py is odd, hence never 0, so segment i (from P[i-1] to P[i])
// crosses the y-axis iff Px[i-1] and Px[i] have opposite signs.  The two axes
// are independent, therefore the answer is
//        f(Px) + f(Py),   f(P) = #{ i : sign(P[i-1]) != sign(P[i]) }.
// So one routine solves one coordinate; we run it twice (x and y).
//
// ---------------------------------------------------------------------------
// 2. Per-coordinate formula
// ---------------------------------------------------------------------------
// Put lo[j] = min(P[j], P[j+1]), hi[j] = max(P[j], P[j+1]) for j = 0..n-1.
// All values are odd, so lo[j] != 0, hi[j] != 0.  A segment crosses the axis
// iff lo[j] < 0 < hi[j].  Since lo[j] < hi[j], each pair j is in exactly one
// of three disjoint cases:  hi[j] < 0 (both negative), lo[j] > 0 (both
// positive), or lo[j] < 0 < hi[j] (crossing).  Hence
//        f(P) = n - #{ j : hi[j] < 0 } - #{ j : lo[j] > 0 }.
//
// ---------------------------------------------------------------------------
// 3. Pointer split (the key observation)
// ---------------------------------------------------------------------------
// Keep the pointer at position p (1..n) and let x = P[p].
// A modification of vector p adds the same delta to P[i] for every i >= p.
// Therefore:
//   * every pair j < p is never touched again by operations at positions >= p;
//   * every pair j >= p is translated as a whole by delta.
// Maintain:
//   ans  = number of crossing pairs among j = 0..p-1,
//   two multisets MLO, MHI holding `stored = actual - shift` for j >= p,
//   where `shift` is the accumulated sum of deltas applied so far.
// Then actual = stored + shift, and a C operation only does shift += delta:
// the multisets are never scanned.  Only crossing a pair (B/F moves p by one)
// inserts or erases one element.
//
// Query:  #{ j >= p : lo[j] > 0 } = #{ stored_lo >= -shift }   (values odd)
//         #{ j >= p : hi[j] < 0 } = #{ stored_hi <= -shift }
//         (hi[j] < 0  <=>  hi[j] <= 0  because hi[j] is odd)
//        answer for this axis = ans + (n - p)
//                               - count_ge(MLO, -shift) - count_le(MHI, -shift).
//
// Complexity: B/F -> 4 multiset updates, C -> O(1), Q -> 4 counting queries.
// Total O((n + q) log n).  Because every inserted value is known only after
// simulating the operations once, we first replay the whole input with
// collection enabled, compress the values, and then replay it for real using
// one Fenwick tree per multiset.
//
// ---------------------------------------------------------------------------
// 4. Why the old submission was slow
// ---------------------------------------------------------------------------
// The old local draft maintained explicitly the number of sign changes of a
// prefix array with suffix adds using sqrt decomposition: O(n/B) blocks touched
// per C operation plus O(B log B) rebuilding, i.e. O((n+q) sqrt(n) log n).
// LOJ measured 8.2-8.4 s against a 1000 ms limit (TLE 20).  This version is
// O((n + q) log n) and touches no block at all.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;

static const int MAXN = 100005;
static const int MAXQ = 300005;

int n, qn;
ll ix[MAXN], iy[MAXN];      // original vectors (restored before each replay)
ll ax[MAXN], ay[MAXN];      // working copy
struct Op { char c; ll u, v; };
static Op ops[MAXQ];

// Four multisets of stored values: 0 = x/lo, 1 = x/hi, 2 = y/lo, 3 = y/hi.
static vector<ll> pool[4];
static vector<int> bitv[4];
static int curCnt[4];
static int mode_;           // 0 = collect values, 1 = solve

static inline void bitAdd(vector<int> &b, int i, int v) {
    int m = (int)b.size() - 1;
    for (; i <= m; i += i & -i) b[i] += v;
}
static inline int bitSum(const vector<int> &b, int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += b[i];
    return s;
}

static inline void addVal(int t, ll v) {
    if (mode_ == 0) { pool[t].push_back(v); return; }
    int pos = (int)(lower_bound(pool[t].begin(), pool[t].end(), v) - pool[t].begin()) + 1;
    bitAdd(bitv[t], pos, 1);
    curCnt[t]++;
}
static inline void delVal(int t, ll v) {
    if (mode_ == 0) return;
    int pos = (int)(lower_bound(pool[t].begin(), pool[t].end(), v) - pool[t].begin()) + 1;
    bitAdd(bitv[t], pos, -1);
    curCnt[t]--;
}
static inline int leCnt(int t, ll v) {   // #{ stored <= v }
    if (mode_ == 0) return 0;
    int pos = (int)(upper_bound(pool[t].begin(), pool[t].end(), v) - pool[t].begin());
    return bitSum(bitv[t], pos);
}
static inline int geCnt(int t, ll v) {   // #{ stored >= v }
    if (mode_ == 0) return 0;
    int pos = (int)(lower_bound(pool[t].begin(), pool[t].end(), v) - pool[t].begin());
    return curCnt[t] - bitSum(bitv[t], pos);
}

static void run() {
    ll x = 1, y = 1;          // x = Px[p], y = Py[p]
    ll sx = 0, sy = 0;        // shift (accumulated deltas) per axis
    ll ansx = 0, ansy = 0;    // crossing pairs strictly left of the pointer
    int pot = 0;

    // Pointer starts "before" the first vector: pairs 0..n-1 all stored.
    for (int i = 1; i <= n; i++) {
        addVal(0, min(x, x + ax[i]));
        addVal(1, max(x, x + ax[i]));
        addVal(2, min(y, y + ay[i]));
        addVal(3, max(y, y + ay[i]));
        x += ax[i];
        y += ay[i];
    }
    x = 1; y = 1;

    // Move the pointer onto vector 1: pair 0 becomes "frozen".
    ++pot;
    delVal(0, min(x, x + ax[pot]) - sx);
    delVal(1, max(x, x + ax[pot]) - sx);
    delVal(2, min(y, y + ay[pot]) - sy);
    delVal(3, max(y, y + ay[pot]) - sy);
    if (x * (x + ax[pot]) < 0) ansx++;
    if (y * (y + ay[pot]) < 0) ansy++;
    x += ax[pot];
    y += ay[pot];

    for (int k = 0; k < qn; k++) {
        char c = ops[k].c;
        if (c == 'F') {
            if (pot == n) continue;
            ++pot;
            delVal(0, min(x, x + ax[pot]) - sx);
            delVal(1, max(x, x + ax[pot]) - sx);
            delVal(2, min(y, y + ay[pot]) - sy);
            delVal(3, max(y, y + ay[pot]) - sy);
            if (x * (x + ax[pot]) < 0) ansx++;
            if (y * (y + ay[pot]) < 0) ansy++;
            x += ax[pot];
            y += ay[pot];
        } else if (c == 'B') {
            if (pot == 1) continue;
            x -= ax[pot];
            y -= ay[pot];
            if (x * (x + ax[pot]) < 0) ansx--;
            if (y * (y + ay[pot]) < 0) ansy--;
            addVal(0, min(x, x + ax[pot]) - sx);
            addVal(1, max(x, x + ax[pot]) - sx);
            addVal(2, min(y, y + ay[pot]) - sy);
            addVal(3, max(y, y + ay[pot]) - sy);
            --pot;
        } else if (c == 'C') {
            ll nx = ops[k].u, ny = ops[k].v;
            // Pair (pot-1, pot) changes its right endpoint only.
            if (x * (x - ax[pot]) < 0) ansx--;
            if (y * (y - ay[pot]) < 0) ansy--;
            x += nx - ax[pot];
            y += ny - ay[pot];
            sx += nx - ax[pot];
            sy += ny - ay[pot];
            ax[pot] = nx;
            ay[pot] = ny;
            if (x * (x - nx) < 0) ansx++;
            if (y * (y - ny) < 0) ansy++;
        } else { // 'Q'
            if (mode_ == 0) continue;
            long long res = ansx + ansy;
            res += (long long)(n - pot)
                 - ((long long)geCnt(0, -sx) + (long long)leCnt(1, -sx));
            res += (long long)(n - pot)
                 - ((long long)geCnt(2, -sy) + (long long)leCnt(3, -sy));
            printf("%lld\n", res);
        }
    }
}

// --------------------------- input ---------------------------
static char rbuf[1 << 20];
static int rlen = 0, rpos = 0;
static inline int gc() {
    if (rpos == rlen) {
        rlen = (int)fread(rbuf, 1, sizeof(rbuf), stdin);
        rpos = 0;
        if (rlen <= 0) return -1;
    }
    return (unsigned char)rbuf[rpos++];
}
static inline ll readInt() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return neg ? -v : v;
}
static inline char readChar() {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    return (char)c;
}

int main() {
    n = (int)readInt();
    for (int i = 1; i <= n; i++) { ix[i] = readInt(); iy[i] = readInt(); }
    qn = (int)readInt();
    for (int k = 0; k < qn; k++) {
        char c = readChar();
        ops[k].c = c;
        ops[k].u = ops[k].v = 0;
        if (c == 'C') { ops[k].u = readInt(); ops[k].v = readInt(); }
    }

    // Replay 1: collect every value that can ever be inserted.
    mode_ = 0;
    memcpy(ax, ix, sizeof(ll) * (n + 1));
    memcpy(ay, iy, sizeof(ll) * (n + 1));
    run();

    for (int t = 0; t < 4; t++) {
        sort(pool[t].begin(), pool[t].end());
        pool[t].erase(unique(pool[t].begin(), pool[t].end()), pool[t].end());
        bitv[t].assign(pool[t].size() + 1, 0);
        curCnt[t] = 0;
    }

    // Replay 2: real answers.
    mode_ = 1;
    memcpy(ax, ix, sizeof(ll) * (n + 1));
    memcpy(ay, iy, sizeof(ll) * (n + 1));
    run();
    return 0;
}
