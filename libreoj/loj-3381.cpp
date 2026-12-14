#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    int m;
    cin >> m;
    vector<int> type(m + 1), P(m + 1);
    vector<ll> V(m + 1), mul(m + 1, 1);
    vector<vector<int>> ch(m + 1);
    for (int j = 1; j <= m; ++j) {
        cin >> type[j];
        if (type[j] == 1) {
            cin >> P[j] >> V[j];
        } else if (type[j] == 2) {
            cin >> V[j];
        } else {
            int c;
            cin >> c;
            ch[j].resize(c);
            for (int k = 0; k < c; ++k) cin >> ch[j][k];
        }
    }
    int Q;
    cin >> Q;
    vector<int> seq(Q);
    for (int i = 0; i < Q; ++i) cin >> seq[i];

    // virtual root 0 holds the top-level sequence as its children
    ch[0] = seq;
    type[0] = 3;

    int N = m + 1;
    vector<vector<int>> adj(N);
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; ++u)
        for (int v : ch[u]) {
            adj[u].push_back(v);
            indeg[v]++;
        }
    queue<int> q;
    for (int u = 0; u < N; ++u) if (indeg[u] == 0) q.push(u);
    vector<int> topo;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }

    // mul: children first (reverse topo)
    for (int idx = (int)topo.size() - 1; idx >= 0; --idx) {
        int u = topo[idx];
        if (type[u] == 2) mul[u] = V[u] % MOD;
        else if (type[u] == 3) {
            ll prod = 1;
            for (int v : ch[u]) prod = prod * mul[v] % MOD;
            mul[u] = prod;
        } else mul[u] = 1;
    }

    // coef: parent -> child (forward topo)
    vector<ll> coef(N, 0);
    coef[0] = 1;
    for (int u : topo) {
        if (type[u] != 3 || coef[u] == 0) continue;
        int c = ch[u].size();
        ll suf = 1;
        for (int k = c - 1; k >= 0; --k) {
            int v = ch[u][k];
            coef[v] = (coef[v] + coef[u] * suf) % MOD;
            suf = suf * mul[v] % MOD;
        }
    }

    vector<ll> res(n + 1);
    for (int i = 1; i <= n; ++i) res[i] = a[i] % MOD * mul[0] % MOD;
    for (int j = 1; j <= m; ++j)
        if (type[j] == 1)
            res[P[j]] = (res[P[j]] + coef[j] * (V[j] % MOD)) % MOD;

    for (int i = 1; i <= n; ++i)
        cout << res[i] << (i == n ? "\n" : " ");
    return 0;
}
// Time: O(n + m + sum C_j + Q), Memory: O(n + m + sum C_j)
