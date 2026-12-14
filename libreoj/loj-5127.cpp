#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    DSU(int n): p(n + 1) { for (int i = 0; i <= n; i++) p[i] = i; }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        p[a] = b; return true;
    }
};

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d%d", &n, &m);
        vector<int> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
        for (int i = 1; i <= n; i++) scanf("%d", &b[i]);
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < m; i++) {
            int u, v; scanf("%d%d", &u, &v);
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        bool ok = true;
        for (int i = 1; i <= n; i++) if (b[i] > a[i]) ok = false;

        vector<vector<int>> byB(n + 1);
        for (int i = 1; i <= n; i++) byB[b[i]].push_back(i);

        DSU dsu(n);
        vector<set<int>> src(n + 1);
        vector<char> active(n + 1, 0);

        for (int c = 1; c <= n && ok; c++) {
            for (int v : byB[c]) {
                active[v] = 1;
                src[v].insert(a[v]);
            }
            for (int v : byB[c]) {
                for (int u : adj[v]) {
                    if (active[u]) {
                        int rv = dsu.find(v), ru = dsu.find(u);
                        if (rv != ru) {
                            if (src[rv].size() > src[ru].size()) swap(rv, ru);
                            for (int x : src[rv]) src[ru].insert(x);
                            dsu.p[rv] = ru;
                        }
                    }
                }
            }
            for (int v : byB[c]) {
                int r = dsu.find(v);
                if (!src[r].count(c)) { ok = false; break; }
            }
        }
        printf(ok ? "1\n" : "0\n");
    }
    return 0;
}
// Time: O((n+m) log n), Memory: O(n+m)
