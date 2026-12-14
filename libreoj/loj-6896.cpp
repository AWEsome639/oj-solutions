#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<vector<pair<int,long long>>> adj;
long long W = 0, D = 0;
vector<long long> wt;

int tin[60005], tout[60005], euler[60005], timer = 0;
int up[20][60005];
long long depth[60005];
int par[60005];

// BIT on euler tour
vector<long long> bit;
void bitAdd(int i, long long v) { for (; i <= n; i += i & -i) bit[i] += v; }
long long bitSum(int i) { long long s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
long long subWeight(int v) { return bitSum(tout[v]) - bitSum(tin[v] - 1); }

void dfs(int v, int p, long long d) {
    tin[v] = ++timer; euler[timer] = v; par[v] = p; depth[v] = d;
    up[0][v] = p == 0 ? v : p;
    for (auto &e : adj[v]) if (e.first != p) dfs(e.first, v, d + e.second);
    tout[v] = timer;
}

int lca(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    long long diff = depth[a] - depth[b];
    for (int k = 0; k < 20; k++) if (diff >> k & 1) a = up[k][a];
    if (a == b) return a;
    for (int k = 19; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
    return up[0][a];
}
long long dist(int a, int b) { return depth[a] + depth[b] - 2 * depth[lca(a, b)]; }

int centroid;

int main() {
    scanf("%d%d", &n, &q);
    adj.assign(n + 1, {});
    wt.assign(n + 1, 0);
    bit.assign(n + 2, 0);
    for (int i = 0; i < n - 1; i++) {
        int u, v; long long w; scanf("%d%d%lld", &u, &v, &w);
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    dfs(1, 0, 0);
    for (int k = 1; k < 20; k++)
        for (int v = 1; v <= n; v++) up[k][v] = up[k-1][up[k-1][v]];

    centroid = 1;
    while (q--) {
        int u; long long e; scanf("%d%lld", &u, &e);
        wt[u] += e; W += e;
        bitAdd(tin[u], e);
        D += e * dist(centroid, u);
        // adjust centroid
        bool moved = true;
        while (moved) {
            moved = false;
            for (auto &ed : adj[centroid]) {
                int v = ed.first;
                long long comp;
                if (par[v] == centroid) comp = subWeight(v);
                else comp = W - subWeight(centroid);
                if (comp > W - comp) { // comp > W/2
                    D += (W - 2 * comp) * ed.second;
                    centroid = v;
                    moved = true;
                    break;
                }
            }
        }
        printf("%lld\n", D);
    }
    return 0;
}
// Time: O((n+q) log n), Memory: O(n log n)
