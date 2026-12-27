#include <bits/stdc++.h>
using namespace std;

const long long NEG = -4e18;

vector<vector<pair<int,int>>> adj;
vector<int> price;
vector<int> subcnt;
vector<vector<long long>> dp;

int firstUser;

void dfs(int u) {
    if (u >= firstUser) {
        // leaf user
        subcnt[u] = 1;
        dp[u].assign(2, NEG);
        dp[u][0] = 0;
        dp[u][1] = price[u - firstUser];
        return;
    }
    // transmitter
    dp[u].assign(1, 0);
    subcnt[u] = 0;
    for (auto &e : adj[u]) {
        int v = e.first;
        int c = e.second;
        dfs(v);
        int szu = subcnt[u];
        int szv = subcnt[v];
        vector<long long> ndp(szu + szv + 1, NEG);
        for (int k = 0; k <= szu; ++k) {
            if (dp[u][k] == NEG) continue;
            for (int j = 0; j <= szv; ++j) {
                if (dp[v][j] == NEG) continue;
                long long add = dp[v][j] - (j > 0 ? c : 0);
                ndp[k + j] = max(ndp[k + j], dp[u][k] + add);
            }
        }
        dp[u] = move(ndp);
        subcnt[u] += szv;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    adj.assign(N + 1, {});
    price.assign(M, 0);

    int trans = N - M;
    for (int i = 1; i <= trans; ++i) {
        int K;
        cin >> K;
        for (int j = 0; j < K; ++j) {
            int a, c;
            cin >> a >> c;
            adj[i].push_back({a, c});
        }
    }

    for (int i = 0; i < M; ++i) cin >> price[i];

    subcnt.assign(N + 1, 0);
    dp.assign(N + 1, {});

    firstUser = (int)adj.size() - (int)price.size();
    dfs(1);

    int ans = 0;
    for (int k = 0; k <= M; ++k) {
        if (dp[1][k] >= 0) ans = k;
    }
    cout << ans << "\n";

    return 0;
}
