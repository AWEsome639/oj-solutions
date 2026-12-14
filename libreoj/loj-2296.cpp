#include <bits/stdc++.h>
using namespace std;

const long long INF = (long long)4e18;

int N, M, K;
vector<vector<pair<int,int>>> g;
vector<int> sz;
vector<vector<long long>> dpBig, dpSmall;

void dfs(int u, int fa) {
    sz[u] = 1;
    for (int j = 0; j <= N; j++) { dpBig[u][j] = INF; dpSmall[u][j] = INF; }
    dpSmall[u][0] = 0;
    dpBig[u][1] = 0;
    for (size_t e = 0; e < g[u].size(); e++) {
        int v = g[u][e].first, w = g[u][e].second;
        if (v == fa) continue;
        dfs(v, u);
        vector<long long> nb(N+1, INF), ns(N+1, INF);
        for (int j1 = 0; j1 <= sz[u]; j1++) {
            for (int j2 = 0; j2 <= sz[v]; j2++) {
                int jj = j1 + j2;
                // u big, v big
                if (dpBig[u][j1] < INF && dpBig[v][j2] < INF)
                    nb[jj] = min(nb[jj], dpBig[u][j1] + dpBig[v][j2] + w);
                // u big, v small
                if (dpBig[u][j1] < INF && dpSmall[v][j2] < INF)
                    nb[jj] = min(nb[jj], dpBig[u][j1] + dpSmall[v][j2]);
                // u small, v big
                if (dpSmall[u][j1] < INF && dpBig[v][j2] < INF)
                    ns[jj] = min(ns[jj], dpSmall[u][j1] + dpBig[v][j2]);
                // u small, v small
                if (dpSmall[u][j1] < INF && dpSmall[v][j2] < INF) {
                    long long add = (M == 2 ? w : 0);
                    ns[jj] = min(ns[jj], dpSmall[u][j1] + dpSmall[v][j2] + add);
                }
            }
        }
        sz[u] += sz[v];
        dpBig[u] = nb;
        dpSmall[u] = ns;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M >> K;
    g.assign(N+1, vector<pair<int,int>>());
    sz.assign(N+1, 0);
    dpBig.assign(N+1, vector<long long>(N+1, INF));
    dpSmall.assign(N+1, vector<long long>(N+1, INF));
    for (int i = 1; i < N; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        g[a].push_back(make_pair(b, c));
        g[b].push_back(make_pair(a, c));
    }
    if (K > N || N - K < M - 1) {
        cout << -1 << "\n";
        return 0;
    }
    dfs(1, 0);
    long long ans = dpBig[1][K];
    if (ans >= INF) cout << -1 << "\n";
    else cout << ans << "\n";
    return 0;
}
