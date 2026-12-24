#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, X, Y;
    if (!(cin >> N >> X >> Y)) return 0;
    vector<vector<int>> g(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> par(N + 1, 0), stk;
    vector<char> vis(N + 1, 0);
    stk.push_back(X);
    vis[X] = 1;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        for (int v : g[u]) if (!vis[v]) { vis[v] = 1; par[v] = u; stk.push_back(v); }
    }
    vector<int> path;
    for (int cur = Y;; cur = par[cur]) {
        path.push_back(cur);
        if (cur == X) break;
    }
    reverse(path.begin(), path.end());
    for (int i = 0; i < (int)path.size(); ++i) {
        if (i) cout << ' ';
        cout << path[i];
    }
    cout << "\n";
    return 0;
}
