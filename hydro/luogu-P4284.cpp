#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    double p;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<Edge>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b, p;
        cin >> a >> b >> p;
        double w = p / 100.0;
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    }

    vector<double> selfNot(n + 1), f(n + 1), g(n + 1);
    for (int i = 1; i <= n; ++i) {
        int q;
        cin >> q;
        selfNot[i] = 1.0 - q / 100.0;
    }

    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    parent[1] = -1;
    order.push_back(1);

    for (size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        for (const Edge &e : adj[u]) {
            if (e.to == parent[u]) continue;
            parent[e.to] = u;
            order.push_back(e.to);
        }
    }

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        double val = selfNot[u];

        for (const Edge &e : adj[u]) {
            int v = e.to;
            if (parent[v] == u) {
                val *= 1.0 - e.p * (1.0 - f[v]);
            }
        }

        f[u] = val;
    }

    vector<double> pref(n + 2), suff(n + 2);
    g[1] = 1.0;

    for (int oi = 0; oi < n; ++oi) {
        int u = order[oi];
        double base = selfNot[u] * g[u];

        int k = 0;
        pref[0] = 1.0;
        for (const Edge &e : adj[u]) {
            int v = e.to;
            if (parent[v] == u) {
                double c = 1.0 - e.p * (1.0 - f[v]);
                pref[k + 1] = pref[k] * c;
                ++k;
            }
        }

        suff[k] = 1.0;
        int idx = k;
        for (int j = (int)adj[u].size() - 1; j >= 0; --j) {
            int v = adj[u][j].to;
            if (parent[v] == u) {
                double c = 1.0 - adj[u][j].p * (1.0 - f[v]);
                suff[idx - 1] = suff[idx] * c;
                --idx;
            }
        }

        idx = 0;
        for (const Edge &e : adj[u]) {
            int v = e.to;
            if (parent[v] == u) {
                double prodOthers = pref[idx] * suff[idx + 1];
                double notFromU = base * prodOthers;

                if (notFromU < 0.0) notFromU = 0.0;
                if (notFromU > 1.0) notFromU = 1.0;

                double nv = 1.0 - e.p * (1.0 - notFromU);
                if (nv < 0.0) nv = 0.0;
                if (nv > 1.0) nv = 1.0;

                g[v] = nv;
                ++idx;
            }
        }
    }

    double ans = 0.0;
    for (int i = 1; i <= n; ++i) {
        ans += 1.0 - f[i] * g[i];
    }

    cout << fixed << setprecision(6) << ans + 1e-9 << '\n';
    return 0;
}
