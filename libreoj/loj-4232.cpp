#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<int> shop(n + 1, 0);
    vector<int> srcList;
    for (int i = 0; i < k; i++) {
        int s; scanf("%d", &s);
        shop[s] = 1;
        srcList.push_back(s);
    }
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vector<int> d1(n + 1, INF), s1(n + 1, -1);
    vector<int> d2(n + 1, INF), s2(n + 1, -1);
    queue<int> q;
    for (int s : srcList) {
        d1[s] = 0; s1[s] = s;
        q.push(s);
    }
    auto relax = [&](int v, int src, int dist) -> bool {
        if (src == -1) return false;
        if (src != s1[v]) {
            if (dist < d1[v]) {
                d2[v] = d1[v]; s2[v] = s1[v];
                d1[v] = dist; s1[v] = src;
                return true;
            }
            if (dist < d2[v] && src != s2[v]) {
                d2[v] = dist; s2[v] = src;
                return true;
            }
        }
        return false;
    };
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            bool imp = false;
            if (s1[u] != -1) imp |= relax(v, s1[u], d1[u] + 1);
            if (s2[u] != -1) imp |= relax(v, s2[u], d2[u] + 1);
            if (imp) q.push(v);
        }
    }
    for (int i = 1; i <= n; i++) {
        int ans = shop[i] ? d2[i] : d1[i];
        if (ans >= INF) ans = -1;
        printf("%d%c", ans, i == n ? '\n' : ' ');
    }
    return 0;
}
// Time: O(n + m), Memory: O(n + m)
