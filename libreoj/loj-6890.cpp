#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<ll> val;
    vector<int> a, det, deg, order, stk;
    vector<vector<int> > g;
    while (T--) {
        int n;
        scanf("%d", &n);
        a.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
        g.assign(n + 1, vector<int>());
        for (int i = 1; i < n; ++i) {
            int u, v;
            scanf("%d %d", &u, &v);
            g[u].push_back(v);
        }
        val.assign(n + 1, 0);
        det.assign(n + 1, 0);
        order.clear();
        order.reserve(n);
        stk.clear();
        stk.push_back(1);
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            order.push_back(u);
            for (size_t k = 0; k < g[u].size(); ++k) stk.push_back(g[u][k]);
        }
        bool ok = true;
        for (int idx = (int)order.size() - 1; idx >= 0; --idx) {
            int u = order[idx];
            if (g[u].empty()) {
                if (a[u] == -1) { val[u] = 0; det[u] = 0; }
                else { val[u] = a[u]; det[u] = 1; }
                continue;
            }
            ll mx = -1;
            int cnt = 0;
            bool anyArb = false;
            for (size_t k = 0; k < g[u].size(); ++k) {
                int c = g[u][k];
                if (!det[c]) anyArb = true;
                if (val[c] > mx) { mx = val[c]; cnt = 1; }
                else if (val[c] == mx) ++cnt;
            }
            ll L = mx + (cnt >= 2 ? 1 : 0);
            if (a[u] == -1) {
                val[u] = L;
                det[u] = anyArb ? 0 : 1;
            } else {
                ll v = a[u];
                bool good = anyArb ? (v >= L) : (v == L);
                if (!good) ok = false;
                val[u] = v;
                det[u] = 1;
            }
        }
        printf("%s\n", ok ? "Reasonable" : "Unreasonable");
    }
    return 0;
}
