#include <bits/stdc++.h>
using namespace std;
struct Edge { int u, v, w; };
int parent_[100005];
int findRoot(int x) {
    while (parent_[x] != x) {
        parent_[x] = parent_[parent_[x]];
        x = parent_[x];
    }
    return x;
}
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w);
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });
    for (int i = 1; i <= n; ++i) parent_[i] = i;
    long long total = 0;
    int used = 0;
    for (int i = 0; i < m && used < n - 1; ++i) {
        int ru = findRoot(edges[i].u), rv = findRoot(edges[i].v);
        if (ru != rv) { parent_[ru] = rv; total += edges[i].w; ++used; }
    }
    printf("%lld\n", total);
    return 0;
}
