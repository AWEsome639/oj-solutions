#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace std;
typedef long long ll;

// 扩散: 时刻 t 两点连通 <=> 曼哈顿距离 <= 2t.
// 故最小 t = ceil(最大生成树边权 / 2). 完全图 Prim O(n^2).
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 1) { puts("0"); return 0; }

    vector<ll> x(n), y(n);
    for (int i = 0; i < n; i++) {
        if (scanf("%lld %lld", &x[i], &y[i]) != 2) return 0;
    }

    const ll INF = (1LL << 62);
    vector<char> used(n, 0);
    vector<ll> d(n, INF);
    d[0] = 0;
    ll maxEdge = 0;

    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!used[i] && (u < 0 || d[i] < d[u])) u = i;
        used[u] = 1;
        if (d[u] > maxEdge) maxEdge = d[u];

        for (int v = 0; v < n; v++) {
            if (used[v]) continue;
            ll w = llabs(x[u] - x[v]) + llabs(y[u] - y[v]);
            if (w < d[v]) d[v] = w;
        }
    }

    printf("%lld\n", (maxEdge + 1) / 2);
    return 0;
}
