#include <bits/stdc++.h>
using namespace std;

const int INF = 65000;
int n, m, k;
vector<vector<int>> g;
vector<int> comp, color, depth;
vector<char> bip;
int oddNode, oddLen;

void bfsComp(int s, int id) {
    queue<int> q;
    q.push(s);
    comp[s] = id;
    color[s] = 0;
    depth[s] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (size_t i = 0; i < g[u].size(); i++) {
            int v = g[u][i];
            if (comp[v] == -1) {
                comp[v] = id;
                color[v] = color[u] ^ 1;
                depth[v] = depth[u] + 1;
                q.push(v);
            } else if (color[v] == color[u]) {
                bip[id] = 0;
                oddNode = u;
                oddLen = depth[u] + depth[v] + 1;
            }
        }
    }
}

int main() {
    scanf("%d %d %d", &n, &m, &k);
    g.assign(n, vector<int>());
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        a--; b--;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    comp.assign(n, -1);
    color.assign(n, -1);
    depth.assign(n, 0);
    bip.push_back(1);
    int id = 0;
    for (int s = 0; s < n; s++) {
        if (comp[s] != -1) continue;
        bfsComp(s, id);
        id++;
        bip.push_back(1);
    }
    vector<vector<unsigned short>> dist(n, vector<unsigned short>(n, INF));
    for (int s = 0; s < n; s++) {
        queue<int> q;
        q.push(s);
        dist[s][s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t i = 0; i < g[u].size(); i++) {
                int v = g[u][i];
                if (dist[s][v] == INF) {
                    dist[s][v] = dist[s][u] + 1;
                    q.push(v);
                }
            }
        }
    }
    while (k--) {
        int s, t; long long d;
        scanf("%d %d %lld", &s, &t, &d);
        s--; t--;
        if (comp[s] != comp[t]) { printf("NIE\n"); continue; }
        int dd = dist[s][t];
        if (d < dd) { printf("NIE\n"); continue; }
        if (bip[comp[s]]) {
            if ((d & 1) == (dd & 1)) printf("TAK\n");
            else printf("NIE\n");
        } else {
            if ((d & 1) == (dd & 1)) { printf("TAK\n"); continue; }
            int f = dist[s][oddNode] + oddLen + dist[oddNode][t];
            if (d >= f) printf("TAK\n"); else printf("NIE\n");
        }
    }
    return 0;
}
// Time: O(n(n+m) + k), Memory: O(n^2 + n + m)
