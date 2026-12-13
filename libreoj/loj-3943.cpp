#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int LOG = 20;

int n;
vector<int> adj[MAXN];
int dep[MAXN], fa[MAXN][LOG];
int dsu[MAXN];
long long dp[MAXN];

int find(int x) {
    while (dsu[x] != x) { dsu[x] = dsu[dsu[x]]; x = dsu[x]; }
    return x;
}

void buildRoot() {
    for (int i = 1; i <= n; ++i) dep[i] = -1;
    dep[1] = 0;
    vector<int> stk; stk.push_back(1);
    fa[1][0] = 0;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        for (int v : adj[u]) {
            if (dep[v] == -1) {
                dep[v] = dep[u] + 1;
                fa[v][0] = u;
                for (int k = 1; k < LOG; ++k)
                    fa[v][k] = fa[fa[v][k-1]][k-1];
                stk.push_back(v);
            }
        }
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int k = 0; k < LOG; ++k)
        if (diff >> k & 1) u = fa[u][k];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k)
        if (fa[u][k] != fa[v][k]) { u = fa[u][k]; v = fa[v][k]; }
    return fa[u][0];
}

long long dis(int u, int v) {
    int w = lca(u, v);
    return dep[u] + dep[v] - 2LL * dep[w];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) cin >> p[i];
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        int u = p[x], v = p[y];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    buildRoot();
    for (int i = 1; i <= n; ++i) dsu[i] = i;
    for (int u = 1; u <= n; ++u) {
        for (int v : adj[u]) {
            int r = find(v);
            if (r < u) {
                dsu[r] = u;
                dp[u] = max(dp[u], dp[r] + dis(r, u));
            }
        }
    }
    cout << dp[n] << '\n';
    return 0;
}
// Time: O(N log N), Memory: O(N log N)
