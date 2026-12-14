#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int N, Q;
vector<vector<int>> adj;
vector<int> par, sz, rootSize, rootTag;
vector<char> vis;

int dfs(int u, int p, int r) {
    vis[u] = 1;
    par[u] = p;
    rootTag[u] = r;
    sz[u] = 1;
    for (int v : adj[u]) {
        if (v == p) continue;
        sz[u] += dfs(v, u, r);
    }
    return sz[u];
}

int main() {
    scanf("%d %d", &N, &Q);
    adj.resize(N + 1);
    vector<char> op(Q);
    vector<int> ox(Q), oy(Q);
    for (int i = 0; i < Q; i++) {
        char buf[4];
        scanf("%s %d %d", buf, &ox[i], &oy[i]);
        op[i] = buf[0];
        if (op[i] == 'A') {
            adj[ox[i]].push_back(oy[i]);
            adj[oy[i]].push_back(ox[i]);
        }
    }
    par.assign(N + 1, 0);
    sz.assign(N + 1, 0);
    vis.assign(N + 1, 0);
    rootSize.assign(N + 1, 0);
    rootTag.assign(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        if (!vis[i]) {
            int tot = dfs(i, 0, i);
            rootSize[i] = tot;
        }
    }
    for (int i = 0; i < Q; i++) {
        if (op[i] == 'Q') {
            int x = ox[i], y = oy[i];
            int child = (par[x] == y) ? x : y;
            int r = rootTag[child];
            ll ans = (ll)sz[child] * (rootSize[r] - sz[child]);
            printf("%lld\n", ans);
        }
    }
    return 0;
}
// Time: O(N + Q alpha(N)), Memory: O(N)
