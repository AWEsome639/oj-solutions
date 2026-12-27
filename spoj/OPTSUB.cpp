#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> X(N), Y(N), C(N);
        for (int i = 0; i < N; ++i) {
            cin >> X[i] >> Y[i] >> C[i];
        }

        vector<vector<int>> adj(N);
        for (int i = 0; i < N; ++i) {
            for (int j = i + 1; j < N; ++j) {
                if (abs(X[i] - X[j]) + abs(Y[i] - Y[j]) == 1) {
                    adj[i].push_back(j);
                    adj[j].push_back(i);
                }
            }
        }

        vector<int> parent(N, -1);
        vector<int> order;
        order.reserve(N);
        vector<int> stk;
        stk.push_back(0);
        parent[0] = 0;
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            order.push_back(u);
            for (int v : adj[u]) {
                if (parent[v] == -1) {
                    parent[v] = u;
                    stk.push_back(v);
                }
            }
        }

        vector<int> dp(N, 0);
        for (int idx = N - 1; idx >= 0; --idx) {
            int u = order[idx];
            int sum = C[u];
            for (int v : adj[u]) {
                if (parent[v] == u) {
                    if (dp[v] > 0) sum += dp[v];
                }
            }
            dp[u] = sum;
        }

        int ans = dp[0];
        for (int i = 1; i < N; ++i) ans = max(ans, dp[i]);
        cout << ans << "\n";
    }

    return 0;
}
