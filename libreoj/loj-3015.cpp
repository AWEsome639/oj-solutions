#include <bits/stdc++.h>
using namespace std;

struct Edge { int to, x, t; };

int n;
vector<vector<Edge>> g;
vector<double> K;
vector<double> req;

void dfs(int u, int p) {
    bool leaf = true;
    double need = 0;
    for (const auto &e : g[u]) {
        if (e.to == p) continue;
        leaf = false;
        dfs(e.to, u);
        double child = req[e.to];
        double cur;
        if (e.t == 1) cur = sqrt(child) * 100.0 / e.x;
        else cur = child * 100.0 / e.x;
        need = max(need, cur);
    }
    if (leaf) req[u] = K[u];
    else req[u] = need;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    g.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int a, b, x, t; cin >> a >> b >> x >> t;
        g[a].push_back({b, x, t});
        g[b].push_back({a, x, t});
    }
    K.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> K[i];
    req.assign(n + 1, 0);
    dfs(1, 0);
    cout << fixed << setprecision(3) << req[1] << "\n";
    return 0;
}
// Time: O(N), Memory: O(N)
