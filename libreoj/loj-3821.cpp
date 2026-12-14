#include <bits/stdc++.h>
using namespace std;

int n, m, s, t;
vector<vector<int>> g, rg;
vector<char> reachT;

void bfsReach() {
    queue<int> q;
    reachT.assign(n + 1, 0);
    reachT[t] = 1;
    q.push(t);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : rg[u]) {
            if (!reachT[v]) { reachT[v] = 1; q.push(v); }
        }
    }
}

vector<int> comp;
vector<vector<int>> compNodes;
vector<int> outdeg;

void kosaraju() {
    vector<char> vis(n + 1, 0);
    vector<int> order;
    function<void(int)> dfs1 = [&](int u) {
        vis[u] = 1;
        for (int v : g[u]) if (reachT[v] && !vis[v]) dfs1(v);
        order.push_back(u);
    };
    for (int i = 1; i <= n; ++i) if (reachT[i] && !vis[i]) dfs1(i);

    comp.assign(n + 1, -1);
    function<void(int, int)> dfs2 = [&](int u, int c) {
        comp[u] = c;
        compNodes[c].push_back(u);
        for (int v : rg[u]) if (reachT[v] && comp[v] == -1) dfs2(v, c);
    };
    int c = 0;
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        if (comp[u] == -1) { compNodes.push_back({}); dfs2(u, c); ++c; }
    }
}

int main() {
    scanf("%d %d %d %d", &n, &m, &s, &t);
    g.assign(n + 1, {});
    rg.assign(n + 1, {});
    outdeg.assign(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int u, v; scanf("%d %d", &u, &v);
        g[u].push_back(v);
        rg[v].push_back(u);
        ++outdeg[u];
    }
    bfsReach();
    if (!reachT[s]) { printf("INF\n"); return 0; }

    kosaraju();
    int C = compNodes.size();

    // topo: comp edge c->d, d processed first
    vector<vector<int>> cg(C), crg(C);
    for (int u = 1; u <= n; ++u) {
        if (!reachT[u]) continue;
        for (int v : g[u]) {
            if (reachT[v] && comp[v] != comp[u]) {
                cg[comp[u]].push_back(comp[v]);
                crg[comp[v]].push_back(comp[u]);
            }
        }
    }
    vector<int> indeg(C, 0);
    for (int i = 0; i < C; ++i) {
        sort(cg[i].begin(), cg[i].end());
        cg[i].erase(unique(cg[i].begin(), cg[i].end()), cg[i].end());
        for (int d : cg[i]) ++indeg[d];
    }
    queue<int> tq;
    for (int i = 0; i < C; ++i) if (indeg[i] == 0) tq.push(i);
    vector<int> topo;
    while (!tq.empty()) {
        int u = tq.front(); tq.pop();
        topo.push_back(u);
        for (int v : cg[u]) if (--indeg[v] == 0) tq.push(v);
    }
    // reverse topo so targets done first
    reverse(topo.begin(), topo.end());

    vector<double> E(n + 1, 0);
    vector<char> infComp(C, 0);
    vector<int> idx(n + 1, -1);

    for (int c : topo) {
        if (infComp[c]) continue;
        for (int d : cg[c]) if (infComp[d]) { infComp[c] = 1; break; }
        if (infComp[c]) continue;
        vector<int> &nodes = compNodes[c];
        int sz = nodes.size();
        for (int i = 0; i < sz; ++i) idx[nodes[i]] = i;

        bool trap = false;
        for (int u : nodes) {
            for (int v : g[u]) if (!reachT[v]) { trap = true; break; }
            if (trap) break;
        }
        if (trap) { infComp[c] = 1; continue; }

        vector<vector<double>> A(sz, vector<double>(sz, 0.0));
        vector<double> b(sz, 0.0);
        for (int i = 0; i < sz; ++i) {
            int u = nodes[i];
            A[i][i] = 1.0;
            if (u == t) { b[i] = 0.0; continue; }
            b[i] = 1.0;
            double od = outdeg[u];
            for (int v : g[u]) {
                if (comp[v] == c) A[i][idx[v]] -= 1.0 / od;
                else b[i] += E[v] / od;
            }
        }
        // Gaussian elimination
        bool singular = false;
        for (int col = 0; col < sz; ++col) {
            int piv = -1;
            double best = 0.0;
            for (int row = col; row < sz; ++row) {
                if (fabs(A[row][col]) > best) { best = fabs(A[row][col]); piv = row; }
            }
            if (piv == -1 || best < 1e-12) { singular = true; break; }
            swap(A[col], A[piv]); swap(b[col], b[piv]);
            double div = A[col][col];
            for (int j = col; j < sz; ++j) A[col][j] /= div;
            b[col] /= div;
            for (int row = 0; row < sz; ++row) {
                if (row == col) continue;
                double f = A[row][col];
                if (fabs(f) < 1e-15) continue;
                for (int j = col; j < sz; ++j) A[row][j] -= f * A[col][j];
                b[row] -= f * b[col];
            }
        }
        if (singular) { infComp[c] = 1; continue; }
        for (int i = 0; i < sz; ++i) E[nodes[i]] = b[i];
    }

    if (infComp[comp[s]] || !isfinite(E[s])) printf("INF\n");
    else printf("%.3f\n", E[s]);
    return 0;
}
// Time: O(n + m + sum(sz^3)), Memory: O(n + m)
