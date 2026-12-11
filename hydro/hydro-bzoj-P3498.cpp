// BZOJ P3498 [PA2009] Cakes
// Sum over all triangles (i<j<k) of max(a[i],a[j],a[k]).
// Orient every edge from the smaller (degree,id) key to the larger key,
// then each triangle is enumerated exactly once starting at its smallest key.
// Out-adjacency is stored in CSR form for cache friendliness.
#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

static const int MAXN = 100000 + 7;
static const int MAXM = 250000 + 7;

int a[MAXN];
int deg[MAXN];
int startp[MAXN + 1];
int adj[MAXM * 2];
int mark[MAXN];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    vector<long long> keys;
    keys.reserve(m > 0 ? m : 1);
    long long base = (long long)n + 1;
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (u == v) continue;
        if (u > v) { int t = u; u = v; v = t; }
        keys.push_back((long long)u * base + v);
    }
    sort(keys.begin(), keys.end());
    keys.erase(unique(keys.begin(), keys.end()), keys.end());
    int ec = (int)keys.size();
    for (int i = 0; i < ec; ++i) {
        int u = (int)(keys[i] / base), v = (int)(keys[i] % base);
        ++deg[u]; ++deg[v];
    }
    for (int i = 0; i <= n; ++i) startp[i] = 0;
    for (int i = 0; i < ec; ++i) {
        int u = (int)(keys[i] / base), v = (int)(keys[i] % base);
        if (deg[u] > deg[v] || (deg[u] == deg[v] && u > v)) { int t = u; u = v; v = t; }
        ++startp[u + 1];
    }
    for (int i = 1; i <= n + 1; ++i) startp[i] += startp[i - 1];
    {
        vector<int> pos(n + 1);
        for (int i = 1; i <= n; ++i) pos[i] = startp[i];
        for (int i = 0; i < ec; ++i) {
            int u = (int)(keys[i] / base), v = (int)(keys[i] % base);
            if (deg[u] > deg[v] || (deg[u] == deg[v] && u > v)) { int t = u; u = v; v = t; }
            adj[pos[u]++] = v;
        }
    }
    long long ans = 0;
    for (int u = 1; u <= n; ++u) {
        int s = startp[u], e = startp[u + 1];
        if (s == e) continue;
        for (int p = s; p < e; ++p) mark[adj[p]] = u;
        int au = a[u];
        for (int p = s; p < e; ++p) {
            int v = adj[p], av = a[v];
            for (int q = startp[v]; q < startp[v + 1]; ++q) {
                int w = adj[q];
                if (mark[w] == u) {
                    long long mx = au;
                    if (av > mx) mx = av;
                    if (a[w] > mx) mx = a[w];
                    ans += mx;
                }
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
