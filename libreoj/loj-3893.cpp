#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-7;
int n, m;
vector<vector<pair<double,int>>> adj;
vector<int> signv;
vector<double> cc;
vector<bool> vis;
vector<double> radius;
bool ok = true;

void dfs(int u, int su, double cu, vector<int> &comp, vector<double> &fixedX) {
    vis[u] = true;
    signv[u] = su;
    cc[u] = cu;
    comp.push_back(u);
    for (auto &e : adj[u]) {
        int v = e.second;
        double d = e.first;
        if (!vis[v]) {
            dfs(v, -su, d - cu, comp, fixedX);
        } else {
            int sv = signv[v];
            double cv = cc[v];
            if (su + sv == 0) {
                if (fabs(cu + cv - d) > EPS) ok = false;
            } else {
                double x = (d - cu - cv) / (su + sv);
                fixedX.push_back(x);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<double> x(n+1), y(n+1);
    for (int i = 1; i <= n; i++) cin >> x[i] >> y[i];
    adj.assign(n+1, {});
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        double d = hypot(x[a]-x[b], y[a]-y[b]);
        adj[a].push_back({d, b});
        adj[b].push_back({d, a});
    }
    signv.assign(n+1, 0);
    cc.assign(n+1, 0);
    vis.assign(n+1, false);
    radius.assign(n+1, 0);

    for (int i = 1; i <= n && ok; i++) {
        if (vis[i]) continue;
        vector<int> comp;
        vector<double> fixedX;
        dfs(i, 1, 0.0, comp, fixedX);
        if (!ok) break;
        double fx = -1e18;
        for (double v : fixedX) {
            if (fx < -1e17) fx = v;
            else if (fabs(fx - v) > EPS) ok = false;
        }
        if (!ok) break;
        double xval;
        if (fx > -1e17) {
            xval = fx;
            for (int u : comp) {
                double r = signv[u] * xval + cc[u];
                if (r < -EPS) { ok = false; break; }
            }
            if (!ok) break;
        } else {
            double A = comp.size();
            double S = 0;
            double L = 0.0, U = 1e18;
            for (int u : comp) {
                S += signv[u] * cc[u];
                if (signv[u] == 1) L = max(L, -cc[u]);
                else U = min(U, cc[u]);
            }
            if (L > U + EPS) { ok = false; break; }
            double xstar = -S / A;
            xval = max(L, min(U, xstar));
        }
        for (int u : comp) {
            double r = signv[u] * xval + cc[u];
            if (r < 0) r = 0;
            radius[u] = r;
        }
    }

    if (!ok) {
        cout << "NE\n";
        return 0;
    }
    cout << "DA\n";
    cout << fixed << setprecision(6);
    for (int i = 1; i <= n; i++) cout << radius[i] << "\n";
    return 0;
}
// Time: O(n+m), Memory: O(n+m)
