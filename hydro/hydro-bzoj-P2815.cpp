#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 65534 + 5;
static const int LOG = 18;
int up[MAXN][LOG], dep[MAXN];
int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int diff = dep[a] - dep[b];
    for (int j = 0; j < LOG; j++) if ((diff >> j) & 1) a = up[a][j];
    if (a == b) return a;
    for (int j = LOG - 1; j >= 0; j--) {
        if (up[a][j] != up[b][j]) { a = up[a][j]; b = up[b][j]; }
    }
    return up[a][0];
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<int>> prey(n + 1), preds(n + 1);
    for (int i = 1; i <= n; i++) {
        int x;
        while (cin >> x && x != 0) {
            if (x >= 1 && x <= n) {
                prey[i].push_back(x);
                preds[x].push_back(i);
            }
        }
    }
    vector<int> need(n + 1, 0), parentE(n + 1, 0), order;
    order.reserve(n);
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        need[i] = (int)prey[i].size();
        if (need[i] == 0) q.push(i);
    }
    for (int j = 0; j < LOG; j++) up[0][j] = 0;
    dep[0] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : preds[u]) {
            if (--need[v] == 0) {
                int p = 0;
                bool first = true;
                for (int w : prey[v]) {
                    if (first) { p = w; first = false; }
                    else p = lca(p, w);
                }
                parentE[v] = p;
                dep[v] = dep[p] + 1;
                up[v][0] = p;
                for (int j = 1; j < LOG; j++) up[v][j] = up[up[v][j - 1]][j - 1];
                q.push(v);
            }
        }
    }
    vector<long long> sz(n + 1, 1);
    sz[0] = 1;
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int u = order[idx];
        sz[parentE[u]] += sz[u];
    }
    for (int i = 1; i <= n; i++) cout << sz[i] - 1 << "\n";
    return 0;
}
