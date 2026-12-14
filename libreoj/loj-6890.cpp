#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
        vector<vector<int>> g(n + 1);
        for (int i = 1; i < n; ++i) {
            int u, v;
            scanf("%d %d", &u, &v);
            g[u].push_back(v);
            g[v].push_back(u);
        }

        vector<int> par(n + 1, 0), order;
        order.reserve(n);
        vector<int> stk;
        stk.push_back(1);
        par[1] = -1;
        while (!stk.empty()) {
            int u = stk.back(); stk.pop_back();
            order.push_back(u);
            for (int v : g[u]) {
                if (v != par[u]) {
                    par[v] = u;
                    stk.push_back(v);
                }
            }
        }

        vector<ll> lo(n + 1, 0);
        vector<char> feas(n + 1, 1);
        bool ok = true;

        for (int idx = n - 1; idx >= 0; --idx) {
            int u = order[idx];
            vector<int> ch;
            for (int v : g[u]) if (v != par[u]) ch.push_back(v);

            if (ch.empty()) {
                lo[u] = 0;
                feas[u] = (a[u] == -1 || a[u] >= 0);
                continue;
            }

            ll mx = -1, cnt = 0;
            for (int c : ch) {
                ll m = (a[c] != -1 ? a[c] : lo[c]);
                if (m > mx) { mx = m; cnt = 1; }
                else if (m == mx) ++cnt;
            }
            lo[u] = mx + (cnt >= 2 ? 1 : 0);

            if (a[u] == -1) {
                feas[u] = true;
                for (int c : ch) if (!feas[c]) feas[u] = false;
            } else {
                ll v = a[u];
                bool good = false;
                // case 1: unique max equals v
                {
                    int nonBelow = 0;
                    bool bad = false;
                    for (int c : ch) {
                        bool canEqualV = (a[c] != -1 ? a[c] == v : lo[c] <= v);
                        bool canBelowV = (a[c] != -1 ? a[c] <= v - 1 : lo[c] <= v - 1);
                        if (!canBelowV) {
                            ++nonBelow;
                            if (!canEqualV) bad = true;
                        }
                    }
                    if (nonBelow == 1 && !bad) good = true;
                }
                // case 2: tied max equals v-1
                if (!good && v >= 1) {
                    bool allBelow = true;
                    int able = 0;
                    for (int c : ch) {
                        bool canBelow = (a[c] != -1 ? a[c] <= v - 1 : lo[c] <= v - 1);
                        bool equal = (a[c] != -1 ? a[c] == v - 1 : lo[c] <= v - 1);
                        if (!canBelow) allBelow = false;
                        if (equal) ++able;
                    }
                    if (allBelow && able >= 2) good = true;
                }
                feas[u] = good;
                for (int c : ch) if (!feas[c]) feas[u] = false;
            }
            if (!feas[u]) ok = false;
        }
        printf(ok ? "Reasonable\n" : "Unreasonable\n");
    }
    return 0;
}
// Time: O(n), Memory: O(n)
