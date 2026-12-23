#include <bits/stdc++.h>
using namespace std;
struct Edge { int u, v; long long w; };
int par[200005], rnk[200005];
int findp(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }
bool unite(int a, int b) {
    a = findp(a); b = findp(b);
    if (a == b) return false;
    if (rnk[a] < rnk[b]) swap(a, b);
    par[b] = a;
    if (rnk[a] == rnk[b]) ++rnk[a];
    return true;
}
int main() {
    int m, n;
    while (scanf("%d %d", &m, &n) == 2 && (m || n)) {
        vector<Edge> edges(n);
        long long total = 0;
        for (int i = 0; i < n; ++i) {
            int x, y; long long z;
            scanf("%d %d %lld", &x, &y, &z);
            edges[i] = {x, y, z};
            total += z;
        }
        sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });
        for (int i = 0; i < m; ++i) { par[i] = i; rnk[i] = 0; }
        long long mst = 0; int used = 0;
        for (const auto &e : edges) {
            if (unite(e.u, e.v)) {
                mst += e.w;
                if (++used == m - 1) break;
            }
        }
        printf("%lld\n", total - mst);
    }
    return 0;
}
