#include <bits/stdc++.h>
using namespace std;

const int LOG = 21;

vector<array<int, 26> > ch;
vector<int> fail, pos;
vector<vector<int> > tree;
vector<int> tin, tout, dep;
vector<vector<int> > up;
int dfsClock = 0;

void dfs(int u) {
    tin[u] = ++dfsClock;
    for (int i = 1; i < LOG; i++) up[i][u] = up[i - 1][up[i - 1][u]];
    for (size_t i = 0; i < tree[u].size(); i++) {
        int v = tree[u][i];
        dep[v] = dep[u] + 1;
        up[0][v] = u;
        dfs(v);
    }
    tout[u] = dfsClock;
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int i = 0; i < LOG; i++) if ((diff >> i) & 1) u = up[i][u];
    if (u == v) return u;
    for (int i = LOG - 1; i >= 0; i--) {
        if (up[i][u] != up[i][v]) { u = up[i][u]; v = up[i][v]; }
    }
    return up[0][u];
}

struct BIT {
    vector<int> t;
    int n;
    BIT(int n) : n(n), t(n + 2, 0) {}
    void add(int i, int v) { for (; i <= n; i += i & -i) t[i] += v; }
    int query(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
};

int main() {
    int n;
    scanf("%d", &n);
    ch.push_back(array<int, 26>{});
    pos.resize(n + 1);
    char buf[2000005];
    for (int i = 1; i <= n; i++) {
        scanf("%s", buf);
        int u = 0;
        for (int k = 0; buf[k]; k++) {
            int c = buf[k] - 'a';
            if (!ch[u][c]) {
                ch.push_back(array<int, 26>{});
                ch[u][c] = (int)ch.size() - 1;
            }
            u = ch[u][c];
        }
        pos[i] = u;
    }
    int nodes = (int)ch.size();
    fail.assign(nodes, 0);
    queue<int> q;
    for (int c = 0; c < 26; c++) {
        if (ch[0][c]) q.push(ch[0][c]);
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int c = 0; c < 26; c++) {
            int v = ch[u][c];
            if (v) {
                fail[v] = ch[fail[u]][c];
                q.push(v);
            } else {
                ch[u][c] = ch[fail[u]][c];
            }
        }
    }
    tree.resize(nodes);
    for (int u = 1; u < nodes; u++) tree[fail[u]].push_back(u);
    tin.resize(nodes); tout.resize(nodes); dep.assign(nodes, 0);
    up.assign(LOG, vector<int>(nodes, 0));
    dfs(0);

    BIT bit(nodes);
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            scanf("%s", buf);
            vector<int> vs;
            int u = 0;
            for (int k = 0; buf[k]; k++) {
                u = ch[u][buf[k] - 'a'];
                vs.push_back(u);
            }
            sort(vs.begin(), vs.end(), [&](int a, int b) { return tin[a] < tin[b]; });
            vs.erase(unique(vs.begin(), vs.end()), vs.end());
            for (size_t i = 0; i < vs.size(); i++) bit.add(tin[vs[i]], 1);
            for (size_t i = 1; i < vs.size(); i++) bit.add(tin[lca(vs[i - 1], vs[i])], -1);
        } else {
            int x;
            scanf("%d", &x);
            int p = pos[x];
            printf("%d\n", bit.query(tout[p]) - bit.query(tin[p] - 1));
        }
    }
    return 0;
}
// Time: O((sum len + Q) log N), Memory: O(N*26)
