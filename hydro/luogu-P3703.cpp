#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int LOGN = 18;

int n, m;
vector<int> adj[MAXN];

/* information of the original rooted tree */
int par[MAXN], dep[MAXN], sz[MAXN];
int dfn[MAXN], rdfn[MAXN], dfnCnt;
int up_[LOGN][MAXN];

/* Link-Cut Tree: one color class is exactly one preferred path */
int ch[MAXN][2], fa[MAXN];

/* Segment tree on DFS order: range add, range max */
int mx[MAXN << 2], lz[MAXN << 2];

void build(int o, int l, int r) {
    if (l == r) {
        /* initially every vertex has its own color: value = depth + 1 */
        mx[o] = dep[rdfn[l]] + 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid);
    build(o << 1 | 1, mid + 1, r);
    mx[o] = max(mx[o << 1], mx[o << 1 | 1]);
}

void applyTag(int o, int v) {
    mx[o] += v;
    lz[o] += v;
}

void pushDown(int o) {
    if (lz[o] != 0) {
        applyTag(o << 1, lz[o]);
        applyTag(o << 1 | 1, lz[o]);
        lz[o] = 0;
    }
}

void rangeAdd(int o, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) {
        applyTag(o, v);
        return;
    }
    pushDown(o);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeAdd(o << 1, l, mid, ql, qr, v);
    if (qr > mid) rangeAdd(o << 1 | 1, mid + 1, r, ql, qr, v);
    mx[o] = max(mx[o << 1], mx[o << 1 | 1]);
}

int rangeMax(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mx[o];
    pushDown(o);
    int mid = (l + r) >> 1;
    int res = -(1 << 29);
    if (ql <= mid) res = max(res, rangeMax(o << 1, l, mid, ql, qr));
    if (qr > mid) res = max(res, rangeMax(o << 1 | 1, mid + 1, r, ql, qr));
    return res;
}

void addSubtree(int u, int v) {
    rangeAdd(1, 1, n, dfn[u], dfn[u] + sz[u] - 1, v);
}

int querySubtree(int u) {
    return rangeMax(1, 1, n, dfn[u], dfn[u] + sz[u] - 1);
}

int queryPoint(int u) {
    return rangeMax(1, 1, n, dfn[u], dfn[u]);
}

bool isRoot(int x) {
    int f = fa[x];
    if (f == 0) return true;
    return ch[f][0] != x && ch[f][1] != x;
}

void rotateNode(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x) ? 1 : 0;
    int w = ch[x][k ^ 1];
    if (!isRoot(y)) ch[z][ch[z][1] == y ? 1 : 0] = x;
    fa[x] = z;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    ch[y][k] = w;
    if (w) fa[w] = y;
}

void splay(int x) {
    while (!isRoot(x)) {
        int y = fa[x], z = fa[y];
        if (!isRoot(y)) {
            if ((ch[y][1] == x) == (ch[z][1] == y)) rotateNode(y);
            else rotateNode(x);
        }
        rotateNode(x);
    }
}

int leftmost(int x) {
    while (ch[x][0]) x = ch[x][0];
    return x;
}

/*
   access(x): the whole path root..x becomes one color (one preferred path).
   While walking up, the preferred child of a vertex u changes from p to q:
     - edge u-p becomes light  -> every vertex in subtree(p) gains one color
     - edge u-q becomes solid  -> every vertex in subtree(q) loses one color
   p and q are the top vertices of the two path pieces, that is the
   leftmost vertices of the corresponding splay trees.
*/
void access(int x0) {
    int y = 0;
    int x = x0;
    while (x) {
        splay(x);
        int nx = fa[x];
        if (ch[x][1]) {
            int r = ch[x][1];
            ch[x][1] = 0;
            int p = leftmost(r);
            splay(p);
            addSubtree(p, 1);
        }
        if (y) {
            int q = leftmost(y);
            splay(q);
            addSubtree(q, -1);
            ch[x][1] = q;
        }
        y = x;
        x = nx;
    }
    splay(x0);
}

int getLca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int k = 0; k < LOGN; k++)
        if ((d >> k) & 1) a = up_[k][a];
    if (a == b) return a;
    for (int k = LOGN - 1; k >= 0; k--)
        if (up_[k][a] != up_[k][b]) {
            a = up_[k][a];
            b = up_[k][b];
        }
    return par[a];
}

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    /* iterative BFS to get parent and depth */
    static int order[MAXN];
    int cnt = 0;
    par[1] = 0;
    dep[1] = 0;
    order[cnt++] = 1;
    for (int i = 0; i < cnt; i++) {
        int u = order[i];
        for (size_t j = 0; j < adj[u].size(); j++) {
            int v = adj[u][j];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            order[cnt++] = v;
        }
    }

    /* subtree sizes in reverse BFS order */
    for (int i = 1; i <= n; i++) sz[i] = 1;
    for (int i = cnt - 1; i >= 1; i--) sz[par[order[i]]] += sz[order[i]];

    /* DFS preorder: every subtree is a contiguous interval */
    static int stk[MAXN];
    int top = 0;
    stk[top++] = 1;
    while (top > 0) {
        int u = stk[--top];
        dfn[u] = ++dfnCnt;
        rdfn[dfnCnt] = u;
        for (int j = (int)adj[u].size() - 1; j >= 0; j--) {
            int v = adj[u][j];
            if (v != par[u]) stk[top++] = v;
        }
    }

    build(1, 1, n);

    for (int i = 1; i <= n; i++) up_[0][i] = par[i];
    for (int k = 1; k < LOGN; k++)
        for (int i = 1; i <= n; i++)
            up_[k][i] = up_[k - 1][up_[k - 1][i]];

    /* initial LCT: every vertex is an isolated preferred path */
    for (int i = 1; i <= n; i++) {
        ch[i][0] = ch[i][1] = 0;
        fa[i] = par[i];
    }

    while (m--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int x;
            scanf("%d", &x);
            access(x);
        } else if (op == 2) {
            int x, y;
            scanf("%d %d", &x, &y);
            int l = getLca(x, y);
            int ans = queryPoint(x) + queryPoint(y) - 2 * queryPoint(l) + 1;
            printf("%d\n", ans);
        } else {
            int x;
            scanf("%d", &x);
            printf("%d\n", querySubtree(x));
        }
    }
    return 0;
}
