#include <bits/stdc++.h>
using namespace std;

int n, d;
vector<vector<int>> g;
vector<int> f;
int ans = 0;

void dfs(int u, int p) {
    f[u] = d;
    for (int v : g[u]) {
        if (v == p) continue;
        dfs(v, u);
        if (f[u] + f[v] + 1 < d) {
            --ans;
            f[u] = max(f[u], f[v] + 1);
        } else {
            f[u] = min(f[u], f[v] + 1);
        }
    }
    if (f[u] >= d) {
        ++ans;
        f[u] = 0;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> d;
    g.assign(n, vector<int>());
    f.assign(n, 0);
    for (int i = 1; i < n; ++i) {
        int x;
        cin >> x;
        g[i].push_back(x);
        g[x].push_back(i);
    }
    dfs(0, -1);
    cout << ans << "\n";
    return 0;
}
// Time: O(n), Memory: O(n)
