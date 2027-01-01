// ADAVISIT - Ada and Plum
// Day i walks the tree path i -> i+1 (i = 1..N-1).  For each node we need the
// number of these paths that contain it.  Classic tree difference with LCA:
//   diff[u]++, diff[v]++, diff[lca]--, diff[parent(lca)]--
// then a bottom-up accumulation turns diff into the path-through count.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    if (N == 1) { puts("1"); return 0; }
    vector<int> head(N + 1, -1);
    vector<int> to(2 * (N - 1)), nxt(2 * (N - 1));
    int ec = 0;
    auto addEdge = [&](int u, int v) {
        to[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
    };
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        addEdge(a, b); addEdge(b, a);
    }
    int LOG = 1;
    while ((1 << LOG) <= N) ++LOG;
    vector<int> depth(N + 1, 0), par(N + 1, 0), order;
    order.reserve(N);
    vector<int> up((size_t)LOG * (N + 1), 0);
    // iterative BFS from 1
    vector<int> q(N);
    int qh = 0, qt = 0;
    q[qt++] = 1; par[1] = 0; depth[1] = 0;
    vector<char> seen(N + 1, 0);
    seen[1] = 1;
    while (qh < qt) {
        int u = q[qh++];
        order.push_back(u);
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (!seen[v]) { seen[v] = 1; par[v] = u; depth[v] = depth[u] + 1; q[qt++] = v; }
        }
    }
    for (int v = 1; v <= N; ++v) up[(size_t)0 * (N + 1) + v] = par[v];
    for (int k = 1; k < LOG; ++k)
        for (int v = 1; v <= N; ++v) {
            int mid = up[(size_t)(k - 1) * (N + 1) + v];
            up[(size_t)k * (N + 1) + v] = mid ? up[(size_t)(k - 1) * (N + 1) + mid] : 0;
        }
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int d = depth[a] - depth[b];
        for (int k = 0; k < LOG; ++k) if ((d >> k) & 1) a = up[(size_t)k * (N + 1) + a];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; --k) {
            int ua = up[(size_t)k * (N + 1) + a], ub = up[(size_t)k * (N + 1) + b];
            if (ua != ub) { a = ua; b = ub; }
        }
        return par[a];
    };
    vector<long long> diff(N + 1, 0);
    for (int i = 1; i <= N - 1; ++i) {
        int u = i, v = i + 1;
        int l = lca(u, v);
        diff[u] += 1; diff[v] += 1; diff[l] -= 1;
        if (par[l]) diff[par[l]] -= 1;
    }
    for (int idx = (int)order.size() - 1; idx >= 0; --idx) {
        int v = order[idx];
        if (par[v]) diff[par[v]] += diff[v];
    }
    for (int v = 1; v <= N; ++v) printf("%lld\n", diff[v]);
    return 0;
}
