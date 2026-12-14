#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

int n, m;
vector<vector<pair<int,int>>> adj;
vector<int> dfn, low, comp, sz;
vector<char> isBridge;
int timer = 0;

void tarjan(int u, int pe) {
    dfn[u] = low[u] = ++timer;
    for (auto e : adj[u]) {
        int v = e.first, id = e.second;
        if (id == pe) continue;
        if (!dfn[v]) {
            tarjan(v, id);
            low[u] = min(low[u], low[v]);
            if (low[v] > dfn[u]) isBridge[id] = 1;
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

void dfsComp(int u, int c) {
    comp[u] = c;
    sz[c]++;
    for (auto e : adj[u]) {
        int v = e.first, id = e.second;
        if (isBridge[id] || comp[v]) continue;
        dfsComp(v, c);
    }
}

vector<vector<int>> tree;
vector<long long> dp0, dp1, dp2;
vector<long long> pw2;

void dfsTree(int u, int pe) {
    dp0[u] = 1;
    dp1[u] = (pw2[sz[u]] - 1 + MOD) % MOD;
    dp2[u] = (pw2[sz[u]] - 1 + MOD) % MOD;
    for (int v : tree[u]) {
        if (v == pe) continue;
        dfsTree(v, u);
        long long c0 = (2LL * dp0[v]) % MOD;
        long long c1 = (dp1[v] + c0) % MOD;
        long long c2 = (dp1[v] + dp2[v]) % MOD;
        long long n0 = dp0[u] * c0 % MOD;
        long long n1 = dp1[u] * c1 % MOD;
        long long n2 = (dp2[u] * c1 % MOD + dp0[u] * c2 % MOD) % MOD;
        dp0[u] = n0; dp1[u] = n1; dp2[u] = n2;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    adj.assign(n + 1, {});
    vector<int> U(m), V(m);
    for (int i = 0; i < m; ++i) {
        cin >> U[i] >> V[i];
        adj[U[i]].push_back({V[i], i});
        adj[V[i]].push_back({U[i], i});
    }
    dfn.assign(n + 1, 0);
    low.assign(n + 1, 0);
    isBridge.assign(m, 0);
    tarjan(1, -1);

    comp.assign(n + 1, 0);
    sz.assign(n + 1, 0);
    int C = 0;
    for (int i = 1; i <= n; ++i) {
        if (!comp[i]) { ++C; dfsComp(i, C); }
    }
    tree.assign(C + 1, {});
    int bridgeCnt = 0;
    for (int i = 0; i < m; ++i) {
        if (isBridge[i]) {
            int cu = comp[U[i]], cv = comp[V[i]];
            tree[cu].push_back(cv);
            tree[cv].push_back(cu);
            ++bridgeCnt;
        }
    }
    pw2.assign(max(m, n) + 2, 1);
    for (int i = 1; i < (int)pw2.size(); ++i) pw2[i] = pw2[i-1] * 2 % MOD;

    dp0.assign(C + 1, 0);
    dp1.assign(C + 1, 0);
    dp2.assign(C + 1, 0);
    dfsTree(1, -1);

    long long ans = dp2[1] * pw2[m - bridgeCnt] % MOD;
    cout << ans << '\n';
    return 0;
}
// Time: O(n+m), Memory: O(n+m)
