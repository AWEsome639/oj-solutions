#include <bits/stdc++.h>
using namespace std;

// LOJ 2346 / JOI 2016 Final "断層" (Geologic Fault)
// Model: N original unit ground segments (layer indices 1..N along the ground,
// segment i initially has weight i).  A query (X, D, L) chooses a diagonal line
// of slope +1 (D=1) or -1 (D=2) through (X, 0); the material above that line is
// uplifted by L along the line (moving left/down in transformed coordinates);
// material ending above y=0 disappears.  Finally for each i output the original
// layer index (weight) lying at the ground surface between (i-1,0) and (i,0).
//
// Standard reverse-time solution (public editorial for P5103 / LOJ2346):
// Only the N target surface segments matter.  Process queries backwards: an
// uplift in forward time becomes a downward shift of the affected segments in
// reverse time.  Rotate coordinates by 45 degrees: each original segment i is
// tracked by two monotone coordinates l_i, r_i (initially both = i) and a
// vertical displacement d_i (initially 0).
//   - For query D=1 (slope +1): affected segments satisfy l_i <= X; they form a
//     prefix [1, p].  Reverse operation subtracts from r and adds L to the
//     displacement: (l, r, d) -> (l, r - 2L, d + L)  [tag X=-L, D=+L].
//   - For query D=2 (slope -1): affected segments satisfy r_i >= X+1; they form
//     a suffix [p, N].  Reverse operation: (l, r, d) -> (l + 2L, r, d + L)
//     [tag X=+L, D=+L].
// Because l_i and r_i stay monotone, segment tree binary search finds p in
// O(log N).  Each node stores min l, max r over its interval and lazy tags
// addx/addd; applying (X,D) updates l += X+D, r += X-D, addx+=X, addd+=D.
// After all reverse queries, leaf i's addd is the original layer index that
// ends up at the i-th ground interval.
struct Query { long long x; int d; long long l; };

struct SegTree {
    struct Node {
        long long l = 0, r = 0;      // minimal l / maximal r in this segment
        long long addx = 0, addd = 0; // lazy accumulated tag
    };
    int n;
    vector<Node> tr;
    int leafL = 0, leafR = 0;
    SegTree(int n_) : n(n_), tr(4 * n_ + 5) {}

    static void applyTag(Node &a, long long X, long long D) {
        a.l += X + D;
        a.r += X - D;
        a.addx += X;
        a.addd += D;
    }
    void mergeInto(Node &x, long long X, long long D) {
        applyTag(x, X, D);
    }
    void pull(int p) {
        tr[p].l = min(tr[p << 1].l, tr[p << 1 | 1].l);
        tr[p].r = max(tr[p << 1].r, tr[p << 1 | 1].r);
    }
    void push(int p) {
        if (tr[p].addx != 0 || tr[p].addd != 0) {
            applyTag(tr[p << 1], tr[p].addx, tr[p].addd);
            applyTag(tr[p << 1 | 1], tr[p].addx, tr[p].addd);
            tr[p].addx = tr[p].addd = 0;
        }
    }
    void build(int p, int l, int r) {
        if (l == 1 && r == 1) leafL = p;
        if (l == n && r == n) leafR = p;
        if (l == r) { tr[p].l = tr[p].r = l; tr[p].addx = tr[p].addd = 0; return; }
        int mid = (l + r) >> 1;
        build(p << 1, l, mid);
        build(p << 1 | 1, mid + 1, r);
        pull(p);
    }
    void change(int p, int l, int r, int ql, int qr, long long X, long long D) {
        if (ql <= l && r <= qr) { applyTag(tr[p], X, D); return; }
        push(p);
        int mid = (l + r) >> 1;
        if (qr <= mid) change(p << 1, l, mid, ql, qr, X, D);
        else if (ql > mid) change(p << 1 | 1, mid + 1, r, ql, qr, X, D);
        else { change(p << 1, l, mid, ql, mid, X, D); change(p << 1 | 1, mid + 1, r, mid + 1, qr, X, D); }
        pull(p);
    }
    // largest index i with l_i <= x
    int findRightmostL(int p, int l, int r, long long x) {
        if (l == r) return l;
        push(p);
        int mid = (l + r) >> 1;
        if (tr[p << 1 | 1].l <= x) return findRightmostL(p << 1 | 1, mid + 1, r, x);
        return findRightmostL(p << 1, l, mid, x);
    }
    // smallest index i with r_i >= x
    int findLeftmostR(int p, int l, int r, long long x) {
        if (l == r) return l;
        push(p);
        int mid = (l + r) >> 1;
        if (tr[p << 1].r >= x) return findLeftmostR(p << 1, l, mid, x);
        return findLeftmostR(p << 1 | 1, mid + 1, r, x);
    }
    void collect(int p, int l, int r, vector<long long> &ans) {
        if (l == r) { ans[l] = tr[p].addd; return; }
        push(p);
        int mid = (l + r) >> 1;
        collect(p << 1, l, mid, ans);
        collect(p << 1 | 1, mid + 1, r, ans);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<Query> queries(Q + 1);
    for (int i = 1; i <= Q; ++i) cin >> queries[i].x >> queries[i].d >> queries[i].l;
    SegTree seg(N);
    seg.build(1, 1, N);
    for (int i = Q; i >= 1; --i) {
        long long x = queries[i].x, L = queries[i].l;
        if (queries[i].d == 1) {
            // affected prefix: l_i <= x
            if (seg.tr[1].l > x) continue; // min l over all segments > x: no affected prefix
            int p = seg.findRightmostL(1, 1, N, x);
            seg.change(1, 1, N, 1, p, -L, L);
        } else {
            // affected suffix: r_i >= x+1
            if (seg.tr[1].r < x + 1) continue; // max r over all segments < x+1: no affected suffix
            int p = seg.findLeftmostR(1, 1, N, x + 1);
            seg.change(1, 1, N, p, N, L, L);
        }
    }
    vector<long long> ans(N + 1, 0);
    seg.collect(1, 1, N, ans);
    for (int i = 1; i <= N; ++i) cout << ans[i] << "\n";
    return 0;
}
