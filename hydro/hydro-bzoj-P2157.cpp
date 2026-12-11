#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 20005;
static const int BIG = 1000000000;

int n, m;
vector<pair<int, int> > adj[MAXN];   /* (neighbour, edge id) */
int eu[MAXN], ev[MAXN], ew[MAXN];    /* edge i connects eu[i]-ev[i], weight ew[i] */
int fa[MAXN], dep[MAXN], sz[MAXN], son[MAXN], hd[MAXN], pos[MAXN];
int edgeVal[MAXN];                   /* weight of edge (x, fa[x]) */
int deeper[MAXN];                    /* deeper endpoint of edge i */
int a[MAXN];                         /* value sitting at position pos[x] */

int ssum[MAXN << 2], smx[MAXN << 2], smn[MAXN << 2];
bool sneg[MAXN << 2];

void pull(int p) {
    ssum[p] = ssum[p << 1] + ssum[p << 1 | 1];
    smx[p] = max(smx[p << 1], smx[p << 1 | 1]);
    smn[p] = min(smn[p << 1], smn[p << 1 | 1]);
}

void applyNeg(int p) {
    ssum[p] = -ssum[p];
    int t = smx[p];
    smx[p] = -smn[p];
    smn[p] = -t;
    sneg[p] = !sneg[p];
}

void pushdown(int p) {
    if (sneg[p]) {
        applyNeg(p << 1);
        applyNeg(p << 1 | 1);
        sneg[p] = false;
    }
}

void build(int p, int l, int r) {
    sneg[p] = false;
    if (l == r) {
        ssum[p] = smx[p] = smn[p] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    pull(p);
}

void pointSet(int p, int l, int r, int idx, int v) {
    if (l == r) {
        ssum[p] = smx[p] = smn[p] = v;
        sneg[p] = false;
        return;
    }
    pushdown(p);
    int mid = (l + r) >> 1;
    if (idx <= mid) pointSet(p << 1, l, mid, idx, v);
    else pointSet(p << 1 | 1, mid + 1, r, idx, v);
    pull(p);
}

void rangeNeg(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        applyNeg(p);
        return;
    }
    pushdown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeNeg(p << 1, l, mid, ql, qr);
    if (qr > mid) rangeNeg(p << 1 | 1, mid + 1, r, ql, qr);
    pull(p);
}

void querySeg(int p, int l, int r, int ql, int qr, int &qs, int &qmx, int &qmn) {
    if (ql <= l && r <= qr) {
        qs += ssum[p];
        qmx = max(qmx, smx[p]);
        qmn = min(qmn, smn[p]);
        return;
    }
    pushdown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) querySeg(p << 1, l, mid, ql, qr, qs, qmx, qmn);
    if (qr > mid) querySeg(p << 1 | 1, mid + 1, r, ql, qr, qs, qmx, qmn);
}

/* path u-v: query. returns sum / max / min over the edges of the path. */
void pathQuery(int u, int v, int &rs, int &rmx, int &rmn) {
    rs = 0;
    rmx = -BIG;
    rmn = BIG;
    while (hd[u] != hd[v]) {
        if (dep[hd[u]] < dep[hd[v]]) { int t = u; u = v; v = t; }
        querySeg(1, 1, n, pos[hd[u]], pos[u], rs, rmx, rmn);
        u = fa[hd[u]];
    }
    if (dep[u] > dep[v]) { int t = u; u = v; v = t; }
    /* u is the LCA now; skip its own position (it carries the edge to its parent) */
    if (pos[u] + 1 <= pos[v]) querySeg(1, 1, n, pos[u] + 1, pos[v], rs, rmx, rmn);
}

void pathNeg(int u, int v) {
    while (hd[u] != hd[v]) {
        if (dep[hd[u]] < dep[hd[v]]) { int t = u; u = v; v = t; }
        rangeNeg(1, 1, n, pos[hd[u]], pos[u]);
        u = fa[hd[u]];
    }
    if (dep[u] > dep[v]) { int t = u; u = v; v = t; }
    if (pos[u] + 1 <= pos[v]) rangeNeg(1, 1, n, pos[u] + 1, pos[v]);
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i < n; i++) {
        scanf("%d %d %d", &eu[i], &ev[i], &ew[i]);
        adj[eu[i]].push_back(make_pair(ev[i], i));
        adj[ev[i]].push_back(make_pair(eu[i], i));
    }

    /* BFS to fix fa / dep / order (node 0 is the root) */
    static int order[MAXN];
    int oc = 0;
    for (int i = 0; i < n; i++) { fa[i] = -1; dep[i] = 0; sz[i] = 1; son[i] = -1; edgeVal[i] = 0; }
    static int q[MAXN];
    int qh = 0, qt = 0;
    q[qt++] = 0;
    fa[0] = 0;
    while (qh < qt) {
        int u = q[qh++];
        order[oc++] = u;
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first, id = adj[u][i].second;
            if (fa[v] != -1) continue;   /* fa[] == -1 means "not discovered yet" */
            fa[v] = u;
            dep[v] = dep[u] + 1;
            edgeVal[v] = ew[id];
            deeper[id] = v;
            q[qt++] = v;
        }
    }

    /* heavy child: process reverse BFS order */
    for (int i = oc - 1; i >= 1; i--) {
        int u = order[i];
        sz[fa[u]] += sz[u];
        if (son[fa[u]] == -1 || sz[u] > sz[son[fa[u]]]) son[fa[u]] = u;
    }

    /* decompose iteratively: walk each heavy chain, push light children */
    static pair<int, int> stk[MAXN];
    int timer = 0;
    int sp = 0;
    stk[sp++] = make_pair(0, 0);
    while (sp > 0) {
        pair<int, int> pr = stk[--sp];
        int u = pr.first, h = pr.second;
        while (u != -1) {
            hd[u] = h;
            pos[u] = ++timer;
            a[timer] = edgeVal[u];
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                if (v == fa[u] || v == son[u]) continue;
                stk[sp++] = make_pair(v, v);
            }
            u = son[u];
        }
    }

    build(1, 1, n);

    if (scanf("%d", &m) != 1) return 0;
    char op[16];
    for (int i = 0; i < m; i++) {
        scanf("%s", op);
        if (op[0] == 'C') {                     /* C i w : set edge i to w */
            int id, w;
            scanf("%d %d", &id, &w);
            pointSet(1, 1, n, pos[deeper[id]], w);
        } else if (op[0] == 'N') {              /* N u v : negate the whole path */
            int u, v;
            scanf("%d %d", &u, &v);
            if (u != v) pathNeg(u, v);
        } else {                                /* SUM / MAX / MIN */
            int u, v;
            scanf("%d %d", &u, &v);
            if (u == v) {                       /* empty path: no bridge at all */
                printf("0\n");
                continue;
            }
            int s, mx, mn;
            pathQuery(u, v, s, mx, mn);
            if (op[1] == 'U') printf("%d\n", s);
            else if (op[1] == 'A') printf("%d\n", mx);
            else printf("%d\n", mn);
        }
    }
    return 0;
}
