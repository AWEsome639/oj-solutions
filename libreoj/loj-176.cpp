// LOJ 176  Kinetic Segment Tree (kinetic tournament tree)
//
// Model: the q operations are applied to n items.  Item i is a line
//     f_i(t) = k_i * t + b_i
// where t is the "global time" (never stored explicitly) and (k_i, b_i) are
// the CURRENT k_i and the CURRENT value B_i.  Operation 1 (add X to every
// B_i) changes the value of item i by k_i * X, i.e. it advances the time of
// every item by X.  Operation 3 rewrites one item.  Operation 2 asks for the
// Y-th largest value inside a range at the current time (Y <= 30).
//
// This is the classical kinetic tournament tree:
//   * node stores the currently winning line `mx` of its subtree, the sum
//     `tg` of time that still has to be propagated to the children, and
//     `dl` = the amount of time that may pass before the relative order of
//     some two lines of this subtree changes (INF when the order is stable
//     forever, i.e. when the losers grow no faster than the winners).
//   * a full-cover "advance time by v" is O(1): shift mx, tg += v, dl -= v.
//     If dl becomes <= 0 the node is repaired by pushing the pending time
//     down and repairing the children whose dl also became non positive,
//     then pulling.  Every repair consumes at least one order inversion, so
//     the total number of repairs is amortised (each pair of lines can only
//     swap once, the time axis is monotone).
//   * k-th largest with k <= 30: decompose [L,R] into O(log n) canonical
//     nodes, keep them in a max-heap keyed by their stored maximum, and repeat
//     Y times: pop the region with the largest maximum, descend inside it to
//     the leaf that carries that maximum (pushing every sibling met on the way
//     back into the heap) and drop that leaf.  Every leaf is produced exactly
//     once, so the Y-th popped value is the Y-th largest.  Cost O(Y log n).
//
// Why it is correct (the invariants maintained by build/pull/pushDown/repair):
//   (I1) mx[p] is the maximum of the leaves of p at the current time.
//   (I2) dl[p] equals min(l <= R) of "the number of time units that may still
//        pass before some two leaves of p change their relative order"
//        (INF when no pair inside p can ever swap again).  It is
//        min(dl[left], dl[right], overtake(win, lose)) in pull(); a pending
//        time shift v subtracts v from dl (applyAdd), which is exactly the
//        same quantity shifted in time.
//   (I3) whenever a line stops being the maximum, i.e. its pair swaps, the
//        swap is *consumed*: the time axis only ever moves forward (X >= 1),
//        so a given unordered pair (i,j) can swap at most once.  Therefore the
//        total number of repairs over the whole run is O(n log n + q log n)
//        and the amortised cost of the kinetic part is O((n+q) log^2 n).
//   Because (I2) > 0 guarantees that no order change happened yet, an update
//   that finds dl[p] > 0 only has to shift mx[p]; if dl[p] <= 0 it pushes the
//   pending time down and repairs the children whose dl also became <= 0,
//   which restores (I1).  pushDown therefore never leaves a child with
//   dl <= 0 unsettled, which is why an extra repair there is only defensive.
//
// Answer values fit in int64: |B| <= 1e18 and the total drift is bounded by
// |K| * sum(X) <= 1e6 * (2e5 * 1e6) = 1e6 * 2e11 = 2e17, so no intermediate
// exceeds 2.4e18 (also checked with -fsanitize=undefined on max-size input).
#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 200005;
static const ll INF = (ll)4000000000000000000LL;   // 4e18

struct Line { ll k, b; int id; };

// strict order on lines at the CURRENT time; ties on the value are broken by
// the slope (the faster growing line wins) and finally by the position, so
// that the order is total and deterministic.
static inline bool lless(const Line &x, const Line &y) {
    if (x.b != y.b) return x.b < y.b;
    if (x.k != y.k) return x.k < y.k;
    return x.id < y.id;
}

// smallest t >= 1 with lose(t) > win(t); INF when lose never overtakes win.
// precondition: win >= lose at the current time.
static inline ll overtake(const Line &win, const Line &lose) {
    if (lose.k <= win.k) return INF;
    ll diff = win.b - lose.b;              // >= 0
    ll dk   = lose.k - win.k;              // >= 1
    return diff / dk + 1;
}

static Line mx[MAXN << 2];
static ll   tg[MAXN << 2];
static ll   dl[MAXN << 2];

static inline void applyAdd(int p, ll v) {
    tg[p] += v;
    dl[p] -= v;
    mx[p].b += mx[p].k * v;
}

// pull node p from its children (children must be settled)
static inline void pull(int p) {
    int L = p << 1, R = L | 1;
    Line w, l;
    if (lless(mx[L], mx[R])) { w = mx[R]; l = mx[L]; }
    else                     { w = mx[L]; l = mx[R]; }
    mx[p] = w;
    ll d = dl[L] < dl[R] ? dl[L] : dl[R];
    ll t = overtake(w, l);
    dl[p] = d < t ? d : t;
}

static void repair(int p, int l, int r);   // forward

// push the pending time shift of p into its children and settle them
static void pushDown(int p, int l, int r) {
    ll v = tg[p];
    if (!v) return;
    tg[p] = 0;
    int m = (l + r) >> 1, L = p << 1, R = L | 1;
    applyAdd(L, v);
    applyAdd(R, v);
    if (l != r) {
        if (dl[L] <= 0) repair(L, l, m);
        if (dl[R] <= 0) repair(R, m + 1, r);
    }
}

static void repair(int p, int l, int r) {
    if (l == r) { dl[p] = INF; return; }
    int m = (l + r) >> 1;
    pushDown(p, l, r);
    if (dl[p << 1]     <= 0) repair(p << 1, l, m);
    if (dl[p << 1 | 1] <= 0) repair(p << 1 | 1, m + 1, r);
    pull(p);
}

static void build(int p, int l, int r, ll *kk, ll *bb) {
    tg[p] = 0;
    if (l == r) {
        mx[p].k = kk[l]; mx[p].b = bb[l]; mx[p].id = l;
        dl[p] = INF;
        return;
    }
    int m = (l + r) >> 1;
    build(p << 1, l, m, kk, bb);
    build(p << 1 | 1, m + 1, r, kk, bb);
    dl[p] = INF;
    pull(p);
}

static void rangeAdd(int p, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) {
        applyAdd(p, v);
        if (l != r && dl[p] <= 0) repair(p, l, r);
        return;
    }
    int m = (l + r) >> 1;
    pushDown(p, l, r);
    if (ql <= m)     rangeAdd(p << 1, l, m, ql, qr, v);
    if (m < qr)      rangeAdd(p << 1 | 1, m + 1, r, ql, qr, v);
    pull(p);
}

static void pointSet(int p, int l, int r, int pos, const Line &L) {
    if (l == r) { mx[p] = L; tg[p] = 0; dl[p] = INF; return; }
    int m = (l + r) >> 1;
    pushDown(p, l, r);
    if (pos <= m) pointSet(p << 1, l, m, pos, L);
    else          pointSet(p << 1 | 1, m + 1, r, pos, L);
    pull(p);
}


/* ---------------- fast io ---------------- */
static char ibuf[1 << 20];
static int  ipos = 0, ilen = 0;
static inline int gch() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 20, stdin); ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline ll readInt() {
    int c = gch();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gch();
    int neg = 0;
    if (c == '-') { neg = 1; c = gch(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gch(); }
    return neg ? -x : x;
}
static char obuf[1 << 20];
static int  opos = 0;
static inline void writeInt(ll x) {
    if (opos > (1 << 20) - 32) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    if (x < 0) { obuf[opos++] = '-'; x = -x; }
    char tmp[24]; int c = 0;
    if (x == 0) tmp[c++] = '0';
    while (x) { tmp[c++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (c) obuf[opos++] = tmp[--c];
    obuf[opos++] = '\n';
}

/* ---------------- small binary heap over tree regions ---------------- */
// A region is a segment-tree node fully contained in the queried range.  The
// Y-th largest value is obtained by repeatedly taking the region with the
// largest maximum and descending inside it to the leaf that carries that
// maximum; the sibling subtrees met on the way are put back into the heap, so
// every leaf is visited at most once.  Y <= 30 and the heap holds at most
// O(log n + Y log n) regions.
// capacity: <= 2*log2(n) canonical nodes (36 for n = 2e5) plus at most
// depth-1 <= 17 new regions per extraction, Y <= 30 => < 550 entries.
struct Ent { ll val; int node, l, r; };
static Ent hp[1200];
static int hn = 0;

static inline void hpush(ll v, int nd, int l, int r) {
    int i = ++hn;
    hp[i].val = v; hp[i].node = nd; hp[i].l = l; hp[i].r = r;
    while (i > 1 && hp[i >> 1].val < hp[i].val) {
        Ent t = hp[i]; hp[i] = hp[i >> 1]; hp[i >> 1] = t;
        i >>= 1;
    }
}
static inline Ent hpop() {
    Ent res = hp[1];
    hp[1] = hp[hn--];
    int i = 1;
    for (;;) {
        int a = i << 1, b = a | 1, m = i;
        if (a <= hn && hp[a].val > hp[m].val) m = a;
        if (b <= hn && hp[b].val > hp[m].val) m = b;
        if (m == i) break;
        Ent t = hp[i]; hp[i] = hp[m]; hp[m] = t;
        i = m;
    }
    return res;
}

// decompose [ql,qr] into canonical nodes; ancestors are pushed down first so
// that every stored maximum is exact
static void collect(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) { hpush(mx[p].b, p, l, r); return; }
    int m = (l + r) >> 1;
    pushDown(p, l, r);
    if (ql <= m)     collect(p << 1, l, m, ql, qr);
    if (m < qr)      collect(p << 1 | 1, m + 1, r, ql, qr);
}

static ll K[MAXN], B[MAXN];

int main() {
    int n = (int)readInt();
    int q = (int)readInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; i++) K[i] = readInt();
    for (int i = 1; i <= n; i++) B[i] = readInt();
    build(1, 1, n, K, B);

    for (int qi = 0; qi < q; qi++) {
        int op = (int)readInt();
        if (op == 1) {
            ll x = readInt();
            rangeAdd(1, 1, n, 1, n, x);
        } else if (op == 2) {
            int l = (int)readInt(), r = (int)readInt(), y = (int)readInt();
            hn = 0;
            collect(1, 1, n, l, r);
            ll ans = 0;
            for (int step = 0; step < y; step++) {
                Ent cur = hpop();
                ans = cur.val;
                int p = cur.node, cl = cur.l, cr = cur.r;
                while (cl != cr) {                    // descend to the winning leaf
                    int m = (cl + cr) >> 1, L = p << 1, R = L | 1;
                    pushDown(p, cl, cr);
                    if (lless(mx[L], mx[R])) { hpush(mx[L].b, L, cl, m); p = R; cl = m + 1; }
                    else                     { hpush(mx[R].b, R, m + 1, cr); p = L; cr = m; }
                }
            }
            writeInt(ans);
        } else {
            int i = (int)readInt();
            ll k = readInt(), b = readInt();
            Line L; L.k = k; L.b = b; L.id = i;
            pointSet(1, 1, n, i, L);
        }
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
