#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        int girls = 2 * n;
        vector<int> a(n), b(n);
        vector<ll> c(n);
        vector<int> deg(girls + 1, 0);
        unordered_map<ll, ll> ew;
        ew.reserve(n * 2);
        for (int i = 0; i < n; i++) {
            scanf("%d %d %lld", &a[i], &b[i], &c[i]);
            deg[a[i]]++;
            deg[b[i]]++;
            ll key = (ll)min(a[i], b[i]) * (girls + 1) + max(a[i], b[i]);
            ew[key] = c[i];
        }
        vector<ll> star(girls + 1, 0);
        vector<vector<pair<int, ll> > > out(girls + 1);
        for (int i = 0; i < n; i++) {
            star[a[i]] += c[i];
            star[b[i]] += c[i];
            int u = a[i], v = b[i];
            if (deg[u] < deg[v] || (deg[u] == deg[v] && u < v)) {
                out[u].push_back(make_pair(v, c[i]));
            } else {
                out[v].push_back(make_pair(u, c[i]));
            }
        }
        ll ans = 0;
        for (int g = 1; g <= girls; g++) ans = max(ans, star[g]);
        vector<int> mark(girls + 1, 0);
        for (int u = 1; u <= girls; u++) {
            for (auto &pr : out[u]) mark[pr.first] = u;
            for (auto &pr : out[u]) {
                int v = pr.first;
                ll wuv = pr.second;
                for (auto &pr2 : out[v]) {
                    int w = pr2.first;
                    if (mark[w] == u) {
                        ll key = (ll)min(w, u) * (girls + 1) + max(w, u);
                        ll wuw = ew[key];
                        ans = max(ans, wuv + pr2.second + wuw);
                    }
                }
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(n sqrt n), Memory: O(n)
