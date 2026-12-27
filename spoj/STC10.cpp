#include <bits/stdc++.h>
// STC10 - Blockade
// Iterative Tarjan DFS for articulation point contributions

using namespace std;

const int MAXN = 100005;

int N, M;
vector<int> adj[MAXN];

int dfn[MAXN], low[MAXN], sz[MAXN], parent[MAXN];
long long sepSum[MAXN], contrib[MAXN];
int timer = 0;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> N >> M;
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Iterative DFS stack: (node, next_adj_idx)
    vector<pair<int, int>> stk;
    vector<int> order; // postorder for processing

    fill(dfn, dfn + N, 0);
    fill(low, low + N, 0);
    fill(sz, sz + N, 0);
    fill(parent, parent + N, -1);
    fill(sepSum, sepSum + N, 0);
    fill(contrib, contrib + N, 0);

    timer = 0;
    for (int root = 0; root < N; ++root) {
        if (dfn[root]) continue;
        stk.emplace_back(root, 0);
        parent[root] = -1;
        while (!stk.empty()) {
            int v = stk.back().first;
            int &i = stk.back().second;
            if (!dfn[v]) {
                dfn[v] = low[v] = ++timer;
                sz[v] = 1;
            }
            if (i < (int)adj[v].size()) {
                int u = adj[v][i++];
                if (!dfn[u]) {
                    parent[u] = v;
                    stk.emplace_back(u, 0);
                } else if (u != parent[v]) {
                    // Back edge
                    low[v] = min(low[v], dfn[u]);
                }
            } else {
                // Postorder processing
                if (parent[v] != -1) {
                    int p = parent[v];
                    low[p] = min(low[p], low[v]);
                    sz[p] += sz[v];
                    if (low[v] >= dfn[p]) {
                        sepSum[p] += sz[v];
                        contrib[p] += 1LL * sz[v] * (N - 1 - sz[v]);
                    }
                }
                order.push_back(v);
                stk.pop_back();
            }
        }
    }

    // For each node, compute answer
    for (int v = 0; v < N; ++v) {
        long long ans = 2LL * (N - 1);
        long long rem = (N - 1) - sepSum[v];
        ans += contrib[v] + rem * (N - 1 - rem);
        cout << ans << '\n';
    }

    return 0;
}
