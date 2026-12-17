#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100005;

static char ioBuf[1 << 20];
static int ioLen = 0, ioPos = 0;

static inline char gc() {
    if (ioPos == ioLen) {
        ioLen = (int)fread(ioBuf, 1, sizeof(ioBuf), stdin);
        ioPos = 0;
        if (ioLen <= 0) return 0;
    }
    return ioBuf[ioPos++];
}

static inline int readInt() {
    char c = gc();
    while (c < '0' || c > '9') c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

static inline char readOp() {
    char c = gc();
    while (c != 'C' && c != 'Q') c = gc();
    return c;
}

/* A segment of a path: left color, right color, number of color blocks, length */
struct Node {
    int lc, rc, cnt, len;
};

static inline Node emptyNode() {
    Node t;
    t.lc = t.rc = t.cnt = t.len = 0;
    return t;
}

/* Concatenate b right after a */
static inline Node mergeNode(const Node &a, const Node &b) {
    if (a.len == 0) return b;
    if (b.len == 0) return a;
    Node r;
    r.lc = a.lc;
    r.rc = b.rc;
    r.len = a.len + b.len;
    r.cnt = a.cnt + b.cnt - (a.rc == b.lc ? 1 : 0);
    return r;
}

/* Reverse the direction of a segment */
static inline Node reverseNode(Node a) {
    int t = a.lc;
    a.lc = a.rc;
    a.rc = t;
    return a;
}

int n, m;
int col[MAXN];
vector<int> adj[MAXN];
int fa[MAXN], dep[MAXN], siz[MAXN], son[MAXN];
int top[MAXN], dfn[MAXN], rdfn[MAXN];

int segLc[MAXN << 2], segRc[MAXN << 2], segCnt[MAXN << 2], segLazy[MAXN << 2];

static inline void pushUp(int p) {
    segLc[p] = segLc[p << 1];
    segRc[p] = segRc[p << 1 | 1];
    segCnt[p] = segCnt[p << 1] + segCnt[p << 1 | 1]
                - (segRc[p << 1] == segLc[p << 1 | 1] ? 1 : 0);
}

void build(int p, int l, int r) {
    segLazy[p] = 0;
    if (l == r) {
        int c = col[rdfn[l]];
        segLc[p] = c;
        segRc[p] = c;
        segCnt[p] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    pushUp(p);
}

static inline void applyTag(int p, int c) {
    segLc[p] = c;
    segRc[p] = c;
    segCnt[p] = 1;
    segLazy[p] = c;
}

static inline void pushDown(int p) {
    int c = segLazy[p];
    if (c) {
        applyTag(p << 1, c);
        applyTag(p << 1 | 1, c);
        segLazy[p] = 0;
    }
}

void update(int p, int l, int r, int ql, int qr, int c) {
    if (ql <= l && r <= qr) {
        applyTag(p, c);
        return;
    }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(p << 1, l, mid, ql, qr, c);
    if (qr > mid) update(p << 1 | 1, mid + 1, r, ql, qr, c);
    pushUp(p);
}

Node query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        Node t;
        t.lc = segLc[p];
        t.rc = segRc[p];
        t.cnt = segCnt[p];
        t.len = r - l + 1;
        return t;
    }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (qr <= mid) return query(p << 1, l, mid, ql, qr);
    if (ql > mid) return query(p << 1 | 1, mid + 1, r, ql, qr);
    return mergeNode(query(p << 1, l, mid, ql, qr),
                     query(p << 1 | 1, mid + 1, r, ql, qr));
}

/* Paint every node on the path a-b with color c */
void updatePath(int a, int b, int c) {
    while (top[a] != top[b]) {
        if (dep[top[a]] < dep[top[b]]) {
            int t = a; a = b; b = t;
        }
        update(1, 1, n, dfn[top[a]], dfn[a], c);
        a = fa[top[a]];
    }
    if (dep[a] > dep[b]) {
        int t = a; a = b; b = t;
    }
    update(1, 1, n, dfn[a], dfn[b], c);
}

/* Count color blocks on the path a-b */
Node queryPath(int a, int b) {
    Node leftPart = emptyNode();   /* ordered from a upward */
    Node rightPart = emptyNode();  /* ordered from lca downward to b */
    while (top[a] != top[b]) {
        if (dep[top[a]] >= dep[top[b]]) {
            Node t = query(1, 1, n, dfn[top[a]], dfn[a]);
            leftPart = mergeNode(leftPart, reverseNode(t));
            a = fa[top[a]];
        } else {
            Node t = query(1, 1, n, dfn[top[b]], dfn[b]);
            rightPart = mergeNode(t, rightPart);
            b = fa[top[b]];
        }
    }
    if (dep[a] >= dep[b]) {
        Node t = query(1, 1, n, dfn[b], dfn[a]);
        leftPart = mergeNode(leftPart, reverseNode(t));
    } else {
        Node t = query(1, 1, n, dfn[a], dfn[b]);
        rightPart = mergeNode(t, rightPart);
    }
    return mergeNode(leftPart, rightPart);
}

int main() {
    n = readInt();
    m = readInt();
    for (int i = 1; i <= n; ++i) col[i] = readInt();
    for (int i = 1; i < n; ++i) {
        int u = readInt();
        int v = readInt();
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    /* First pass: father, depth, order (iterative, avoids deep recursion) */
    static int order[MAXN];
    static int stk[MAXN];
    static int chainHead[MAXN];
    int ocnt = 0;
    int sp = 0;
    fa[1] = 0;
    dep[1] = 1;
    stk[sp++] = 1;
    while (sp) {
        int u = stk[--sp];
        order[++ocnt] = u;
        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i];
            if (v == fa[u]) continue;
            fa[v] = u;
            dep[v] = dep[u] + 1;
            stk[sp++] = v;
        }
    }

    /* Subtree sizes and heavy son, processing in reverse order */
    for (int i = ocnt; i >= 1; --i) {
        int u = order[i];
        siz[u] = 1;
        son[u] = 0;
        for (size_t j = 0; j < adj[u].size(); ++j) {
            int v = adj[u][j];
            if (v == fa[u]) continue;
            siz[u] += siz[v];
            if (son[u] == 0 || siz[v] > siz[son[u]]) son[u] = v;
        }
    }

    /* Second pass: heavy-light decomposition */
    int timer = 0;
    sp = 0;
    stk[sp] = 1;
    chainHead[sp] = 1;
    ++sp;
    while (sp) {
        --sp;
        int u = stk[sp];
        int h = chainHead[sp];
        int cur = u;
        while (cur) {
            top[cur] = h;
            dfn[cur] = ++timer;
            rdfn[timer] = cur;
            for (size_t j = 0; j < adj[cur].size(); ++j) {
                int v = adj[cur][j];
                if (v != fa[cur] && v != son[cur]) {
                    stk[sp] = v;
                    chainHead[sp] = v;
                    ++sp;
                }
            }
            cur = son[cur];
        }
    }

    build(1, 1, n);

    for (int i = 0; i < m; ++i) {
        char op = readOp();
        if (op == 'C') {
            int a = readInt();
            int b = readInt();
            int c = readInt();
            updatePath(a, b, c);
        } else {
            int a = readInt();
            int b = readInt();
            Node res = queryPath(a, b);
            printf("%d\n", res.cnt);
        }
    }
    return 0;
}
