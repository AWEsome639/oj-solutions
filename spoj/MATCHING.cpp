#include <bits/stdc++.h>
using namespace std;

static int N, M, P;
static vector<vector<int> > adj;
static vector<int> pairU, pairV, dist_;
static const int INF = 1000000000;

static bool bfs() {
    queue<int> q;
    for (int u = 1; u <= N; u++) {
        if (pairU[u] == 0) { dist_[u] = 0; q.push(u); }
        else dist_[u] = INF;
    }
    bool found = false;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            int pu = pairV[v];
            if (pu == 0) found = true;
            else if (dist_[pu] == INF) {
                dist_[pu] = dist_[u] + 1;
                q.push(pu);
            }
        }
    }
    return found;
}
static bool dfs(int u) {
    for (size_t i = 0; i < adj[u].size(); i++) {
        int v = adj[u][i];
        int pu = pairV[v];
        if (pu == 0 || (dist_[pu] == dist_[u] + 1 && dfs(pu))) {
            pairU[u] = v;
            pairV[v] = u;
            return true;
        }
    }
    dist_[u] = INF;
    return false;
}

int main() {
    if (scanf("%d %d %d", &N, &M, &P) != 3) return 0;
    adj.assign(N + 1, vector<int>());
    for (int i = 0; i < P; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (a >= 1 && a <= N && b >= 1 && b <= M) adj[a].push_back(b);
    }
    pairU.assign(N + 1, 0);
    pairV.assign(M + 1, 0);
    dist_.assign(N + 1, 0);
    int matching = 0;
    while (bfs()) {
        for (int u = 1; u <= N; u++) {
            if (pairU[u] == 0 && dfs(u)) matching++;
        }
    }
    printf("%d\n", matching);
    return 0;
}
