#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n, x, y;
    scanf("%d %d %d", &n, &x, &y);
    static char s[800005];
    scanf("%s", s + 1);
    vector<ll> w(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%lld", &w[i]);

    vector<vector<int>> ch(n + 1);
    vector<int> stk;
    int T = 0;
    for (int i = 1; i <= 2 * n; ++i) {
        if (s[i] == '(') {
            ++T;
            if (!stk.empty()) ch[stk.back()].push_back(T);
            else ch[0].push_back(T);
            stk.push_back(T);
        } else {
            stk.pop_back();
        }
    }

    vector<ll> dp(n + 1, 0);
    // iterative postorder
    vector<int> order;
    vector<int> iter(n + 1, 0);
    stk.clear();
    stk.push_back(0);
    while (!stk.empty()) {
        int u = stk.back();
        if (iter[u] < (int)ch[u].size()) {
            int v = ch[u][iter[u]++];
            stk.push_back(v);
        } else {
            order.push_back(u);
            stk.pop_back();
        }
    }

    for (int u : order) {
        int c = (int)ch[u].size();
        ll internal = 0, sumW = 0;
        for (int v : ch[u]) {
            internal += dp[v];
            sumW += w[v];
        }
        ll best = 0;
        if (c >= 2) {
            best = LLONG_MAX;
            for (int h : ch[u]) {
                ll cost = (ll)(c - 1) * x * w[h] + (ll)y * (sumW - w[h]);
                if (cost < best) best = cost;
            }
        }
        dp[u] = internal + best;
    }

    printf("%lld\n", dp[0]);
    return 0;
}
// Time: O(n), Memory: O(n)
