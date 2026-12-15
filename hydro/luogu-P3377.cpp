#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

int val[MAXN];             // value of each element
int lc[MAXN], rc[MAXN];    // left child, right child
int dist[MAXN];            // null path length of each node
int par[MAXN];             // representative used by find
bool deletedNode[MAXN];    // whether this element has been deleted

/* find the root of the set containing x, with path halving */
int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

/* merge two leftist heaps, a and b must both be roots */
int mergeHeap(int a, int b) {
    if (a == 0) return b;
    if (b == 0) return a;
    /* smaller value on top; on a tie keep the earlier input index */
    if (val[a] > val[b] || (val[a] == val[b] && a > b)) swap(a, b);
    rc[a] = mergeHeap(rc[a], b);
    par[rc[a]] = a;
    if (dist[lc[a]] < dist[rc[a]]) swap(lc[a], rc[a]);
    dist[a] = dist[rc[a]] + 1;
    return a;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) {
        scanf("%d", &val[i]);
        par[i] = i;
        dist[i] = 1;
        lc[i] = rc[i] = 0;
        deletedNode[i] = false;
    }
    for (int q = 0; q < m; q++) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int x, y;
            scanf("%d %d", &x, &y);
            if (deletedNode[x] || deletedNode[y]) continue;   // ignored
            int rx = findRoot(x), ry = findRoot(y);
            if (rx == ry) continue;                            // same heap
            int nr = mergeHeap(rx, ry);
            par[rx] = nr;
            par[ry] = nr;
            par[nr] = nr;
        } else {
            int x;
            scanf("%d", &x);
            if (deletedNode[x]) {
                printf("-1\n");
                continue;
            }
            int r = findRoot(x);
            printf("%d\n", val[r]);
            deletedNode[r] = true;
            int L = lc[r], R = rc[r];
            lc[r] = rc[r] = 0;
            if (L) par[L] = L;
            if (R) par[R] = R;
            int nr = mergeHeap(L, R);
            if (nr) par[nr] = nr;
            par[r] = nr;   // deleted node points to the new heap root
        }
    }
    return 0;
}
