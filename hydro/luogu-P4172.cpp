#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 101005;

int ch[MAXN][2], fa[MAXN], revTag[MAXN];
int val[MAXN], mxVal[MAXN], mxId[MAXN];

inline bool isRoot(int x) {
    return fa[x] == 0 || (ch[fa[x]][0] != x && ch[fa[x]][1] != x);
}

inline void pushUp(int x) {
    mxVal[x] = val[x];
    mxId[x] = x;
    int l = ch[x][0], r = ch[x][1];
    if (l && mxVal[l] > mxVal[x]) {
        mxVal[x] = mxVal[l];
        mxId[x] = mxId[l];
    }
    if (r && mxVal[r] > mxVal[x]) {
        mxVal[x] = mxVal[r];
        mxId[x] = mxId[r];
    }
}

inline void applyRev(int x) {
    if (!x) return;
    swap(ch[x][0], ch[x][1]);
    revTag[x] ^= 1;
}

inline void pushDown(int x) {
    if (revTag[x]) {
        applyRev(ch[x][0]);
        applyRev(ch[x][1]);
        revTag[x] = 0;
    }
}

void rotateNode(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x);
    int w = ch[x][k ^ 1];

    if (!isRoot(y)) {
        ch[z][ch[z][1] == y] = x;
    }
    fa[x] = z;

    ch[x][k ^ 1] = y;
    fa[y] = x;

    ch[y][k] = w;
    if (w) fa[w] = y;

    pushUp(y);
    pushUp(x);
}

void splayNode(int x) {
    static int stk[MAXN];
    int top = 0, y = x;
    stk[++top] = y;

    while (!isRoot(y)) {
        y = fa[y];
        stk[++top] = y;
    }

    while (top) pushDown(stk[top--]);

    while (!isRoot(x)) {
        y = fa[x];
        int z = fa[y];

        if (!isRoot(y)) {
            if ((ch[y][0] == x) ^ (ch[z][0] == y)) rotateNode(x);
            else rotateNode(y);
        }
        rotateNode(x);
    }

    pushUp(x);
}

void accessNode(int x) {
    int last = 0;

    for (int y = x; y; y = fa[y]) {
        splayNode(y);
        ch[y][1] = last;
        pushUp(y);
        last = y;
    }

    splayNode(x);
}

void makeRoot(int x) {
    accessNode(x);
    applyRev(x);
}

int findRoot(int x) {
    accessNode(x);

    while (true) {
        pushDown(x);
        if (!ch[x][0]) break;
        x = ch[x][0];
    }

    splayNode(x);
    return x;
}

void linkNode(int x, int y) {
    makeRoot(x);
    fa[x] = y;
}

void cutNode(int x, int y) {
    makeRoot(x);
    accessNode(y);

    if (ch[y][0] == x && ch[x][1] == 0) {
        ch[y][0] = 0;
        fa[x] = 0;
        pushUp(y);
    }
}

void splitPath(int x, int y) {
    makeRoot(x);
    accessNode(y);
}

struct DSU {
    vector<int> p, sz;

    DSU(int n = 0) {
        init(n);
    }

    void init(int n) {
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        for (int i = 0; i <= n; ++i) p[i] = i;
    }

    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;

        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

struct Edge {
    int u, v, w;
};

struct Operation {
    int k, u, v, id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<Edge> edges(m);
    unordered_map<long long, int> edgeId;
    edgeId.reserve((size_t)m * 2 + 10);
    edgeId.max_load_factor(0.7f);

    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;

        int a = edges[i].u, b = edges[i].v;
        if (a > b) swap(a, b);

        long long key = 1LL * a * (n + 1) + b;
        edgeId[key] = i;
    }

    vector<Operation> ops(q);
    vector<char> deleted(m, 0);

    for (int i = 0; i < q; ++i) {
        cin >> ops[i].k >> ops[i].u >> ops[i].v;
        ops[i].id = -1;

        if (ops[i].k == 2) {
            int a = ops[i].u, b = ops[i].v;
            if (a > b) swap(a, b);

            long long key = 1LL * a * (n + 1) + b;
            int id = edgeId[key];

            ops[i].id = id;
            deleted[id] = 1;
        }
    }

    int totalNodes = n + m;

    for (int i = 1; i <= totalNodes; ++i) {
        val[i] = 0;
        mxVal[i] = 0;
        mxId[i] = i;
        ch[i][0] = ch[i][1] = 0;
        fa[i] = 0;
        revTag[i] = 0;
    }

    for (int i = 0; i < m; ++i) {
        int node = n + i + 1;
        val[node] = edges[i].w;
        mxVal[node] = edges[i].w;
        mxId[node] = node;
    }

    vector<int> order(m);
    iota(order.begin(), order.end(), 0);

    sort(order.begin(), order.end(), [&](int a, int b) {
        return edges[a].w < edges[b].w;
    });

    DSU dsu(n);

    for (int id : order) {
        if (deleted[id]) continue;

        if (dsu.unite(edges[id].u, edges[id].v)) {
            int node = n + id + 1;
            linkNode(edges[id].u, node);
            linkNode(node, edges[id].v);
        }
    }

    vector<int> answer(q, -1);

    for (int i = q - 1; i >= 0; --i) {
        int k = ops[i].k;
        int u = ops[i].u;
        int v = ops[i].v;

        if (k == 1) {
            splitPath(u, v);
            answer[i] = mxVal[v];
        } else {
            int id = ops[i].id;
            int node = n + id + 1;
            int w = edges[id].w;

            if (findRoot(u) != findRoot(v)) {
                linkNode(u, node);
                linkNode(node, v);
            } else {
                splitPath(u, v);

                int oldNode = mxId[v];
                if (val[oldNode] > w) {
                    int oldId = oldNode - n - 1;

                    cutNode(oldNode, edges[oldId].u);
                    cutNode(oldNode, edges[oldId].v);

                    linkNode(u, node);
                    linkNode(node, v);
                }
            }
        }
    }

    for (int i = 0; i < q; ++i) {
        if (ops[i].k == 1) {
            cout << answer[i] << '\n';
        }
    }

    return 0;
}
