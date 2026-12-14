#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<pair<int,long long>>> g;
vector<long long> val;

void dfs(int u, int p, long long x) {
    val[u] = x;
    for (auto &e : g[u]) {
        if (e.first == p) continue;
        dfs(e.first, u, x ^ e.second);
    }
}

vector<pair<int,int>> ans;

void solve(vector<int> ids, int b) {
    if ((int)ids.size() <= 2) {
        if (ids.size() == 2) ans.push_back({ids[0], ids[1]});
        return;
    }
    if (b < 0) {
        for (size_t i = 0; i + 1 < ids.size(); i += 2)
            ans.push_back({ids[i], ids[i+1]});
        return;
    }
    vector<int> z, o;
    for (int i : ids) {
        if ((val[i] >> b) & 1) o.push_back(i);
        else z.push_back(i);
    }
    if (z.size() % 2 == 0) {
        solve(z, b-1);
        solve(o, b-1);
    } else {
        // one cross pair: pick minimizing xor
        long long best = LLONG_MAX;
        int bi = -1, bj = -1;
        for (int i : z) {
            for (int j : o) {
                long long v = val[i] ^ val[j];
                if (v < best) { best = v; bi = i; bj = j; }
            }
        }
        ans.push_back({bi, bj});
        vector<int> rz, ro;
        for (int i : z) if (i != bi) rz.push_back(i);
        for (int j : o) if (j != bj) ro.push_back(j);
        solve(rz, b-1);
        solve(ro, b-1);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    g.assign(n+1, {});
    val.assign(n+1, 0);
    for (int i = 0; i < n-1; i++) {
        int u, v; long long w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    dfs(1, 0, 0);
    vector<int> ids;
    for (int i = 1; i <= n; i++) ids.push_back(i);
    solve(ids, 24);
    long long total = 0;
    for (auto &p : ans) total += val[p.first] ^ val[p.second];
    cout << total << "\n";
    for (auto &p : ans) cout << p.first << " " << p.second << "\n";
    return 0;
}
// Time: O(N^2 * 25), Memory: O(N)
