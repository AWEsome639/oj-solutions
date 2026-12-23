#include <bits/stdc++.h>
using namespace std;
int N, M, timer_;
vector<vector<pair<int,int>>> adj;
vector<int> tin, low;
vector<pair<int,int>> edges;
vector<char> isBridge;
void dfs(int v, int pe) {
    tin[v] = low[v] = ++timer_;
    for (auto &pr : adj[v]) {
        int to = pr.first, id = pr.second;
        if (id == pe) continue;
        if (tin[to]) {
            low[v] = min(low[v], tin[to]);
        } else {
            dfs(to, id);
            low[v] = min(low[v], low[to]);
            if (low[to] > tin[v]) isBridge[id] = 1;
        }
    }
}
int main() {
    int NC;
    if (scanf("%d", &NC) != 1) return 0;
    for (int cas = 1; cas <= NC; ++cas) {
        scanf("%d %d", &N, &M);
        adj.assign(N + 1, {});
        tin.assign(N + 1, 0);
        low.assign(N + 1, 0);
        edges.resize(M);
        isBridge.assign(M, 0);
        timer_ = 0;
        for (int i = 0; i < M; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            edges[i] = {a, b};
            adj[a].push_back({b, i});
            adj[b].push_back({a, i});
        }
        for (int i = 1; i <= N; ++i) if (!tin[i]) dfs(i, -1);
        vector<pair<int,int>> crit;
        for (int i = 0; i < M; ++i) if (isBridge[i]) {
            int a = edges[i].first, b = edges[i].second;
            if (a > b) swap(a, b);
            crit.push_back({a, b});
        }
        sort(crit.begin(), crit.end());
        crit.erase(unique(crit.begin(), crit.end()), crit.end());
        printf("Caso #%d", cas);
        if (crit.empty()) printf(" Sin bloqueos\n");
        else {
            printf(" %d", (int)crit.size());
            for (auto &e : crit) printf(" %d %d", e.first, e.second);
            printf("\n");
        }
    }
    return 0;
}
