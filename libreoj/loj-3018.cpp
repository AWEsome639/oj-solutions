#include <bits/stdc++.h>
using namespace std;

const int NEG = -1e9;
int V, N;
vector<vector<int>> g;
vector<vector<int>> ret, deep;

void dfs(int u, int p) {
    for (int i = 0; i <= N; ++i) { ret[u][i] = NEG; deep[u][i] = NEG; }
    ret[u][0] = deep[u][0] = 1;
    for (int v : g[u]) {
        if (v == p) continue;
        dfs(v, u);
        vector<int> nret = ret[u], ndeep = deep[u];
        for (int i = 0; i <= N; ++i) {
            for (int j = 0; j <= N; ++j) {
                int t2 = i + j + 2;
                if (t2 <= N) {
                    if (ret[u][i] != NEG && ret[v][j] != NEG)
                        nret[t2] = max(nret[t2], ret[u][i] + ret[v][j]);
                    if (deep[u][i] != NEG && ret[v][j] != NEG)
                        ndeep[t2] = max(ndeep[t2], deep[u][i] + ret[v][j]);
                }
                int t1 = i + j + 1;
                if (t1 <= N) {
                    if (ret[u][i] != NEG && deep[v][j] != NEG)
                        ndeep[t1] = max(ndeep[t1], ret[u][i] + deep[v][j]);
                }
            }
        }
        ret[u] = nret;
        deep[u] = ndeep;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> V >> N;
    g.assign(V, {});
    for (int i = 0; i < V - 1; ++i) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    ret.assign(V, vector<int>(N + 1, NEG));
    deep.assign(V, vector<int>(N + 1, NEG));
    dfs(0, -1);
    int ans = 1;
    for (int t = 0; t <= N; ++t) ans = max(ans, deep[0][t]);
    cout << ans << '\n';
    return 0;
}
// Time: O(V * N^2), Memory: O(V * N)
