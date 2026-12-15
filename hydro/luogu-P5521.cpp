#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<int>> children(n + 1);
    for (int i = 2; i <= n; ++i) {
        int p;
        cin >> p;
        children[p].push_back(i);
    }

    vector<long long> w(n + 1), dp(n + 1);
    for (int i = 1; i <= n; ++i) cin >> w[i];

    // Parents always have smaller indices than their children,
    // so processing in decreasing order is a bottom-up traversal.
    for (int u = n; u >= 1; --u) {
        auto &ch = children[u];

        // If child a is processed before child b, the extra peak caused
        // by a before b is dp[a] - w[a]. Sorting by this value descending
        // gives the optimal order.
        sort(ch.begin(), ch.end(), [&](int a, int b) {
            long long da = dp[a] - w[a];
            long long db = dp[b] - w[b];
            if (da != db) return da > db;
            return a < b;
        });

        long long sum = 0;   // flowers already kept in processed children
        long long need = 0;  // required total flowers

        for (int v : ch) {
            need = max(need, sum + dp[v]);
            sum += w[v];
        }

        // Finally place w[u] flowers at u while all children keep theirs.
        need = max(need, sum + w[u]);
        dp[u] = need;
    }

    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << dp[i];
    }
    cout << '\n';

    return 0;
}
