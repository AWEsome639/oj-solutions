#include <bits/stdc++.h>
using namespace std;

// DSU parent array for Kruskal
static int dsu[15005];

static int findp(int x) {
    while (dsu[x] != x) {
        dsu[x] = dsu[dsu[x]];
        x = dsu[x];
    }
    return x;
}

struct Edge {
    int x, y, w;
};

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;

    vector<Edge> e(m);
    for (int i = 0; i < m; i++) {
        int x, y, d;
        if (scanf("%d %d %d", &x, &y, &d) != 3) { x = y = 1; d = 1; }
        e[i].x = x;
        e[i].y = y;
        e[i].w = d;
    }

    sort(e.begin(), e.end(), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    for (int i = 1; i <= n; i++) dsu[i] = i;

    // adjacency list of the minimum spanning forest
    vector<vector<pair<int, int> > > adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a = findp(e[i].x);
        int b = findp(e[i].y);
        if (a != b) {
            dsu[a] = b;
            adj[e[i].x].push_back(make_pair(e[i].y, e[i].w));
            adj[e[i].y].push_back(make_pair(e[i].x, e[i].w));
        }
    }

    const int LOG = 15; // 2^14 = 16384 > 15000
    vector<vector<int> > up(LOG, vector<int>(n + 1, 0));
    vector<vector<int> > mx(LOG, vector<int>(n + 1, 0));
    vector<int> depth(n + 1, 0);
    vector<char> vis(n + 1, 0);

    vector<int> stk;
    stk.reserve(n + 1);
    for (int s = 1; s <= n; s++) {
        if (vis[s]) continue;
        vis[s] = 1;
        up[0][s] = 0;
        mx[0][s] = 0;
        depth[s] = 0;
        stk.clear();
        stk.push_back(s);
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            for (size_t j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j].first;
                int w = adj[u][j].second;
                if (!vis[v]) {
                    vis[v] = 1;
                    up[0][v] = u;
                    mx[0][v] = w;
                    depth[v] = depth[u] + 1;
                    stk.push_back(v);
                }
            }
        }
    }

    for (int j = 1; j < LOG; j++) {
        for (int v = 1; v <= n; v++) {
            int p = up[j - 1][v];
            up[j][v] = up[j - 1][p];
            mx[j][v] = max(mx[j - 1][v], mx[j - 1][p]);
        }
    }

    for (int q = 0; q < k; q++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) break;
        if (a == b) {
            printf("0\n");
            continue;
        }
        if (findp(a) != findp(b)) {
            printf("-1\n");
            continue;
        }
        int u = a, v = b;
        int ans = 0;
        if (depth[u] < depth[v]) {
            int t = u; u = v; v = t;
        }
        int diff = depth[u] - depth[v];
        for (int j = 0; j < LOG; j++) {
            if ((diff >> j) & 1) {
                ans = max(ans, mx[j][u]);
                u = up[j][u];
            }
        }
        if (u != v) {
            for (int j = LOG - 1; j >= 0; j--) {
                if (up[j][u] != up[j][v]) {
                    ans = max(ans, max(mx[j][u], mx[j][v]));
                    u = up[j][u];
                    v = up[j][v];
                }
            }
            ans = max(ans, max(mx[0][u], mx[0][v]));
        }
        printf("%d\n", ans);
    }

    return 0;
}
