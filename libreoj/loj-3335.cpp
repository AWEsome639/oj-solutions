#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<vector<pair<int,int>>> adj;
int sgn[100005];
double con[100005];
bool vis[100005];
vector<int> comp;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M;
    adj.assign(N + 1, {});
    for (int i = 0; i < M; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }
    vector<double> ans(N + 1, 0.0);
    bool ok = true;
    for (int root = 1; root <= N && ok; root++) {
        if (vis[root]) continue;
        comp.clear();
        queue<int> q;
        q.push(root);
        vis[root] = true;
        sgn[root] = 1;
        con[root] = 0.0;
        comp.push_back(root);
        bool bound = false;
        double boundT = 0.0;
        while (!q.empty() && ok) {
            int u = q.front(); q.pop();
            for (auto &e : adj[u]) {
                int v = e.first, c = e.second;
                if (!vis[v]) {
                    vis[v] = true;
                    sgn[v] = -sgn[u];
                    con[v] = c - con[u];
                    comp.push_back(v);
                    q.push(v);
                } else {
                    double rhs = c - con[u] - con[v];
                    int coeff = sgn[u] + sgn[v];
                    if (coeff == 0) {
                        if (fabs(rhs) > 1e-9) ok = false;
                    } else {
                        double t = rhs / coeff;
                        if (!bound) { bound = true; boundT = t; }
                        else if (fabs(t - boundT) > 1e-9) ok = false;
                    }
                }
            }
        }
        if (!ok) break;
        double t;
        if (bound) {
            t = boundT;
        } else {
            vector<double> targets;
            for (int u : comp) {
                if (sgn[u] == 1) targets.push_back(-con[u]);
                else targets.push_back(con[u]);
            }
            sort(targets.begin(), targets.end());
            t = targets[targets.size() / 2];
        }
        for (int u : comp) ans[u] = sgn[u] * t + con[u];
    }
    if (!ok) {
        cout << "NO\n";
        return 0;
    }
    cout << "YES\n";
    cout << fixed << setprecision(10);
    for (int i = 1; i <= N; i++) {
        cout << ans[i] << (i == N ? "\n" : " ");
    }
    return 0;
}
// Time: O((N+M) log N), Memory: O(N+M)
