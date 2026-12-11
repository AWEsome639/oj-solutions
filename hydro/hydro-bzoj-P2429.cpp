// BZOJ 2429 [HAOI2006] Clever Monkeys
// A monkey can reach every tree iff its jump is at least the largest edge
// of a minimum spanning tree of the complete Euclidean graph.
// Use squared distances (integers) so no floating point is involved.
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int m;
    if (scanf("%d", &m) != 1) return 0;
    vector<int> jump(m);
    for (int i = 0; i < m; ++i) scanf("%d", &jump[i]);

    int n;
    scanf("%d", &n);
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) scanf("%lld%lld", &x[i], &y[i]);

    // Prim's algorithm on the complete graph, O(n^2) time, O(n) memory.
    // "need" is the largest edge weight on the MST built so far.
    const long long INF = (long long)1 << 62;
    vector<long long> best(n, INF);
    vector<char> used(n, 0);
    best[0] = 0;
    long long need = 0;
    for (int it = 0; it < n; ++it) {
        int v = -1;
        for (int i = 0; i < n; ++i)
            if (!used[i] && (v == -1 || best[i] < best[v])) v = i;
        used[v] = 1;
        if (best[v] > need) need = best[v];
        for (int i = 0; i < n; ++i) {
            if (used[i]) continue;
            long long dx = x[v] - x[i], dy = y[v] - y[i];
            long long w = dx * dx + dy * dy;
            if (w < best[i]) best[i] = w;
        }
    }

    int ans = 0;
    for (int i = 0; i < m; ++i)
        if (1LL * jump[i] * jump[i] >= need) ++ans;
    printf("%d\n", ans);
    return 0;
}
