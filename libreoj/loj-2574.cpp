#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<long long> val;
vector<vector<int>> adj;

// min number of chains to cover nodes with v < T; returns true if <= n+1
bool feasible(long long T) {
    vector<int> S(m, 0);
    int sz = 0;
    for (int i = 0; i < m; ++i) if (val[i] < T) { S[i] = 1; ++sz; }
    if (sz <= n + 1) return true;
    vector<int> match(m, -1);
    vector<int> vis(m, 0);
    function<bool(int)> dfs = [&](int u) -> bool {
        for (int v : adj[u]) {
            if (!S[v] || vis[v]) continue;
            vis[v] = 1;
            if (match[v] == -1 || dfs(match[v])) {
                match[v] = u;
                return true;
            }
        }
        return false;
    };
    int mat = 0;
    for (int i = 0; i < m; ++i) {
        if (!S[i]) continue;
        fill(vis.begin(), vis.end(), 0);
        if (dfs(i)) ++mat;
    }
    return sz - mat <= n + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    val.assign(m, 0);
    adj.assign(m, {});
    vector<long long> uniq;
    for (int i = 0; i < m; ++i) {
        int k;
        cin >> val[i] >> k;
        uniq.push_back(val[i]);
        for (int j = 0; j < k; ++j) {
            int x; cin >> x; --x;
            adj[i].push_back(x);
        }
    }
    sort(uniq.begin(), uniq.end());
    uniq.erase(unique(uniq.begin(), uniq.end()), uniq.end());

    // AK: cover every node with n+1 chains
    bool ak = true;
    {
        vector<int> S(m, 1);
        vector<int> match(m, -1);
        vector<int> vis(m, 0);
        function<bool(int)> dfs = [&](int u) -> bool {
            for (int v : adj[u]) {
                if (vis[v]) continue;
                vis[v] = 1;
                if (match[v] == -1 || dfs(match[v])) {
                    match[v] = u;
                    return true;
                }
            }
            return false;
        };
        int mat = 0;
        for (int i = 0; i < m; ++i) {
            fill(vis.begin(), vis.end(), 0);
            if (dfs(i)) ++mat;
        }
        if (m - mat > n + 1) ak = false;
    }
    if (ak) { cout << "AK\n"; return 0; }

    // largest T such that all nodes with v < T are coverable
    int lo = 0, hi = (int)uniq.size() - 1;
    // feasible(uniq[0]) covers empty set, always true
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (feasible(uniq[mid])) lo = mid;
        else hi = mid - 1;
    }
    cout << uniq[lo] << "\n";
    return 0;
}
// Time: O(m^2 E log m), Memory: O(m + E)
