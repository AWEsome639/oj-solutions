#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n;
ll r;
vector<ll> X, Y;
map<pair<ll, ll>, vector<int>> grid;

int main() {
    scanf("%d %lld", &n, &r);
    X.resize(n); Y.resize(n);
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &X[i], &Y[i]);
        grid[{X[i] / r, Y[i] / r}].push_back(i);
    }
    ll r2 = r * r;
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) {
        ll cx = X[i] / r, cy = Y[i] / r;
        for (ll dx = -1; dx <= 1; dx++) {
            for (ll dy = -1; dy <= 1; dy++) {
                auto it = grid.find({cx + dx, cy + dy});
                if (it == grid.end()) continue;
                for (size_t t = 0; t < it->second.size(); t++) {
                    int j = it->second[t];
                    if (j <= i) continue;
                    ll ex = X[i] - X[j], ey = Y[i] - Y[j];
                    if (ex * ex + ey * ey <= r2) {
                        adj[i].push_back(j);
                        adj[j].push_back(i);
                    }
                }
            }
        }
    }

    vector<int> color(n, -1);
    vector<char> ans(n, '0');
    for (int s = 0; s < n; s++) {
        if (color[s] != -1) continue;
        queue<int> q;
        vector<int> comp;
        q.push(s);
        color[s] = 0;
        bool conflict = false;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            comp.push_back(u);
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    q.push(v);
                } else if (color[v] == color[u]) {
                    conflict = true;
                }
            }
        }
        if (conflict) {
            for (size_t i = 0; i < comp.size(); i++) ans[comp[i]] = '1';
        }
    }
    string res;
    for (int i = 0; i < n; i++) res += ans[i];
    printf("%s\n", res.c_str());
    return 0;
}
// Time: O(n log n + E), Memory: O(n + E)
