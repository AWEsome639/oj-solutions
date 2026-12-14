#include <bits/stdc++.h>
using namespace std;

/* Minimum spanning tree (Kruskal).  Output its edge count and its largest
   edge weight. */

struct Edge { int u, v, w; };
static bool cmp(const Edge& a, const Edge& b) { return a.w < b.w; }

int fa[10005];
int find_(int x) { while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; } return x; }

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 1 + 1) return 0;
    vector<Edge> es(m);
    for (int i = 0; i < m; ++i) scanf("%d %d %d", &es[i].u, &es[i].v, &es[i].w);
    sort(es.begin(), es.end(), cmp);
    for (int i = 1; i <= n; ++i) fa[i] = i;
    int used = 0, mx = 0;
    for (int i = 0; i < m && used < n - 1; ++i) {
        int a = find_(es[i].u), b = find_(es[i].v);
        if (a == b) continue;
        fa[a] = b;
        ++used;
        if (es[i].w > mx) mx = es[i].w;
    }
    printf("%d %d\n", used, mx);
    return 0;
}
