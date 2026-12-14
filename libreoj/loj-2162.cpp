#include <bits/stdc++.h>
using namespace std;

int n, m;
int main() {
    scanf("%d %d", &n, &m);
    vector<int> U(m), V(m), bad(m);
    vector<int> deg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b, s, t;
        scanf("%d %d %d %d", &a, &b, &s, &t);
        U[i] = a; V[i] = b;
        bad[i] = (s != t);
        if (bad[i]) { deg[a] ^= 1; deg[b] ^= 1; }
    }
    for (int i = 1; i <= n; i++) {
        if (deg[i]) { printf("NIE\n"); return 0; }
    }
    vector<vector<pair<int,int>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        if (bad[i]) {
            adj[U[i]].push_back({V[i], i});
            adj[V[i]].push_back({U[i], i});
        }
    }
    vector<char> used(m, 0);
    vector<vector<int>> cycles;
    for (int s = 1; s <= n; s++) {
        while (true) {
            while (!adj[s].empty() && used[adj[s].back().second]) adj[s].pop_back();
            if (adj[s].empty()) break;
            vector<int> path;
            int cur = s;
            while (true) {
                while (!adj[cur].empty() && used[adj[cur].back().second]) adj[cur].pop_back();
                if (adj[cur].empty()) break;
                auto e = adj[cur].back();
                adj[cur].pop_back();
                if (used[e.second]) continue;
                used[e.second] = 1;
                path.push_back(cur);
                if (e.first == s) {
                    path.push_back(s);
                    cycles.push_back(path);
                    break;
                }
                cur = e.first;
            }
        }
    }
    printf("%d\n", (int)cycles.size());
    for (auto &c : cycles) {
        printf("%d", (int)c.size() - 1);
        for (int x : c) printf(" %d", x);
        printf("\n");
    }
    return 0;
}
// Time: O(n+m), Memory: O(n+m)
