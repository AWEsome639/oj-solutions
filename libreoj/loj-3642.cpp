#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m; cin >> n >> m;
    vector<pair<int,int>> edges(m);
    vector<unordered_set<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int x, y; cin >> x >> y;
        edges[i] = {x, y};
        adj[x].insert(y);
        adj[y].insert(x);
    }
    vector<char> covered(m, 0);
    vector<vector<int>> cliques;
    while (true) {
        int start = -1;
        for (int i = 0; i < m; i++) if (!covered[i]) { start = i; break; }
        if (start == -1) break;
        int u = edges[start].first, v = edges[start].second;
        vector<int> C = {u, v};
        vector<int> cand;
        for (int w : adj[u]) if (w != v && adj[v].count(w)) cand.push_back(w);
        bool added = true;
        while (added) {
            added = false;
            for (size_t i = 0; i < cand.size(); i++) {
                int w = cand[i];
                bool ok = true;
                for (int c : C) if (!adj[w].count(c)) { ok = false; break; }
                if (ok) {
                    C.push_back(w);
                    cand[i] = cand.back();
                    cand.pop_back();
                    added = true;
                    break;
                }
            }
        }
        vector<char> inC(n + 1, 0);
        for (int c : C) inC[c] = 1;
        for (int i = 0; i < m; i++)
            if (!covered[i] && inC[edges[i].first] && inC[edges[i].second])
                covered[i] = 1;
        cliques.push_back(C);
    }
    cout << cliques.size() << '\n';
    for (const auto &c : cliques) {
        cout << c.size();
        for (int x : c) cout << ' ' << x;
        cout << '\n';
    }
    return 0;
}
// Time: O(n*m), Memory: O(n+m)
