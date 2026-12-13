#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;

int N, W, M;
vector<vector<pair<int, int>>> adj;
vector<vector<vector<long long>>> dp;

void dfs(int u, int p) {
    dp[u][0][0] = 1;
    if (W >= 1) dp[u][1][1] = 1;
    for (auto& e : adj[u]) {
        int v = e.first, type = e.second;
        if (v == p) continue;
        dfs(v, u);
        vector<vector<long long>> nd(2, vector<long long>(W + 1, 0));
        for (int s = 0; s < 2; s++) {
            for (int k = 0; k <= W; k++) {
                if (!dp[u][s][k]) continue;
                for (int t = 0; t < 2; t++) {
                    if (type == 0 && s == 1 && t == 1) continue; // accuse: two wolves forbidden
                    if (type == 1 && s == 1 && t == 0) continue; // protect: wolf->citizen forbidden
                    for (int k2 = 0; k2 <= W - k; k2++) {
                        if (!dp[v][t][k2]) continue;
                        nd[s][k + k2] = (nd[s][k + k2] + dp[u][s][k] * dp[v][t][k2]) % MOD;
                    }
                }
            }
        }
        dp[u].swap(nd);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> W >> M;
    adj.assign(N + 1, {});
    dp.assign(N + 1, vector<vector<long long>>(2, vector<long long>(W + 1, 0)));
    for (int i = 0; i < M; i++) {
        char c; int a, b;
        cin >> c >> a >> b;
        int type = (c == 'D') ? 1 : 0;
        adj[a].push_back({b, type});
        adj[b].push_back({a, type});
    }
    vector<bool> vis(N + 1, false);
    vector<long long> ans(W + 1, 0);
    ans[0] = 1;
    for (int r = 1; r <= N; r++) {
        if (vis[r]) continue;
        dfs(r, 0);
        vector<long long> comp(W + 1, 0);
        for (int k = 0; k <= W; k++) comp[k] = (dp[r][0][k] + dp[r][1][k]) % MOD;
        vector<long long> nans(W + 1, 0);
        for (int k = 0; k <= W; k++) {
            if (!ans[k]) continue;
            for (int k2 = 0; k2 <= W - k; k2++) {
                nans[k + k2] = (nans[k + k2] + ans[k] * comp[k2]) % MOD;
            }
        }
        ans.swap(nans);
        stack<int> st; st.push(r); vis[r] = true;
        while (!st.empty()) {
            int u = st.top(); st.pop();
            for (auto& e : adj[u]) {
                if (!vis[e.first]) { vis[e.first] = true; st.push(e.first); }
            }
        }
    }
    cout << ans[W] << "\n";
    return 0;
}
// Time: O(N^2), Memory: O(NW)
