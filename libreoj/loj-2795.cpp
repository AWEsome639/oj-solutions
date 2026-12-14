#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<string> g;

int main() {
    scanf("%d %d", &N, &M);
    g.resize(N);
    for (int i = 0; i < N; i++) {
        char buf[2005];
        scanf("%s", buf);
        g[i] = buf;
    }

    vector<int> id(N * M, -1);
    vector<pair<int,int>> cars;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (g[i][j] != '.') {
                id[i * M + j] = (int)cars.size();
                cars.push_back({i, j});
            }
    int C = cars.size();

    // nearest car in each direction, cell index or -1
    vector<int> rt(N * M, -1), lt(N * M, -1), dn(N * M, -1), up(N * M, -1);
    for (int i = 0; i < N; i++) {
        int last = -1;
        for (int j = M - 1; j >= 0; j--) {
            rt[i * M + j] = last;
            if (g[i][j] != '.') last = id[i * M + j];
        }
        last = -1;
        for (int j = 0; j < M; j++) {
            lt[i * M + j] = last;
            if (g[i][j] != '.') last = id[i * M + j];
        }
    }
    for (int j = 0; j < M; j++) {
        int last = -1;
        for (int i = N - 1; i >= 0; i--) {
            dn[i * M + j] = last;
            if (g[i][j] != '.') last = id[i * M + j];
        }
        last = -1;
        for (int i = 0; i < N; i++) {
            up[i * M + j] = last;
            if (g[i][j] != '.') last = id[i * M + j];
        }
    }

    vector<vector<int>> adj(C);
    vector<int> indeg(C, 0);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            char c = g[i][j];
            if (c == '.') continue;
            int v = id[i * M + j], u = -1;
            if (c == 'E') u = rt[i * M + j];
            else if (c == 'W') u = lt[i * M + j];
            else if (c == 'S') u = dn[i * M + j];
            else u = up[i * M + j];
            if (u != -1) {
                adj[u].push_back(v);
                indeg[v]++;
            }
        }
    }

    queue<int> q;
    for (int i = 0; i < C; i++)
        if (indeg[i] == 0) q.push(i);

    vector<pair<int,int>> ans;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        ans.push_back(cars[u]);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }

    for (auto p : ans)
        printf("(%d,%d)\n", p.first, p.second);
    return 0;
}
// Time: O(N*M), Memory: O(N*M)
