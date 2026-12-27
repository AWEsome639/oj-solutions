#include <bits/stdc++.h>
using namespace std;

// Persistent DSU implemented with two persistent segment trees:
//  - one stores parent[i] for every element i
//  - one stores size[i] (size of the component whose root is i)
// Union by size, no path compression, so find() costs O(log^2 n).

static const int MAXNODE = 800000;   // enough for build + 2 point updates per union
static const int MAXV = 20005;       // versions 0..m

int n, m;

// segment tree storing parent
int pl_[MAXNODE], pr_[MAXNODE], pv_[MAXNODE];
int cntP = 0;
// segment tree storing component size
int sl_[MAXNODE], sr_[MAXNODE], sv_[MAXNODE];
int cntS = 0;

// roots of the versions
int rootP[MAXV], rootS[MAXV];

int buildP(int l, int r) {
    int cur = ++cntP;
    if (l == r) {
        pv_[cur] = l;
        pl_[cur] = pr_[cur] = 0;
        return cur;
    }
    int mid = (l + r) >> 1;
    pl_[cur] = buildP(l, mid);
    pr_[cur] = buildP(mid + 1, r);
    return cur;
}

int updateP(int prev, int l, int r, int pos, int v) {
    int cur = ++cntP;
    if (l == r) {
        pv_[cur] = v;
        pl_[cur] = pr_[cur] = 0;
        return cur;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        pl_[cur] = updateP(pl_[prev], l, mid, pos, v);
        pr_[cur] = pr_[prev];
    } else {
        pl_[cur] = pl_[prev];
        pr_[cur] = updateP(pr_[prev], mid + 1, r, pos, v);
    }
    return cur;
}

int queryP(int cur, int l, int r, int pos) {
    if (l == r) return pv_[cur];
    int mid = (l + r) >> 1;
    if (pos <= mid) return queryP(pl_[cur], l, mid, pos);
    return queryP(pr_[cur], mid + 1, r, pos);
}

int buildS(int l, int r) {
    int cur = ++cntS;
    if (l == r) {
        sv_[cur] = 1;
        sl_[cur] = sr_[cur] = 0;
        return cur;
    }
    int mid = (l + r) >> 1;
    sl_[cur] = buildS(l, mid);
    sr_[cur] = buildS(mid + 1, r);
    return cur;
}

int updateS(int prev, int l, int r, int pos, int v) {
    int cur = ++cntS;
    if (l == r) {
        sv_[cur] = v;
        sl_[cur] = sr_[cur] = 0;
        return cur;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        sl_[cur] = updateS(sl_[prev], l, mid, pos, v);
        sr_[cur] = sr_[prev];
    } else {
        sl_[cur] = sl_[prev];
        sr_[cur] = updateS(sr_[prev], mid + 1, r, pos, v);
    }
    return cur;
}

int queryS(int cur, int l, int r, int pos) {
    if (l == r) return sv_[cur];
    int mid = (l + r) >> 1;
    if (pos <= mid) return queryS(sl_[cur], l, mid, pos);
    return queryS(sr_[cur], mid + 1, r, pos);
}

// walk up the parent chain stored in the given version
int findRoot(int x, int root) {
    while (true) {
        int p = queryP(root, 1, n, x);
        if (p == x) return x;
        x = p;
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    rootP[0] = buildP(1, n);
    rootS[0] = buildS(1, n);

    for (int t = 1; t <= m; ++t) {
        int op;
        if (scanf("%d", &op) != 1) break;
        if (op == 1) {
            int a, b;
            scanf("%d %d", &a, &b);
            int rp = rootP[t - 1];
            int ra = findRoot(a, rp);
            int rb = findRoot(b, rp);
            rootP[t] = rp;
            rootS[t] = rootS[t - 1];
            if (ra != rb) {
                int sa = queryS(rootS[t], 1, n, ra);
                int sb = queryS(rootS[t], 1, n, rb);
                if (sa < sb) {
                    int tmp = ra; ra = rb; rb = tmp;
                    tmp = sa; sa = sb; sb = tmp;
                }
                // attach rb under ra, update ra's size
                rootP[t] = updateP(rootP[t], 1, n, rb, ra);
                rootS[t] = updateS(rootS[t], 1, n, ra, sa + sb);
            }
        } else if (op == 2) {
            int k;
            scanf("%d", &k);
            if (k < 0) k = 0;
            if (k >= t) k = t - 1;
            rootP[t] = rootP[k];
            rootS[t] = rootS[k];
        } else {
            int a, b;
            scanf("%d %d", &a, &b);
            rootP[t] = rootP[t - 1];
            rootS[t] = rootS[t - 1];
            int ra = findRoot(a, rootP[t]);
            int rb = findRoot(b, rootP[t]);
            printf("%d\n", (ra == rb) ? 1 : 0);
        }
    }
    return 0;
}
