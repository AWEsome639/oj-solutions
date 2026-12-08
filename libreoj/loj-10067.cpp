#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) { for (int i = 0; i <= n; ++i) p[i] = i; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
};

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    struct E { int u, v, w; };
    vector<E> es(N > 1 ? N - 1 : 0);
    for (int i = 0; i + 1 < N; ++i) scanf("%d %d %d", &es[i].u, &es[i].v, &es[i].w);
    sort(es.begin(), es.end(), [](const E &a, const E &b) { return a.w < b.w; });
    DSU dsu(N);
    long long ans = 0;
    for (auto &e : es) {
        int ru = dsu.find(e.u), rv = dsu.find(e.v);
        if (ru == rv) continue;
        ans += (1LL * dsu.sz[ru] * dsu.sz[rv] - 1) * (e.w + 1LL) + e.w;
        if (dsu.sz[ru] < dsu.sz[rv]) swap(ru, rv);
        dsu.p[rv] = ru;
        dsu.sz[ru] += dsu.sz[rv];
    }
    printf("%lld\n", ans);
    return 0;
}
