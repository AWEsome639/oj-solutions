#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int LOG = 18;
const int BITS = 30;

int n, Q;
vector<int> g[MAXN];
int val[MAXN];
int dep[MAXN], par[LOG][MAXN];
int inT[MAXN], outT[MAXN], eul[MAXN], timer = 0;

struct Trie {
    int ch[2];
    int cnt;
};
vector<Trie> tr;
int subRoot[MAXN], pathRoot[MAXN];

int newNode() {
    tr.push_back(Trie{{0, 0}, 0});
    return (int)tr.size() - 1;
}

int insert(int prev, int v) {
    int root = newNode();
    int cur = root, old = prev;
    for (int b = BITS - 1; b >= 0; b--) {
        int bit = (v >> b) & 1;
        tr[cur].cnt = tr[old].cnt + 1;
        tr[cur].ch[1 - bit] = tr[old].ch[1 - bit];
        int nxt = newNode();
        tr[cur].ch[bit] = nxt;
        cur = nxt;
        old = tr[old].ch[bit];
    }
    tr[cur].cnt = tr[old].cnt + 1;
    return root;
}

void dfs(int u, int p) {
    par[0][u] = p;
    inT[u] = ++timer;
    eul[timer] = val[u];
    pathRoot[u] = insert(pathRoot[p], val[u]);
    for (int v : g[u]) {
        if (v == p) continue;
        dep[v] = dep[u] + 1;
        dfs(v, u);
    }
    outT[u] = timer;
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int j = 0; j < LOG; j++) if (diff >> j & 1) u = par[j][u];
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; j--) {
        if (par[j][u] != par[j][v]) { u = par[j][u]; v = par[j][v]; }
    }
    return par[0][u];
}

int querySub(int l, int r, int z) {
    int R = subRoot[r], L = subRoot[l - 1];
    int ans = 0;
    for (int b = BITS - 1; b >= 0; b--) {
        int bit = (z >> b) & 1;
        int want = 1 - bit;
        int c = tr[tr[R].ch[want]].cnt - tr[tr[L].ch[want]].cnt;
        if (c > 0) {
            ans |= (1 << b);
            R = tr[R].ch[want];
            L = tr[L].ch[want];
        } else {
            R = tr[R].ch[bit];
            L = tr[L].ch[bit];
        }
    }
    return ans;
}

int queryPath(int x, int y, int l, int p, int z) {
    int rx = pathRoot[x], ry = pathRoot[y], rl = pathRoot[l], rp = pathRoot[p];
    int ans = 0;
    for (int b = BITS - 1; b >= 0; b--) {
        int bit = (z >> b) & 1;
        int want = 1 - bit;
        int c = tr[tr[rx].ch[want]].cnt + tr[tr[ry].ch[want]].cnt
              - tr[tr[rl].ch[want]].cnt - tr[tr[rp].ch[want]].cnt;
        if (c > 0) {
            ans |= (1 << b);
            rx = tr[rx].ch[want]; ry = tr[ry].ch[want];
            rl = tr[rl].ch[want]; rp = tr[rp].ch[want];
        } else {
            rx = tr[rx].ch[bit]; ry = tr[ry].ch[bit];
            rl = tr[rl].ch[bit]; rp = tr[rp].ch[bit];
        }
    }
    return ans;
}

int main() {
    scanf("%d %d", &n, &Q);
    for (int i = 1; i <= n; i++) scanf("%d", &val[i]);
    for (int i = 1; i < n; i++) {
        int x, y; scanf("%d %d", &x, &y);
        g[x].push_back(y); g[y].push_back(x);
    }
    tr.reserve(MAXN * BITS * 2 + 5);
    newNode();
    pathRoot[0] = 0;
    dfs(1, 0);
    for (int i = 1; i <= n; i++) subRoot[i] = insert(subRoot[i - 1], eul[i]);
    for (int j = 1; j < LOG; j++)
        for (int u = 1; u <= n; u++)
            par[j][u] = par[j - 1][par[j - 1][u]];
    while (Q--) {
        int op; scanf("%d", &op);
        if (op == 1) {
            int x, y; scanf("%d %d", &x, &y);
            printf("%d\n", querySub(inT[x], outT[x], y));
        } else {
            int x, y, z; scanf("%d %d %d", &x, &y, &z);
            int l = lca(x, y);
            int p = par[0][l];
            printf("%d\n", queryPath(x, y, l, p, z));
        }
    }
    return 0;
}
// Time: O((n+Q) log V), Memory: O(n log V)
