// Hydro luogu-P6242 / Luogu P6242
// [Template] Segment Tree 3 (range min/max operation, range historical max)
//
// Operations on A[1..n] (B[i] is the historical maximum of A[i]):
//   1 l r k : A[i] += k                    for l <= i <= r
//   2 l r v : A[i] = min(A[i], v)          for l <= i <= r
//   3 l r   : print sum of A[i]
//   4 l r   : print max of A[i]
//   5 l r   : print max of B[i]
// After every operation B[i] = max(B[i], A[i]).
// Limits: n, m <= 5e5, |A[i]| <= 5e8, |k| <= 2000, |v| <= 5e8.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// (1) Why a plain lazy segment tree fails.
//     Range add is a group action, so one add tag per node is enough.  chmin
//     is not: min(x, v) does not commute with addition and cannot be encoded
//     by a single scalar per node.  Segment Tree Beats stores for every node
//     the maximum mx and the strict second maximum se (plus cnt, the number
//     of positions equal to mx).  If a chmin value v satisfies se < v < mx,
//     exactly the cnt positions holding mx change, all of them become v, and
//     the node is still a valid beats node; otherwise we recurse.  Amortised
//     cost of this template is O((n + m) log^2 n).
//
// (2) Historical maximum: it is enough to track the maximum.
//     Both operations are order preserving:
//         x <= y  =>  x + k <= y + k        and        min(x, v) <= min(y, v).
//     Therefore the relative order of two positions never changes, so every
//     position that ever reaches a node's maximum is one of the positions that
//     held the maximum at the beginning of the whole process.  Hence
//         histmax(node) = max over all past states of mx(node),
//     and we only need a "historical max of mx" per node, not per element.
//
// (3) Lazy representation.
//     Between two pushes the elements of a node split into
//         M = the cnt positions holding mx,   N = all the others.
//     A lazily applied chmin always has v > se, so it lowers M to v, which is
//     still strictly larger than every element of N: during one epoch the
//     split M / N never changes.  Adds touch M and N identically; chmins touch
//     M only.  So the pending work of a node is two scalars
//         a  = total add applied to M,      b  = total add applied to N,
//     together with their running maxima over the epoch
//         ha = max over the epoch of a,     hb = max over the epoch of b.
//     An element x of M has value x + a(t) during the epoch, so the best value
//     it ever reached is x + ha; likewise N is handled by hb.  This pair of
//     pairs is exactly what a push must transfer to a child.
//
// (4) Push.
//     Take a child whose stored (stale) maximum is cmx.  It belongs to the
//     parent's M group iff cmx equals the parent's maximum at the epoch start,
//     i.e. iff cmx + a == pmx (because the parent's mx is P0 + a at all times).
//       * equal : child M gets (a, ha), child N gets (b, hb);
//       * differ: the whole child lies inside the parent's N group, so both
//                 of its groups get (b, hb).
//     Tag composition (the parent's epoch happens after the child's epoch):
//         a' = a_child + a,   ha' = max(ha_child, a_child + ha),
//     since the first epoch's peak is already stored and the second epoch's
//     peak, expressed in the child's coordinates, is its old tag plus the
//     parent's historical tag.  Symmetrically for (b, hb).
//
// (5) History updates inside a node.
//         add   : mx += k, then hmx = max(hmx, mx);
//         chmin : mx only decreases, so hmx does not change.
//     In a push, the child's hmx must also absorb cmx + ha (resp. cmx + hb),
//     which is the best value its maximum reached while the parent's tags were
//     pending.  Using a (the current add) instead of ha here is the classic
//     bug: it forgets a peak that a later subtraction destroyed.
//
// (6) Consistency of the two groups after a push.
//     For a child that gets (b, b) we need cmx + b <= pmx + a, otherwise its
//     maximum would overtake the parent's.  Before the chmin that produced the
//     negative part of a we had cmx <= P0's second maximum, and the chmin was
//     applied only because v > second maximum, so the ordering never breaks.
//     For a child that gets (a, b) its new maximum is exactly cmx + a = pmx.
//
// Implementation notes: values fit in int (|A| <= 1.5e9 after all adds, sums
// need 64 bit).  Arrays are static, one node is 48 bytes.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

typedef long long ll;

static const int MAXN = 500000 + 5;
// Sentinel for "this node has a single distinct value, no strict second max".
// It is far below every reachable value, and it is never add-ed (guarded).
static const int NEG = -1000000000 - 7;

int n, m;
static int val[MAXN];

struct Node {
    ll  sum;    // sum of A over the segment
    ll  hmx;    // historical maximum of A over the segment
    int mx;     // current maximum
    int se;     // strict second maximum, NEG when absent
    int a;      // pending add that only the max group receives
    int ha;     // maximum of a over the current epoch
    int b;      // pending add that the non-max elements receive
    int hb;     // maximum of b over the current epoch
    int cnt;    // number of positions equal to mx
};

static Node tr[MAXN * 4];

/* ------------------------------------------------------------------ */
/* fast input                                                          */
/* ------------------------------------------------------------------ */
namespace in {
static const int BS = 1 << 20;
static char buf[BS];
static int blen = 0, bpos = 0;

inline int gc() {
    if (bpos == blen) {
        blen = (int)fread(buf, 1, BS, stdin);
        bpos = 0;
        if (blen == 0) return -1;
    }
    return (unsigned char)buf[bpos++];
}

inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = v * sgn;
    return true;
}
} // namespace in

/* ------------------------------------------------------------------ */
/* fast output                                                         */
/* ------------------------------------------------------------------ */
static const int OBS = 1 << 22;
static char obuf[OBS];
static int olen = 0;

inline void flushOut() {
    if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; }
}

inline void writeLl(ll x) {
    if (olen > OBS - 64) flushOut();
    if (x == 0) { obuf[olen++] = '0'; obuf[olen++] = '\n'; return; }
    if (x < 0) { obuf[olen++] = '-'; x = -x; }
    char tmp[24];
    int t = 0;
    while (x) { tmp[t++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (t) obuf[olen++] = tmp[--t];
    obuf[olen++] = '\n';
}

/* ------------------------------------------------------------------ */
/* segment tree                                                        */
/* ------------------------------------------------------------------ */

// Recompute a node from its two children.
inline void pull(int p) {
    int lc = p << 1, rc = lc | 1;
    tr[p].sum = tr[lc].sum + tr[rc].sum;
    tr[p].hmx = tr[lc].hmx > tr[rc].hmx ? tr[lc].hmx : tr[rc].hmx;
    if (tr[lc].mx == tr[rc].mx) {
        tr[p].mx  = tr[lc].mx;
        tr[p].cnt = tr[lc].cnt + tr[rc].cnt;
        tr[p].se  = tr[lc].se > tr[rc].se ? tr[lc].se : tr[rc].se;
    } else if (tr[lc].mx > tr[rc].mx) {
        tr[p].mx  = tr[lc].mx;
        tr[p].cnt = tr[lc].cnt;
        tr[p].se  = tr[lc].se > tr[rc].mx ? tr[lc].se : tr[rc].mx;
    } else {
        tr[p].mx  = tr[rc].mx;
        tr[p].cnt = tr[rc].cnt;
        tr[p].se  = tr[rc].se > tr[lc].mx ? tr[rc].se : tr[lc].mx;
    }
}

void build(int p, int l, int r) {
    tr[p].a = tr[p].ha = tr[p].b = tr[p].hb = 0;
    if (l == r) {
        int v = val[l];
        tr[p].sum = tr[p].hmx = v;
        tr[p].mx  = v;
        tr[p].se  = NEG;
        tr[p].cnt = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    pull(p);
}

// Add k to every element of a fully covered node.
inline void applyAdd(int p, int len, int k) {
    tr[p].sum += (ll)k * len;
    tr[p].mx  += k;
    if (tr[p].se != NEG) tr[p].se += k;
    if ((ll)tr[p].mx > tr[p].hmx) tr[p].hmx = tr[p].mx;
    tr[p].a += k;
    if (tr[p].a > tr[p].ha) tr[p].ha = tr[p].a;
    tr[p].b += k;
    if (tr[p].b > tr[p].hb) tr[p].hb = tr[p].b;
}

// chmin on a fully covered node with se < v < mx: only the max group moves.
inline void applyChmin(int p, int v) {
    tr[p].sum -= (ll)(tr[p].mx - v) * tr[p].cnt;
    tr[p].a   += v - tr[p].mx;           // the max group's cumulative add drops
    if (tr[p].a > tr[p].ha) tr[p].ha = tr[p].a;   // never true: a decreased
    tr[p].mx = v;                        // hmx is unchanged (value went down)
}

// Push the parent's pending work into one child.
// kM/hkM: add and historical add for the child's max group;
// kN/hkN: the same for the remaining elements.
inline void pushChild(int c, int len, int kM, int hkM, int kN, int hkN) {
    ll cand = (ll)tr[c].mx + hkM;        // best value of the child's maximum
    if (cand > tr[c].hmx) tr[c].hmx = cand;
    tr[c].sum += (ll)kM * tr[c].cnt + (ll)kN * (len - tr[c].cnt);
    tr[c].mx += kM;
    if (tr[c].se != NEG) tr[c].se += kN;
    int oldA = tr[c].a;
    tr[c].a = oldA + kM;
    int candHa = oldA + hkM;
    if (candHa > tr[c].ha) tr[c].ha = candHa;
    int oldB = tr[c].b;
    tr[c].b = oldB + kN;
    int candHb = oldB + hkN;
    if (candHb > tr[c].hb) tr[c].hb = candHb;
}

inline void push(int p, int l, int r) {
    if (tr[p].a == 0 && tr[p].ha == 0 && tr[p].b == 0 && tr[p].hb == 0) return;
    int mid = (l + r) >> 1;
    int lc = p << 1, rc = lc | 1;
    int al = tr[p].a, hal = tr[p].ha, bl = tr[p].b, hbl = tr[p].hb;
    int llen = mid - l + 1, rlen = r - mid;
    if ((ll)tr[lc].mx + al == tr[p].mx) pushChild(lc, llen, al, hal, bl, hbl);
    else                                pushChild(lc, llen, bl, hbl, bl, hbl);
    if ((ll)tr[rc].mx + al == tr[p].mx) pushChild(rc, rlen, al, hal, bl, hbl);
    else                                pushChild(rc, rlen, bl, hbl, bl, hbl);
    tr[p].a = tr[p].ha = tr[p].b = tr[p].hb = 0;
}

void updateAdd(int p, int l, int r, int ql, int qr, int k) {
    if (ql <= l && r <= qr) { applyAdd(p, r - l + 1, k); return; }
    push(p, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid)     updateAdd(p << 1, l, mid, ql, qr, k);
    if (qr > mid)      updateAdd(p << 1 | 1, mid + 1, r, ql, qr, k);
    pull(p);
}

void updateChmin(int p, int l, int r, int ql, int qr, int v) {
    if (tr[p].mx <= v) return;                    // nothing to do
    if (ql <= l && r <= qr && tr[p].se < v) {     // only the max group changes
        applyChmin(p, v);
        return;
    }
    push(p, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid)     updateChmin(p << 1, l, mid, ql, qr, v);
    if (qr > mid)      updateChmin(p << 1 | 1, mid + 1, r, ql, qr, v);
    pull(p);
}

ll querySum(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tr[p].sum;
    push(p, l, r);
    int mid = (l + r) >> 1;
    ll res = 0;
    if (ql <= mid) res += querySum(p << 1, l, mid, ql, qr);
    if (qr > mid)  res += querySum(p << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

int queryMax(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tr[p].mx;
    push(p, l, r);
    int mid = (l + r) >> 1;
    int res = NEG;
    if (ql <= mid) { int t = queryMax(p << 1, l, mid, ql, qr); if (t > res) res = t; }
    if (qr > mid)  { int t = queryMax(p << 1 | 1, mid + 1, r, ql, qr); if (t > res) res = t; }
    return res;
}

ll queryHmax(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tr[p].hmx;
    push(p, l, r);
    int mid = (l + r) >> 1;
    ll res = -(1LL << 62);
    if (ql <= mid) res = queryHmax(p << 1, l, mid, ql, qr);
    if (qr > mid) {
        ll t = queryHmax(p << 1 | 1, mid + 1, r, ql, qr);
        if (t > res) res = t;
    }
    return res;
}

int main() {
    if (!in::readInt(n)) return 0;
    in::readInt(m);
    for (int i = 1; i <= n; ++i) in::readInt(val[i]);
    build(1, 1, n);
    for (int i = 0; i < m; ++i) {
        int op, l, r;
        in::readInt(op);
        in::readInt(l);
        in::readInt(r);
        if (op == 1) {
            int k;
            in::readInt(k);
            updateAdd(1, 1, n, l, r, k);
        } else if (op == 2) {
            int v;
            in::readInt(v);
            updateChmin(1, 1, n, l, r, v);
        } else if (op == 3) {
            writeLl(querySum(1, 1, n, l, r));
        } else if (op == 4) {
            writeLl(queryMax(1, 1, n, l, r));
        } else {
            writeLl(queryHmax(1, 1, n, l, r));
        }
    }
    flushOut();
    return 0;
}
