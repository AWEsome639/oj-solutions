#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n, m, LOG;
vector<vector<pair<int,ll>>> g;
vector<int> dep, tin, tout;
vector<vector<int>> up;
vector<vector<ll>> mn;
int timer = 0;

void dfs(int root) {
    dep.assign(n + 1, 0);
    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    up.assign(LOG, vector<int>(n + 1, root));
    mn.assign(LOG, vector<ll>(n + 1, LLONG_MAX));
    vector<int> st, iter(n + 1, 0);
    st.push_back(root);
    tin[root] = ++timer;
    while (!st.empty()) {
        int u = st.back();
        if (iter[u] < (int)g[u].size()) {
            auto e = g[u][iter[u]++];
            int v = e.first; ll w = e.second;
            if (v == up[0][u]) continue;
            up[0][v] = u;
            mn[0][v] = w;
            dep[v] = dep[u] + 1;
            tin[v] = ++timer;
            st.push_back(v);
        } else {
            tout[u] = ++timer;
            st.pop_back();
        }
    }
    for (int j = 1; j < LOG; j++)
        for (int u = 1; u <= n; u++) {
            up[j][u] = up[j-1][up[j-1][u]];
            mn[j][u] = min(mn[j-1][u], mn[j-1][up[j-1][u]]);
        }
}

bool isAnc(int a, int b) { return tin[a] <= tin[b] && tout[a] >= tout[b]; }

int lca(int a, int b) {
    if (isAnc(a, b)) return a;
    if (isAnc(b, a)) return b;
    for (int j = LOG - 1; j >= 0; j--)
        if (!isAnc(up[j][a], b)) a = up[j][a];
    return up[0][a];
}

ll pathMin(int a, int b) {
    ll res = LLONG_MAX;
    int d = dep[b] - dep[a];
    for (int j = 0; j < LOG; j++)
        if (d >> j & 1) { res = min(res, mn[j][b]); b = up[j][b]; }
    return res;
}

vector<int> mark;
int stamp = 0;

int main() {
    scanf("%d", &n);
    g.resize(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v; ll w; scanf("%d %d %lld", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    LOG = 1; while ((1 << LOG) <= n) LOG++;
    dfs(1);
    mark.assign(n + 1, 0);

    scanf("%d", &m);
    while (m--) {
        int k; scanf("%d", &k);
        vector<int> H(k);
        for (int i = 0; i < k; i++) scanf("%d", &H[i]);
        stamp++;
        for (int x : H) mark[x] = stamp;

        vector<int> S = H;
        sort(S.begin(), S.end(), [&](int x, int y){ return tin[x] < tin[y]; });
        int sz = S.size();
        for (int i = 0; i + 1 < sz; i++) S.push_back(lca(S[i], S[i+1]));
        sort(S.begin(), S.end(), [&](int x, int y){ return tin[x] < tin[y]; });
        S.erase(unique(S.begin(), S.end()), S.end());

        unordered_map<int, vector<pair<int,ll>>> vg;
        vector<int> st;
        st.push_back(S[0]);
        for (int i = 1; i < (int)S.size(); i++) {
            int x = S[i];
            while (!isAnc(st.back(), x)) st.pop_back();
            ll w = pathMin(st.back(), x);
            vg[st.back()].push_back({x, w});
            st.push_back(x);
        }

        function<ll(int,ll)> solve = [&](int u, ll wUp) -> ll {
            ll sum = 0;
            auto it = vg.find(u);
            if (it != vg.end())
                for (auto &e : it->second) sum += solve(e.first, e.second);
            if (mark[u] == stamp) return wUp;
            return min(wUp, sum);
        };
        ll ans = solve(S[0], LLONG_MAX);
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O((n+sum k) log n), Memory: O(n log n)
