#include <bits/stdc++.h>
// LOJ 6518: minimize sum |b_i - a_i| subject to range max/min constraints.
// type=1: k-th element is maximum of [l,r]  => b_k >= b_j (j in [l,r])
// type=0: k-th element is minimum of [l,r]  => b_k <= b_j (j in [l,r])
// L1 isotonic regression on a partial order: overall binary search on the
// candidate value, Dinic min-cut decides the side of each element at the split
// value; two segment trees optimize the range implication edges.
using namespace std;

#define N 5005
#define ll long long
#define oo 0x3f3f3f3f
#define vi vector<int>
#define L (k<<1)
#define R (L+1)

struct ji {
    int nex, to, len;
} edge[N << 6];

queue<int> q;
int n, m, p, l, r, k, lx[N][2], rx[N][2], w[N], v[N], a[N], ans[N];
int V, E, leaf[N], head[N << 5], work[N << 5], d[N << 5], vis[N << 5], bl[N];

bool cmp(int x, int y) {
    return (bl[x] < bl[y]) || (bl[x] == bl[y]) && (x < y);
}

void add(int x, int y, int z) {
    edge[E].nex = head[x];
    edge[E].to = y;
    edge[E].len = z;
    head[x] = E++;
    if (E & 1) add(y, x, 0);
}

bool bfs() {
    memset(d, oo, sizeof(d));
    d[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int k = q.front();
        q.pop();
        for (int i = head[k]; i != -1; i = edge[i].nex)
            if ((edge[i].len) && (d[edge[i].to] == oo)) {
                d[edge[i].to] = d[k] + 1;
                q.push(edge[i].to);
            }
    }
    return d[(V << 1) + n + 1] < oo;
}

int dfs(int k, int s) {
    if (k > (V << 1) + n) return s;
    for (int &i = work[k]; i != -1; i = edge[i].nex)
        if ((edge[i].len) && (d[edge[i].to] == d[k] + 1)) {
            int p = dfs(edge[i].to, min(s, edge[i].len));
            if (p) {
                edge[i].len -= p;
                edge[i ^ 1].len += p;
                return p;
            }
        }
    return 0;
}

void dinic() {
    while (bfs()) {
        memcpy(work, head, sizeof(work));
        while (dfs(0, oo)) ;
    }
}

void dfsvis(int k) {
    if (vis[k]) return;
    vis[k] = 1;
    for (int i = head[k]; i != -1; i = edge[i].nex)
        if (edge[i].len) dfsvis(edge[i].to);
}

void build(int k, int l, int r) {
    if (l == r) {
        leaf[l] = k;
        V = max(V, k);
        return;
    }
    int mid = (l + r >> 1);
    build(L, l, mid);
    build(R, mid + 1, r);
}

void update(int k, int l, int r, int x, int y, int z, int p) {
    if ((l > y) || (x > r)) return;
    if ((x <= l) && (r <= y)) {
        if (p) add(k, z + V, oo);
        else add(z, k + V, oo);
        return;
    }
    int mid = (l + r >> 1);
    update(L, l, mid, x, y, z, p);
    update(R, mid + 1, r, x, y, z, p);
}

void solve(int l, int r, int x, int y) {
    if (x == y) {
        for (int i = l; i <= r; i++) ans[a[i]] = v[x];
        return;
    }
    int mid = (x + y >> 1);
    V = E = 0;
    build(1, 1, r - l + 1);
    for (int i = 0; i <= (V << 1) + n + 1; i++) head[i] = -1;
    for (int i = 2; i <= V; i++) {
        add(i, i / 2, oo);
        add(i / 2 + V, i + V, oo);
    }
    for (int i = l; i <= r; i++) {
        add((V << 1) + i, leaf[i - l + 1], oo);
        add(leaf[i - l + 1] + V, (V << 1) + i, oo);
        if (w[a[i]] >= v[mid + 1]) add(0, (V << 1) + i, 1);
        else add((V << 1) + i, (V << 1) + n + 1, 1);
    }
    for (int i = l; i <= r; i++)
        for (int j = 0; j < 2; j++) {
            int x = lx[a[i]][j], y = rx[a[i]][j];
            int wx = lower_bound(a + l, a + r + 1, x) - a - l + 1;
            int wy = upper_bound(a + l, a + r + 1, y) - a - l;
            if (wx < wy) update(1, 1, r - l + 1, wx, wy, leaf[i - l + 1], j);
        }
    dinic();
    for (int i = 0; i <= (V << 1) + n + 1; i++) vis[i] = 0;
    dfsvis(0);
    for (int i = l; i <= r; i++) {
        if ((w[a[i]] >= v[mid + 1]) && (vis[leaf[i - l + 1]]) ||
            (w[a[i]] < v[mid + 1]) && (vis[leaf[i - l + 1] + V]))
            bl[a[i]] = 1;
        else bl[a[i]] = 0;
    }
    sort(a + l, a + r + 1, cmp);
    for (int i = l; i <= r + 1; i++) {
        if ((bl[a[i]]) || (i > r)) {
            if (l < i) solve(l, i - 1, x, mid);
            if (i <= r) solve(i, r, mid + 1, y);
            return;
        }
    }
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%d", &w[i]);
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < 2; j++) lx[i][j] = rx[i][j] = i;
    for (int i = 1; i <= m; i++) {
        scanf("%d%d%d%d", &p, &l, &r, &k);
        lx[k][p] = min(lx[k][p], l);
        rx[k][p] = max(rx[k][p], r);
    }
    memcpy(v, w, sizeof(v));
    sort(v + 1, v + n + 1);
    int nn = unique(v + 1, v + n + 1) - v - 1;
    for (int i = 1; i <= n; i++) a[i] = i;
    solve(1, n, 1, nn);
    ll sum = 0;
    for (int i = 1; i <= n; i++) sum += abs(ans[i] - w[i]);
    printf("%lld\n", sum);
    return 0;
}
