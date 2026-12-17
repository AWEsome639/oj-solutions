#include <bits/stdc++.h>
using namespace std;

// Persistent union-find (no path compression) implemented on a
// persistent segment tree that stores the "fa" array.
// For a position x:
//   val[x] < 0  ->  x is a root, and -val[x] is the depth (rank) of the tree
//   val[x] > 0  ->  val[x] is the parent of x
// Merging is done by depth, so no path compression is needed and every
// historical version stays valid.

const int MAXN = 100005;
const int MAXM = 200005;
const int LOG = 20;
const int MAXNODE = MAXN * 2 + MAXM * 2 * (LOG + 2);

int lc[MAXNODE], rc[MAXNODE], val[MAXNODE];
int cnt = 0;
int n, m;

// Build the initial version: every node is a root with depth 1.
int build(int l, int r) {
    int id = ++cnt;
    if (l == r) {
        val[id] = -1;
        return id;
    }
    int mid = (l + r) >> 1;
    lc[id] = build(l, mid);
    rc[id] = build(mid + 1, r);
    return id;
}

// Create a new version based on "pre" with position pos set to v.
int update(int pre, int l, int r, int pos, int v) {
    int id = ++cnt;
    lc[id] = lc[pre];
    rc[id] = rc[pre];
    if (l == r) {
        val[id] = v;
        return id;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[id] = update(lc[pre], l, mid, pos, v);
    else rc[id] = update(rc[pre], mid + 1, r, pos, v);
    return id;
}

int query(int id, int l, int r, int pos) {
    while (l < r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            id = lc[id];
            r = mid;
        } else {
            id = rc[id];
            l = mid + 1;
        }
    }
    return val[id];
}

// Find the root of x in version rt (iterative, no path compression).
int findRoot(int rt, int x) {
    int f = query(rt, 1, n, x);
    while (f > 0) {
        x = f;
        f = query(rt, 1, n, x);
    }
    return x;
}

int root[MAXM];

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    root[0] = build(1, n);

    for (int i = 1; i <= m; ++i) {
        int opt;
        scanf("%d", &opt);
        if (opt == 1) {
            int a, b;
            scanf("%d %d", &a, &b);
            int rt = root[i - 1];
            int fa = findRoot(rt, a);
            int fb = findRoot(rt, b);
            if (fa != fb) {
                int da = -query(rt, 1, n, fa);
                int db = -query(rt, 1, n, fb);
                if (da < db) {
                    int t = fa;
                    fa = fb;
                    fb = t;
                    t = da;
                    da = db;
                    db = t;
                }
                // Attach the shallower root fb under fa.
                rt = update(rt, 1, n, fb, fa);
                if (da == db) {
                    // Depth grows only when the two trees had equal depth.
                    rt = update(rt, 1, n, fa, -(da + 1));
                }
            }
            root[i] = rt;
        } else if (opt == 2) {
            int k;
            scanf("%d", &k);
            root[i] = root[k];
        } else {
            int a, b;
            scanf("%d %d", &a, &b);
            root[i] = root[i - 1];
            int fa = findRoot(root[i], a);
            int fb = findRoot(root[i], b);
            printf("%d\n", fa == fb ? 1 : 0);
        }
    }

    return 0;
}
