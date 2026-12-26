#include <bits/stdc++.h>
using namespace std;

static int dfn[10005], low[10005], timer_;
static char cut_[10005];
static vector<pair<int, int> > adj[10005];
static int n;
static int eid_;

void dfs(int u, int pe) {
    dfn[u] = low[u] = ++timer_;
    int children = 0;
    for (size_t i = 0; i < adj[u].size(); i++) {
        int v = adj[u][i].first;
        int id = adj[u][i].second;
        if (id == pe) continue;
        if (!dfn[v]) {
            dfs(v, id);
            low[u] = min(low[u], low[v]);
            if (pe != -1 && low[v] >= dfn[u]) cut_[u] = 1;
            children++;
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (pe == -1 && children > 1) cut_[u] = 1;
}

int main() {
    while (scanf("%d %d", &n, &eid_) == 2) {
        if (n == 0 && eid_ == 0) break;
        int m = eid_;
        for (int i = 0; i <= n; i++) { adj[i].clear(); dfn[i] = low[i] = 0; cut_[i] = 0; }
        timer_ = 0;
        for (int i = 0; i < m; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            if (u == v) continue;
            adj[u].push_back(make_pair(v, i));
            adj[v].push_back(make_pair(u, i));
        }
        for (int i = 1; i <= n; i++) if (!dfn[i]) dfs(i, -1);
        int cnt = 0;
        for (int i = 1; i <= n; i++) if (cut_[i]) cnt++;
        printf("%d\n", cnt);
    }
    return 0;
}
