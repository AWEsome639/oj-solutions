#include <bits/stdc++.h>
using namespace std;

static const int LOG = 18;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<array<int, LOG>> up(n + 1);
    for (int i = 0; i <= n; i++) up[i].fill(0);
    vector<int> dep(n + 1, 0);
    vector<char> vis(n + 1, 0);
    vector<int> st;
    st.push_back(1);
    vis[1] = 1;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (int v : adj[u]) {
            if (!vis[v]) {
                vis[v] = 1;
                dep[v] = dep[u] + 1;
                up[v][0] = u;
                for (int k = 1; k < LOG; k++) up[v][k] = up[up[v][k - 1]][k - 1];
                st.push_back(v);
            }
        }
    }
    auto climb = [&](int v, int steps) {
        for (int k = 0; k < LOG; k++) {
            if (steps & (1 << k)) v = up[v][k];
        }
        return v;
    };
    auto lca = [&](int a, int b) {
        if (dep[a] < dep[b]) swap(a, b);
        int diff = dep[a] - dep[b];
        for (int k = 0; k < LOG; k++) {
            if (diff & (1 << k)) a = up[a][k];
        }
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[a][k] != up[b][k]) {
                a = up[a][k];
                b = up[b][k];
            }
        }
        return up[a][0];
    };
    int q;
    scanf("%d", &q);
    while (q--) {
        int s, t;
        scanf("%d %d", &s, &t);
        int l = lca(s, t);
        int d = dep[s] + dep[t] - 2 * dep[l];
        if (d & 1) {
            printf("-1\n");
        } else {
            int half = d / 2;
            int p;
            if (half <= dep[s] - dep[l]) p = climb(s, half);
            else p = climb(t, half);
            printf("%d %d\n", p, half);
        }
    }
    return 0;
}
