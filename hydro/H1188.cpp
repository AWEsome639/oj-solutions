// bzoj-P1638 [Usaco2007 Mar] Cow Traffic (ID 1188)
// DAG: edges always go from smaller index to larger index, so increasing order
// is a topological order and decreasing order is the reverse topological order.
// f[u] = number of paths from any indegree-zero start to u.
// g[u] = number of paths from u to destination N.
// An edge u->v is used on f[u] * g[v] paths; take the maximum over edges.
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<vector<int>> g(N + 1), rg(N + 1);
    vector<pair<int, int>> edges;
    edges.reserve(M);
    for (int i = 0; i < M; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        rg[b].push_back(a);
        edges.push_back(make_pair(a, b));
    }

    vector<long long> f(N + 1, 0), gg(N + 1, 0);
    // forward DP: reaches u from a start; indegree-zero points are starts.
    for (int i = 1; i <= N; i++) {
        if (rg[i].empty()) f[i] = 1;
        for (size_t k = 0; k < rg[i].size(); k++) f[i] += f[rg[i][k]];
    }
    // reverse DP: paths from i to N.
    gg[N] = 1;
    for (int i = N; i >= 1; i--) {
        for (size_t k = 0; k < g[i].size(); k++) gg[i] += gg[g[i][k]];
    }

    long long ans = 0;
    for (size_t k = 0; k < edges.size(); k++) {
        long long use = f[edges[k].first] * gg[edges[k].second];
        if (use > ans) ans = use;
    }
    printf("%lld\n", ans);
    return 0;
}
