#include <bits/stdc++.h>
using namespace std;

struct Edge { int u, v; long long w; };
static int par[10005];
int findr(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

int main() {
    int s;
    if (scanf("%d", &s) != 1) return 0;
    while (s--) {
        int n;
        scanf("%d", &n);
        vector<Edge> edges;
        char name[64];
        for (int i = 0; i < n; i++) {
            int p;
            scanf("%s %d", name, &p);
            for (int j = 0; j < p; j++) {
                int nb; long long cost;
                scanf("%d %lld", &nb, &cost);
                edges.push_back({i, nb - 1, cost});
            }
        }
        sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });
        for (int i = 0; i < n; i++) par[i] = i;
        long long total = 0;
        int used = 0;
        for (size_t i = 0; i < edges.size() && used < n - 1; i++) {
            int ru = findr(edges[i].u), rv = findr(edges[i].v);
            if (ru != rv) {
                par[ru] = rv;
                total += edges[i].w;
                used++;
            }
        }
        printf("%lld\n", total);
    }
    return 0;
}
