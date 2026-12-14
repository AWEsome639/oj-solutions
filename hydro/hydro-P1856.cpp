// Hydro pid 5911 / luogu-P1856 "Picture" -- perimeter of a union of N axis-aligned
// rectangles given by (x1,y1,x2,y2).  N < 5000, |coord| <= 10^4.
// Output: one positive integer, the perimeter of the union.
//
// ---------------------------------------------------------------------------
// DERIVATION
// ---------------------------------------------------------------------------
// Sweep a vertical line left -> right.  Inside an open slab (x, x+dx) that
// carries no rectangle edge, the cross section of the union is a fixed family
// of k maximal covered intervals on the y axis.  Hence, inside that slab the
// union looks like k disjoint "columns", each column contributing two
// horizontal boundary pieces of length dx:
//
//      horizontal perimeter in slab  =  2 * k * dx                        (1)
//
// Vertical boundary pieces only exist at x positions that carry an edge.
// Let B = cross section just left of x, A = cross section just right of x,
// measuring their total covered length as |B|, |A|.  The vertical boundary at
// x is exactly the symmetric difference B xor A (a point y has a vertical edge
// at x iff exactly one of its two sides is inside the union), so
//
//      vertical perimeter at x  =  measure(B xor A)                       (2)
//
// PITFALL: |A| - |B| is NOT |B xor A| when the sets are not nested.  Example:
// a rect ending with B=[0,10] and a rect starting with A=[5,15] gives
// |A|-|B| = 0 while the true vertical edge is 10.  The standard cure is to
// apply the events at one x *one at a time*, with all entering (+1) events
// before all leaving (-1) events.  Insertions only grow the cross section and
// deletions only shrink it, so the covered length telescopes exactly:
//
//      sum of |delta| over inserts = |B u A| - |B|
//      sum of |delta| over deletes = |B u A| - |A|
//      total                       = 2|B u A| - |B| - |A| = |B xor A|
//
// which is (2).  Processing +/- together (or netting them) breaks the identity.
//
// So: answer = sum over slabs of 2*k*dx  +  sum over edge x of |B xor A|.
//
// Data structure: a segment tree over the O(N) elementary y intervals between
// consecutive distinct y coordinates.  Each node keeps
//   cov : how many whole-cover rectangles pass through this node
//   len : covered length inside the node
//   cnt : number of maximal covered blocks inside the node  (= k on the root)
//   lc, rc : whether the leftmost / rightmost elementary interval is covered
// pull():
//   cov > 0        -> whole node covered: len = span, cnt = 1, lc = rc = 1
//   leaf, cov == 0 -> empty
//   otherwise      -> len = len[l]+len[r]
//                     cnt = cnt[l]+cnt[r] - (rc[l] && lc[r])   // merge a block
//                     lc = lc[l], rc = rc[r]
// The merge penalty is the crux: two blocks that touch at the node border are
// one block, and forgetting it inflates (1) by 2*dx per fake block.
//
// Complexity: O(N log N) time, O(N) memory.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
using namespace std;

struct Rect { int x1, y1, x2, y2; };

static vector<int> ys;              // distinct y coordinates
static vector<int> tlen, tcnt, tcov;
static vector<unsigned char> tlc, trc;

// recompute node v, which covers elementary intervals [l, r]
static void pull(int v, int l, int r) {
    if (tcov[v] > 0) {
        tlen[v] = ys[r + 1] - ys[l];
        tcnt[v] = 1;
        tlc[v] = trc[v] = 1;
    } else if (l == r) {
        tlen[v] = 0;
        tcnt[v] = 0;
        tlc[v] = trc[v] = 0;
    } else {
        int a = v << 1, b = a | 1;
        tlen[v] = tlen[a] + tlen[b];
        tcnt[v] = tcnt[a] + tcnt[b] - ((trc[a] && tlc[b]) ? 1 : 0);
        tlc[v] = tlc[a];
        trc[v] = trc[b];
    }
}

// add d to the cover count of elementary intervals [ql, qr)
static void update(int v, int l, int r, int ql, int qr, int d) {
    if (qr <= l || r < ql) return;
    if (ql <= l && r < qr) { tcov[v] += d; pull(v, l, r); return; }
    int m = (l + r) >> 1;
    update(v << 1, l, m, ql, qr, d);
    update(v << 1 | 1, m + 1, r, ql, qr, d);
    pull(v, l, r);
}

struct Event { int x, a, b, d; };   // at x, y elementary intervals [a, b) change by d

static bool cmpEvent(const Event &p, const Event &q) {
    if (p.x != q.x) return p.x < q.x;
    return p.d > q.d;               // entries (+1) before exits (-1) at the same x
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Rect> r(n);
    ys.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        Rect &q = r[i];
        if (scanf("%d %d %d %d", &q.x1, &q.y1, &q.x2, &q.y2) != 4) return 0;
        if (q.x1 > q.x2) swap(q.x1, q.x2);   // defensive: unordered corners are harmless
        if (q.y1 > q.y2) swap(q.y1, q.y2);
        ys.push_back(q.y1);
        ys.push_back(q.y2);
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    int m = (int)ys.size() - 1;          // number of elementary y intervals
    if (m <= 0) { puts("0"); return 0; }  // all y coincide: every rect is degenerate

    vector<Event> ev;
    ev.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        const Rect &q = r[i];
        if (q.x1 == q.x2 || q.y1 == q.y2) continue;   // zero-area: contributes nothing
        int a = (int)(lower_bound(ys.begin(), ys.end(), q.y1) - ys.begin());
        int b = (int)(lower_bound(ys.begin(), ys.end(), q.y2) - ys.begin());  // exclusive
        Event e1 = {q.x1, a, b, +1};
        Event e2 = {q.x2, a, b, -1};
        ev.push_back(e1);
        ev.push_back(e2);
    }
    if (ev.empty()) { puts("0"); return 0; }
    sort(ev.begin(), ev.end(), cmpEvent);

    tlen.assign(4 * m + 4, 0);
    tcov.assign(4 * m + 4, 0);
    tcnt.assign(4 * m + 4, 0);
    tlc.assign(4 * m + 4, 0);
    trc.assign(4 * m + 4, 0);

    long long ans = 0;
    int i = 0, E = (int)ev.size();
    while (i < E) {
        int x = ev[i].x;
        while (i < E && ev[i].x == x && ev[i].d > 0) {   // (2), entering
            int before = tlen[1];
            update(1, 0, m - 1, ev[i].a, ev[i].b, +1);
            ans += (tlen[1] > before) ? (tlen[1] - before) : (before - tlen[1]);
            ++i;
        }
        while (i < E && ev[i].x == x) {                  // (2), leaving
            int before = tlen[1];
            update(1, 0, m - 1, ev[i].a, ev[i].b, -1);
            ans += (tlen[1] > before) ? (tlen[1] - before) : (before - tlen[1]);
            ++i;
        }
        if (i < E) ans += 2LL * tcnt[1] * (long long)(ev[i].x - x);   // (1)
    }
    printf("%lld\n", ans);
    return 0;
}
