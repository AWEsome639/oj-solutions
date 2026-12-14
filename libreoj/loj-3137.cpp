#include <bits/stdc++.h>
using namespace std;

int N;
int a[3005][3005];

struct DSU {
    int fa[3005];
    void init(int n) { for (int i = 1; i <= n; i++) fa[i] = i; }
    int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
    bool merge(int u, int v) {
        u = find(u); v = find(v);
        if (u == v) return false;
        fa[u] = v;
        return true;
    }
};

DSU d0, d1, d2;
vector<int> g[3005];
vector<pair<int, int>> ansEdges;

void dfs(int u, int fa, int son, int rt) {
    if (son != u && a[u][son] != a[fa][son] && a[fa][rt] != a[fa][son] && a[u][son] == a[u][rt]) {
        d2.merge(u, rt);
    }
    for (int v : g[u]) {
        if (v != fa) dfs(v, u, son, rt);
    }
}

int main() {
    int subtask;
    scanf("%d", &subtask);
    scanf("%d", &N);
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++)
            scanf("%d", &a[i][j]);

    d0.init(N); d1.init(N); d2.init(N);

    for (int i = 1; i <= N; i++)
        for (int j = i + 1; j <= N; j++)
            if (a[i][j] == 1) d0.merge(i, j);

    for (int i = 1; i <= N; i++) {
        if (d0.find(i) != i) continue;
        for (int j = i + 1; j <= N; j++) {
            if (d0.find(j) != j) continue;
            if (a[i][j] == 2 && d1.merge(i, j)) {
                g[i].push_back(j);
                g[j].push_back(i);
                ansEdges.push_back({i, j});
            }
        }
    }

    for (int u = 1; u <= N; u++) {
        if (d0.find(u) != u) continue;
        for (int v : g[u]) dfs(v, u, v, u);
    }

    vector<int> col(N + 1);
    for (int i = 1; i <= N; i++) col[i] = i;
    for (int i = 1; i <= N; i++) {
        if (d0.find(i) == i) col[i] = col[d2.find(i)];
    }
    for (int i = 1; i <= N; i++) {
        if (d0.find(i) != i) {
            col[i] = col[d0.find(i)];
            ansEdges.push_back({i, d0.find(i)});
        }
    }

    for (int i = 1; i <= N; i++)
        printf("%d%c", col[i], i == N ? '\n' : ' ');
    for (auto &e : ansEdges)
        printf("%d %d\n", e.first, e.second);
    return 0;
}
// Time: O(N^2), Memory: O(N^2)
