#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 300005;
const int LOG = 20;

int n, m;
vector<pair<int, ll>> g[MAXN];
int up[LOG][MAXN];
ll dep[MAXN];
vector<int> ch[MAXN];
vector<int> armies;

vector<char> occ, cov;
vector<int> order;

void build() {
    queue<int> q;
    q.push(1);
    dep[1] = 0;
    up[0][1] = 0;
    vector<char> vis(n + 1, 0);
    vis[1] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (auto e : g[u]) {
            int v = e.first; ll w = e.second;
            if (!vis[v]) {
                vis[v] = 1;
                dep[v] = dep[u] + w;
                up[0][v] = u;
                ch[u].push_back(v);
                q.push(v);
            }
        }
    }
    for (int k = 1; k < LOG; k++)
        for (int i = 1; i <= n; i++)
            up[k][i] = up[k - 1][up[k - 1][i]];
}

bool check(ll T) {
    fill(occ.begin(), occ.end(), 0);
    fill(cov.begin(), cov.end(), 0);
    vector<ll> R;
    for (int u : armies) {
        ll rem = T;
        int v = u;
        for (int k = LOG - 1; k >= 0; k--) {
            int a = up[k][v];
            if (a != 0 && dep[v] - dep[a] <= rem) {
                rem -= dep[v] - dep[a];
                v = a;
            }
        }
        if (v == 1) R.push_back(rem);
        else occ[v] = 1;
    }
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int u = order[idx];
        if (occ[u]) { cov[u] = 1; continue; }
        if (ch[u].empty()) { cov[u] = 0; continue; }
        bool all = 1;
        for (int v : ch[u]) if (!cov[v]) { all = 0; break; }
        cov[u] = all;
    }
    vector<ll> D;
    for (int v : ch[1]) if (!cov[v]) D.push_back(dep[v]);
    multiset<ll> s(R.begin(), R.end());
    for (int i = (int)D.size() - 1; i >= 0; i--) {
        auto it = s.lower_bound(D[i]);
        if (it == s.end()) return false;
        s.erase(it);
    }
    return true;
}

int main() {
    scanf("%d", &n);
    ll hi = 0;
    for (int i = 1; i < n; i++) {
        int u, v; ll w;
        scanf("%d %d %lld", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
        hi += w;
    }
    scanf("%d", &m);
    for (int i = 0; i < m; i++) {
        int x; scanf("%d", &x);
        armies.push_back(x);
    }
    occ.assign(n + 1, 0);
    cov.assign(n + 1, 0);
    build();
    ll lo = 0;
    while (lo < hi) {
        ll mid = (lo + hi) / 2;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }
    if (!check(lo)) printf("-1\n");
    else printf("%lld\n", lo);
    return 0;
}
// Time: O((n+m) log n log W), Memory: O(n log n)
