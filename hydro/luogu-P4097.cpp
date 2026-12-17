#include <bits/stdc++.h>
using namespace std;

const int XMAX = 39989;

// A segment is stored as: value(x) = y0 + dy * (x - x0) / dx, dx > 0
// For a vertical segment we use dx = 1, dy = 0, y0 = max(y0, y1),
// and it is inserted only on the single point x0.
struct Line {
    long long x0, y0;
    long long dx, dy;
    int id;
} seg[100005];

int tree[160005];   // id of the segment stored at each node, 0 means empty
int nseg = 0;

// numerator of value(x), denominator is dx (> 0)
long long num(const Line &L, long long x) {
    return L.y0 * L.dx + L.dy * (x - L.x0);
}

// true if segment a gives a higher y than b at x,
// ties broken by smaller id
bool better(int a, int b, long long x) {
    if (a == 0) return false;
    if (b == 0) return true;
    long long la = num(seg[a], x) * seg[b].dx;
    long long lb = num(seg[b], x) * seg[a].dx;
    if (la != lb) return la > lb;
    return a < b;
}

// insert one segment into the Li Chao tree node covering [l, r]
void insertLine(int node, int l, int r, int id) {
    int mid = (l + r) >> 1;
    if (tree[node] == 0) {
        tree[node] = id;
        return;
    }
    if (better(id, tree[node], mid)) swap(tree[node], id);
    if (l == r) return;
    // the loser can only be better on one side
    if (better(id, tree[node], l)) {
        insertLine(node << 1, l, mid, id);
    } else if (better(id, tree[node], r)) {
        insertLine(node << 1 | 1, mid + 1, r, id);
    }
}

// add a segment on the whole range [ql, qr]
void addSeg(int node, int l, int r, int ql, int qr, int id) {
    if (ql <= l && r <= qr) {
        insertLine(node, l, r, id);
        return;
    }
    int mid = (l + r) >> 1;
    if (ql <= mid) addSeg(node << 1, l, mid, ql, qr, id);
    if (qr > mid) addSeg(node << 1 | 1, mid + 1, r, ql, qr, id);
}

int query(int node, int l, int r, int x) {
    if (l == r) return tree[node];
    int mid = (l + r) >> 1;
    int res = tree[node];
    int c;
    if (x <= mid) c = query(node << 1, l, mid, x);
    else c = query(node << 1 | 1, mid + 1, r, x);
    if (better(c, res, x)) res = c;
    return res;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int lastans = 0;
    for (int i = 0; i < n; i++) {
        int op;
        scanf("%d", &op);
        if (op == 0) {
            long long k;
            scanf("%lld", &k);
            int x = (int)((k + lastans - 1) % XMAX + 1);
            int ans = query(1, 1, XMAX, x);
            printf("%d\n", ans);
            lastans = ans;
        } else {
            long long x0, y0, x1, y1;
            scanf("%lld %lld %lld %lld", &x0, &y0, &x1, &y1);
            int nx0 = (int)((x0 + lastans - 1) % XMAX + 1);
            int nx1 = (int)((x1 + lastans - 1) % XMAX + 1);
            long long ny0 = (y0 + lastans - 1) % 1000000000LL + 1;
            long long ny1 = (y1 + lastans - 1) % 1000000000LL + 1;

            ++nseg;
            // keep the left endpoint first
            if (nx0 > nx1) {
                swap(nx0, nx1);
                swap(ny0, ny1);
            }
            if (nx0 == nx1) {
                // vertical segment: constant on one single x
                seg[nseg].x0 = nx0;
                seg[nseg].y0 = max(ny0, ny1);
                seg[nseg].dx = 1;
                seg[nseg].dy = 0;
            } else {
                seg[nseg].x0 = nx0;
                seg[nseg].y0 = ny0;
                seg[nseg].dx = nx1 - nx0;
                seg[nseg].dy = ny1 - ny0;
            }
            seg[nseg].id = nseg;
            addSeg(1, 1, XMAX, nx0, nx1, nseg);
        }
    }
    return 0;
}
