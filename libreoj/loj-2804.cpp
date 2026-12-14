#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> f(n + 1);
    vector<int> indeg(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cin >> f[i];
        indeg[f[i]]++;
    }
    vector<ll> dp0(n + 1, 0), dp1(n + 1, 1);
    queue<int> q;
    for (int i = 1; i <= n; ++i) if (indeg[i] == 0) q.push(i);
    vector<char> onCycle(n + 1, 1);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        onCycle[u] = 0;
        int p = f[u];
        dp0[p] += max(dp0[u], dp1[u]);
        dp1[p] += dp0[u];
        if (--indeg[p] == 0) q.push(p);
    }
    ll ans = 0;
    for (int s = 1; s <= n; ++s) {
        if (!onCycle[s]) continue;
        vector<int> cyc;
        int u = s;
        while (onCycle[u]) {
            onCycle[u] = 0;
            cyc.push_back(u);
            u = f[u];
        }
        int L = (int)cyc.size();
        if (L == 1) {
            ans += max(dp0[cyc[0]], dp1[cyc[0]]);
            continue;
        }
        ll g0 = dp0[cyc[0]], g1 = LLONG_MIN / 4;
        for (int i = 1; i < L; ++i) {
            ll n0 = max(g0, g1) + dp0[cyc[i]];
            ll n1 = g0 + dp1[cyc[i]];
            g0 = n0; g1 = n1;
        }
        ll best = max(g0, g1);
        g0 = LLONG_MIN / 4; g1 = dp1[cyc[0]];
        for (int i = 1; i < L; ++i) {
            ll n0 = max(g0, g1) + dp0[cyc[i]];
            ll n1 = g0 + dp1[cyc[i]];
            g0 = n0; g1 = n1;
        }
        best = max(best, g0);
        ans += best;
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(N), Memory: O(N)
