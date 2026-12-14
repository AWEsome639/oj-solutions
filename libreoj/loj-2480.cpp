#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int LOG = 18;

int n, m, p;
int eu[MAXN], ev[MAXN];
vector<pair<int,int>> adj[MAXN]; // (to, edge id)

int dfn[MAXN], low[MAXN], timer;
bool bridge[MAXN];

void tarjan(int u, int faEdge) {
    dfn[u] = low[u] = ++timer;
    for (auto &e : adj[u]) {
        int v = e.first, id = e.second;
        if (id == faEdge) continue;
        if (!dfn[v]) {
            tarjan(v, id);
            low[u] = min(low[u], low[v]);
            if (low[v] > dfn[u]) bridge[id] = true;
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int comp[MAXN], compCnt;
void dfsComp(int u, int c) {
    comp[u] = c;
    for (auto &e : adj[u]) {
        int v = e.first, id = e.second;
        if (bridge[id] || comp[v]) continue;
        dfsComp(v, c);
    }
}

vector<pair<int,int>> tree[MAXN]; // (to, edge id)
int par[MAXN], depth[MAXN], up[MAXN][LOG];
long long diffUp[MAXN], diffDown[MAXN];
long long cntUp[MAXN], cntDown[MAXN];

void dfsTree(int u, int fa) {
    par[u] = fa;
    up[u][0] = fa == 0 ? u : fa;
    for (int j = 1; j < LOG; j++)
        up[u][j] = up[up[u][j-1]][j-1];
    for (auto &e : tree[u]) {
        int v = e.first;
        if (v == fa) continue;
        depth[v] = depth[u] + 1;
        dfsTree(v, u);
    }
}

int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int j = 0; j < LOG; j++)
        if (diff >> j & 1) u = up[u][j];
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; j--)
        if (up[u][j] != up[v][j]) {
            u = up[u][j];
            v = up[v][j];
        }
    return up[u][0];
}

void accumulate(int u, int fa) {
    cntUp[u] = diffUp[u];
    cntDown[u] = diffDown[u];
    for (auto &e : tree[u]) {
        int v = e.first;
        if (v == fa) continue;
        accumulate(v, u);
        cntUp[u] += cntUp[v];
        cntDown[u] += cntDown[v];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        cin >> eu[i] >> ev[i];
        adj[eu[i]].push_back({ev[i], i});
        adj[ev[i]].push_back({eu[i], i});
    }

    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i, -1);

    for (int i = 1; i <= n; i++)
        if (!comp[i]) dfsComp(i, ++compCnt);

    for (int i = 0; i < m; i++) {
        if (bridge[i]) {
            int c1 = comp[eu[i]], c2 = comp[ev[i]];
            tree[c1].push_back({c2, i});
            tree[c2].push_back({c1, i});
        }
    }

    for (int i = 1; i <= compCnt; i++)
        if (!par[i]) dfsTree(i, 0);

    cin >> p;
    for (int i = 0; i < p; i++) {
        int x, y;
        cin >> x >> y;
        int cx = comp[x], cy = comp[y];
        int l = lca(cx, cy);
        diffUp[cx]++;
        diffUp[l]--;
        diffDown[cy]++;
        diffDown[l]--;
    }

    for (int i = 1; i <= compCnt; i++)
        if (par[i] == 0) accumulate(i, 0);

    string ans(m, 'B');
    for (int i = 0; i < m; i++) {
        if (!bridge[i]) { ans[i] = 'B'; continue; }
        int ca = comp[eu[i]], cb = comp[ev[i]];
        int child, parent;
        if (par[cb] == ca) { child = cb; parent = ca; }
        else { child = ca; parent = cb; }
        long long upc = cntUp[child];
        long long downc = cntDown[child];
        if (upc && downc) { ans[i] = 'B'; continue; }
        char cUp, cDown;
        if (child == ca) { cUp = 'R'; cDown = 'L'; } // eu->ev, ev->eu
        else { cUp = 'L'; cDown = 'R'; }
        if (upc) ans[i] = cUp;
        else if (downc) ans[i] = cDown;
        else ans[i] = 'B';
    }

    cout << ans << '\n';
    return 0;
}
