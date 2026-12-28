#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz, wt;
    DSU(int n) {
        parent.resize(n+1);
        sz.assign(n+1, 1);
        wt.assign(n+1, 0);
        for (int i = 1; i <= n; ++i) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return;
        if (sz[ra] < sz[rb]) swap(ra, rb);
        parent[rb] = ra;
        sz[ra] += sz[rb];
        wt[ra] += wt[rb];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, C;
    while (cin >> n >> C) {
        if (n == 0 && C == 0) break;
        vector<int> w(n+1);
        for (int i = 1; i <= n; ++i) cin >> w[i];
        DSU dsu(n);
        for (int i = 1; i <= n; ++i) dsu.wt[i] = w[i];
        for (int i = 1; i <= n; ++i) {
            int k; cin >> k;
            for (int j = 0; j < k; ++j) {
                int v; cin >> v;
                dsu.unite(i, v);
            }
        }
        vector<int> compW, compC;
        vector<bool> seen(n+1, false);
        for (int i = 1; i <= n; ++i) {
            int r = dsu.find(i);
            if (!seen[r]) {
                seen[r] = true;
                compW.push_back(dsu.wt[r]);
                compC.push_back(dsu.sz[r]);
            }
        }
        vector<int> dp(C+1, 0);
        for (int idx = 0; idx < (int)compW.size(); ++idx) {
            int cw = compW[idx], cc = compC[idx];
            if (cw > C) continue;
            for (int cap = C; cap >= cw; --cap) {
                dp[cap] = max(dp[cap], dp[cap-cw] + cc);
            }
        }
        int ans = 0;
        for (int cap = 0; cap <= C; ++cap) ans = max(ans, dp[cap]);
        cout << ans << "\n";
    }
    return 0;
}
