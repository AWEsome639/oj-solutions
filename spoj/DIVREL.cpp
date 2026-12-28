#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    // Deduplicate
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    int m = (int)a.size();

    // Build bipartite graph: left 0..m-1, right 0..m-1
    vector<vector<int>> adj(m);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < m; ++j) {
            if (i != j && a[j] % a[i] == 0) {
                adj[i].push_back(j);
            }
        }
    }

    // Kuhn matching
    vector<int> matchL(m, -1), matchR(m, -1);
    vector<int> visited;

    function<bool(int)> dfs = [&](int u) -> bool {
        for (int v : adj[u]) {
            if (visited[v]) continue;
            visited[v] = 1;
            if (matchR[v] == -1 || dfs(matchR[v])) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        return false;
    };

    for (int u = 0; u < m; ++u) {
        visited.assign(m, 0);
        dfs(u);
    }

    // Find alternating reachable sets
    vector<bool> visL(m, false), visR(m, false);
    queue<int> q;
    for (int u = 0; u < m; ++u) {
        if (matchL[u] == -1) {
            visL[u] = true;
            q.push(u);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (matchL[u] == v) continue; // skip matching edge
            if (!visR[v]) {
                visR[v] = true;
                int u2 = matchR[v];
                if (u2 != -1 && !visL[u2]) {
                    visL[u2] = true;
                    q.push(u2);
                }
            }
        }
    }

    // Max antichain: visL[i] && !visR[i]
    vector<int> ans;
    for (int i = 0; i < m; ++i) {
        if (visL[i] && !visR[i]) {
            ans.push_back(a[i]);
        }
    }

    cout << (int)ans.size() << "\n";
    for (size_t i = 0; i < ans.size(); ++i) {
        if (i) cout << " ";
        cout << ans[i];
    }
    cout << "\n";

    return 0;
}
