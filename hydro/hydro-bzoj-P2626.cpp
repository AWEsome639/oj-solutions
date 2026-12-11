// bzoj P2626 JZPFAR -- k-th farthest point (squared distance rules the order).
// Tie rule: equal distance -> smaller index counts as farther.
// Global key order used by every step: (distance DESC, index ASC).
//
// Two engines, chosen from the shape of the input:
//   A) linear scan over a reduced candidate list  (few distinct points / small m*|C|)
//   B) balanced kd-tree with max-corner bbox pruning (many distinct points)
// Both return the same key ordering, so the answers are identical.
//
// Candidate reduction: if the (j<=K)-th farthest point sits on position p, at most
// K-1 points of p can rank ahead of it, so only the first min(count,K) indices at
// each distinct position ever matter. Grouping also collapses duplicate positions.
#include <cstdio>
#include <algorithm>
#include <cstdlib>
#include <cstring>

static const int MAXN = 100005;
static const int SMALLK = 48;
static const long long SCAN_LIMIT = 10000000LL;  // cn * m below this -> engine A

static int n, m;
static int px[MAXN], py[MAXN];

static int* qxs;
static int* qys;
static int* qks;

static int cand[MAXN];
static int cn;

// ---------------- k-best containers ----------------
struct BestArr {  // k <= SMALLK: sorted array, descending by (dist, then smaller index)
    long long d[SMALLK];
    int id[SMALLK];
    int cnt, k;
    inline void reset(int kk) { cnt = 0; k = kk; }
    inline bool better(long long nd, int ni) const {
        return nd > d[cnt - 1] || (nd == d[cnt - 1] && ni < id[cnt - 1]);
    }
    inline void add(long long nd, int ni) {
        int j;
        if (cnt < k) { j = cnt; ++cnt; } else { j = k - 1; }
        while (j > 0 && (d[j - 1] < nd || (d[j - 1] == nd && ni < id[j - 1]))) {
            d[j] = d[j - 1];
            id[j] = id[j - 1];
            --j;
        }
        d[j] = nd;
        id[j] = ni;
    }
    inline long long thD() const { return d[k - 1]; }
    inline int thI() const { return id[k - 1]; }
    inline int answer() const { return id[k - 1]; }
};

struct BestHeap {  // any k: min-heap of the k best kept, top = worst
    long long* d;
    int* id;
    int cnt, k;
    inline void reset(int kk) { cnt = 0; k = kk; }
    // key(a) below key(b): slot a ranks worse (smaller distance, or equal distance and larger index)
    inline bool keyLess(int a, int b) const { return d[a] < d[b] || (d[a] == d[b] && id[a] > id[b]); }
    inline void swapSlot(int a, int b) {
        long long td = d[a]; d[a] = d[b]; d[b] = td;
        int ti = id[a]; id[a] = id[b]; id[b] = ti;
    }
    inline bool better(long long nd, int ni) const {
        return nd > d[0] || (nd == d[0] && ni < id[0]);
    }
    inline void add(long long nd, int ni) {
        if (cnt < k) {  // grow: sift the new slot up while it ranks worse than its parent
            int i = cnt++;
            d[i] = nd; id[i] = ni;
            while (i > 0) {
                int p = (i - 1) >> 1;
                if (!keyLess(i, p)) break;
                swapSlot(p, i);
                i = p;
            }
            return;
        }
        d[0] = nd; id[0] = ni;  // replace the worst kept, sift down
        int i = 0;
        for (;;) {
            int l = 2 * i + 1, r = l + 1, w = i;
            if (l < k && keyLess(l, w)) w = l;
            if (r < k && keyLess(r, w)) w = r;
            if (w == i) break;
            swapSlot(w, i);
            i = w;
        }
    }
    inline long long thD() const { return d[0]; }
    inline int thI() const { return id[0]; }
    inline int answer() const { return id[0]; }
};

// ---------------- engine B: kd-tree ----------------
// 40 bytes per node: bbox 16, children 8, point 8, index 4, subtree min index 4.
struct Node {
    int mnx, mxx, mny, mxy;
    int lc, rc;
    int x, y;
    int id;
    int minid;
};
static Node* tr;
static int tot;
static const int STK = 96;

struct BPoint {
    int x, y, id;
};
static BPoint* bp;

struct CmpX {
    bool operator()(const BPoint& a, const BPoint& b) const { return a.x < b.x; }
};
struct CmpY {
    bool operator()(const BPoint& a, const BPoint& b) const { return a.y < b.y; }
};
// sliding-midpoint splits: split at the bbox midpoint so both children keep about
// half of the parent box (tighter boxes -> better pruning). Falls back to the
// median split when that would leave a very small side.
struct LessXMid {
    int v;
    bool operator()(const BPoint& a) const { return a.x < v; }
};
struct LessYMid {
    int v;
    bool operator()(const BPoint& a) const { return a.y < v; }
};

static int buildTree(int lo, int hi) {
    int mnx = bp[lo].x, mxx = mnx, mny = bp[lo].y, mxy = mny, mnid = bp[lo].id;
    for (int i = lo + 1; i < hi; i++) {
        int x = bp[i].x, y = bp[i].y, id = bp[i].id;
        if (x < mnx) mnx = x;
        else if (x > mxx) mxx = x;
        if (y < mny) mny = y;
        else if (y > mxy) mxy = y;
        if (id < mnid) mnid = id;
    }
    int id = ++tot;
    Node* nd = &tr[id];
    nd->mnx = mnx; nd->mxx = mxx; nd->mny = mny; nd->mxy = mxy;
    nd->minid = mnid;
    if (hi - lo == 1) {
        nd->x = bp[lo].x; nd->y = bp[lo].y; nd->id = bp[lo].id;
        nd->lc = -1; nd->rc = -1;
        return id;
    }
    int mid = -1;
    int total = hi - lo;
    bool wideX = ((long long)mxx - mnx >= (long long)mxy - mny);
    if (total >= 16) {
        BPoint* cutp;
        if (wideX) {
            LessXMid pred; pred.v = (int)(((long long)mnx + mxx) >> 1);
            cutp = std::partition(bp + lo, bp + hi, pred);
        } else {
            LessYMid pred; pred.v = (int)(((long long)mny + mxy) >> 1);
            cutp = std::partition(bp + lo, bp + hi, pred);
        }
        int nl = (int)(cutp - (bp + lo));
        int nr = total - nl;
        if (nl * 4 >= total && nr * 4 >= total) mid = lo + nl;  // keep the box split
    }
    if (mid < 0) {
        mid = (lo + hi) >> 1;
        if (wideX) std::nth_element(bp + lo, bp + mid, bp + hi, CmpX());
        else std::nth_element(bp + lo, bp + mid, bp + hi, CmpY());
    }
    nd->x = bp[mid].x; nd->y = bp[mid].y; nd->id = bp[mid].id;
    nd->lc = buildTree(lo, mid);
    nd->rc = (mid + 1 < hi) ? buildTree(mid + 1, hi) : -1;
    return id;
}

// squared distance from the query to the farthest corner of the node bbox
static inline long long boxBound(int id, long long qx, long long qy) {
    const Node* nd = &tr[id];
    long long ax = qx - nd->mnx, bx = qx - nd->mxx;
    if (ax < 0) ax = -ax;
    if (bx < 0) bx = -bx;
    long long ay = qy - nd->mny, by = qy - nd->mxy;
    if (ay < 0) ay = -ay;
    if (by < 0) by = -by;
    if (bx > ax) ax = bx;
    if (by > ay) ay = by;
    return ax * ax + ay * ay;
}

template <class B>
static int queryTree(long long qx, long long qy, int k, B* kb) {
    int sid[STK];
    long long sub[STK];
    kb->reset(k);
    sid[0] = 1;
    sub[0] = boxBound(1, qx, qy);
    int top = 1;
    long long th = 0;
    int thi = 0;
    while (top > 0) {
        --top;
        int id = sid[top];
        if (kb->cnt == k) {
            long long ub = sub[top];
            if (ub < th || (ub == th && tr[id].minid >= thi)) continue;
        }
        const Node* nd = &tr[id];
        long long dx = qx - nd->x, dy = qy - nd->y;
        long long dist = dx * dx + dy * dy;
        if (kb->cnt < k || kb->better(dist, nd->id)) {
            kb->add(dist, nd->id);
            if (kb->cnt == k) { th = kb->thD(); thi = kb->thI(); }
        }
        int c0 = nd->lc, c1 = nd->rc;
        if (c0 < 0 && c1 < 0) continue;
        if (c0 < 0 || c1 < 0) {  // single child (tree of even size)
            int c = (c0 < 0) ? c1 : c0;
            long long u = boxBound(c, qx, qy);
            if (kb->cnt != k || !(u < th || (u == th && tr[c].minid >= thi))) {
                sub[top] = u; sid[top] = c; ++top;
            }
            continue;
        }
        long long ua = boxBound(c0, qx, qy);
        long long ub = boxBound(c1, qx, qy);
        int a = c0, b = c1;
        if (ua > ub) {  // b is the better child
            int t = a; a = b; b = t;
            long long tu = ua; ua = ub; ub = tu;
        }
        // a carries the smaller bound: push it first so b (larger bound) is popped first
        if (kb->cnt == k) {
            if (!(ua < th || (ua == th && tr[a].minid >= thi))) { sub[top] = ua; sid[top] = a; ++top; }
            if (!(ub < th || (ub == th && tr[b].minid >= thi))) { sub[top] = ub; sid[top] = b; ++top; }
        } else {
            sub[top] = ua; sid[top] = a; ++top;
            sub[top] = ub; sid[top] = b; ++top;
        }
    }
    return kb->answer();
}

// ---------------- engine A: linear scan over candidates ----------------
template <class B>
static int queryScan(long long qx, long long qy, int k, B* kb) {
    kb->reset(k);
    int i = 0;
    int pre = cn < k ? cn : k;
    for (; i < pre; i++) {
        int p = cand[i];
        long long dx = qx - px[p], dy = qy - py[p];
        kb->add(dx * dx + dy * dy, p);
    }
    for (; i < cn; i++) {
        int p = cand[i];
        long long dx = qx - px[p], dy = qy - py[p];
        long long dd = dx * dx + dy * dy;
        if (kb->better(dd, p)) kb->add(dd, p);
    }
    return kb->answer();
}

// ---------------- duplicate discovery ----------------
static unsigned long long probeTab[1 << 16];
static unsigned char probeUsed[1 << 16];

static bool probeDup() {
    int samples = n < 8192 ? n : 8192;
    int stride = n / samples;
    if (stride < 1) stride = 1;
    memset(probeUsed, 0, sizeof(probeUsed));
    for (int i = 1; i <= n; i += stride) {
        unsigned long long key = ((unsigned long long)(unsigned)px[i] << 32) | (unsigned)py[i];
        unsigned h = (unsigned)((key * 0x9E3779B97F4A7C15ULL) >> 48) & 0xFFFFu;
        for (;;) {
            if (!probeUsed[h]) { probeUsed[h] = 1; probeTab[h] = key; break; }
            if (probeTab[h] == key) return true;
            h = (h + 1) & 0xFFFFu;
        }
    }
    return false;
}

static int radixA[MAXN], radixB[MAXN];
static int cnt16[1 << 16];

static void countPass(const int* src, int* dst, int cnt, const int* key, int shift) {
    int* c = cnt16;
    for (int i = 0; i < (1 << 16); i++) c[i] = 0;
    for (int i = 0; i < cnt; i++) c[((unsigned)key[src[i]] >> shift) & 0xFFFFu]++;
    int s = 0;
    for (int i = 0; i < (1 << 16); i++) { int t = c[i]; c[i] = s; s += t; }
    for (int i = 0; i < cnt; i++) {
        int p = src[i];
        dst[c[((unsigned)key[p] >> shift) & 0xFFFFu]++] = p;
    }
}

// stable radix sort of 1..n by (px, py): equal keys keep ascending index order
static void sortByCoord() {
    for (int i = 0; i < n; i++) radixA[i] = i + 1;
    countPass(radixA, radixB, n, py, 0);
    countPass(radixB, radixA, n, py, 16);
    countPass(radixA, radixB, n, px, 0);
    countPass(radixB, radixA, n, px, 16);
}

// keep only the first min(count,K) indices of every distinct position
static void buildCandidates(int K) {
    cn = 0;
    int i = 0;
    while (i < n) {
        int x0 = px[radixA[i]], y0 = py[radixA[i]];
        int j = i + 1;
        while (j < n && px[radixA[j]] == x0 && py[radixA[j]] == y0) ++j;
        int cap = j - i;
        if (cap > K) cap = K;
        for (int t = 0; t < cap; t++) cand[cn++] = radixA[i + t];
        i = j;
    }
}

// ---------------- driver ----------------
static char* obuf;
static int opos;

static inline void emit(int v) {
    char tmp[12];
    int t = 0;
    if (v == 0) tmp[t++] = '0';
    while (v > 0) { tmp[t++] = (char)('0' + v % 10); v /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { return 0; }
    int given = n;
    if (n > MAXN - 1) n = MAXN - 1;  // keep scanning aligned even if n is over the limit
    for (int i = 1; i <= given; i++) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) return 0;
        if (i <= n) { px[i] = x; py[i] = y; }
    }
    if (scanf("%d", &m) != 1) return 0;
    if (m < 0) m = 0;
    qxs = (int*)malloc(sizeof(int) * (size_t)(m + 1));
    qys = (int*)malloc(sizeof(int) * (size_t)(m + 1));
    qks = (int*)malloc(sizeof(int) * (size_t)(m + 1));
    obuf = (char*)malloc((size_t)m * 12 + 16);
    if (!qxs || !qys || !qks || !obuf) return 0;
    int K = 1;
    for (int q = 0; q < m; q++) {
        int x, y, k;
        if (scanf("%d %d %d", &x, &y, &k) != 3) { m = q; break; }
        if (k < 1) k = 1;
        if (k > n) k = n;
        qxs[q] = x; qys[q] = y; qks[q] = k;
        if (k > K) K = k;
    }
    if (m <= 0) { return 0; }

    if (probeDup()) {
        sortByCoord();
        buildCandidates(K);
    } else {
        cn = n;
        for (int i = 0; i < n; i++) cand[i] = i + 1;
    }

    opos = 0;
    bool smallK = (K <= SMALLK);
    BestHeap hb;
    long long* hd = 0;
    int* hi = 0;
    if (!smallK) {
        hd = (long long*)malloc(sizeof(long long) * (size_t)(K + 1));
        hi = (int*)malloc(sizeof(int) * (size_t)(K + 1));
        if (!hd || !hi) return 0;
        hb.d = hd;
        hb.id = hi;
    }

    bool useScan;
#ifdef FORCE_A
    useScan = true;
#elif defined(FORCE_B)
    useScan = false;
#else
    useScan = ((long long)cn * (long long)m <= SCAN_LIMIT);
#endif
    if (useScan) {
        for (int q = 0; q < m; q++) {
            int ans;
            if (smallK) { BestArr kb; ans = queryScan(qxs[q], qys[q], qks[q], &kb); }
            else { hb.reset(qks[q]); ans = queryScan(qxs[q], qys[q], qks[q], &hb); }
            emit(ans);
        }
    } else {
        bp = (BPoint*)malloc(sizeof(BPoint) * (size_t)(cn + 1));
        tr = (Node*)malloc(sizeof(Node) * (size_t)(cn + 2));
        if (!bp || !tr) return 0;
        for (int i = 0; i < cn; i++) {
            int p = cand[i];
            bp[i].x = px[p]; bp[i].y = py[p]; bp[i].id = p;
        }
        tot = 0;
        buildTree(0, cn);
        for (int q = 0; q < m; q++) {
            int ans;
            if (smallK) { BestArr kb; ans = queryTree(qxs[q], qys[q], qks[q], &kb); }
            else { hb.reset(qks[q]); ans = queryTree(qxs[q], qys[q], qks[q], &hb); }
            emit(ans);
        }
    }
    fwrite(obuf, 1, (size_t)opos, stdout);
    return 0;
}
