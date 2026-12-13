#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; long long m;
    cin >> n >> m;
    vector<int> par(n + 1);
    vector<vector<int>> g(n + 1);
    for (int i = 2; i <= n; ++i) {
        cin >> par[i];
        g[i].push_back(par[i]);
        g[par[i]].push_back(i);
    }
    vector<int> depth(n + 1, 0);
    for (int i = 2; i <= n; ++i) depth[i] = depth[par[i]] + 1;
    int h = 0;
    for (int i = 1; i <= n; ++i) h = max(h, depth[i]);

    // two BFS for diameter
    vector<int> dist(n + 1, -1);
    queue<int> q;
    auto bfs = [&](int s) -> pair<int, int> {
        fill(dist.begin(), dist.end(), -1);
        while (!q.empty()) q.pop();
        dist[s] = 0; q.push(s);
        int far = s;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                    if (dist[v] > dist[far]) far = v;
                }
            }
        }
        return make_pair(far, dist[far]);
    };
    pair<int,int> r1 = bfs(1);
    pair<int,int> r2 = bfs(r1.first);
    long long D = r2.second;
    long long ans = D + 2LL * (m - 1) * (h + 1) + 1;
    cout << ans << '\n';
    return 0;
}
// Time: O(n), Memory: O(n)
