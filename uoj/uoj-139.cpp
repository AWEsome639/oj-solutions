// UOJ #139 【UER #4】被删除的黑白树
// 标准 IO（附件无 .h / grader.cpp），必须有 main。
//
// 关键结构：设 g[u] = 从 u 到其子树内任一叶子路径上的黑色点数。
// 由“所有叶子到根路径黑点数相同”可得：同一父亲的所有儿子的 g 必须相等，
// 且 g[u] = b[u] + g[son]，b[u] ∈ {0,1}；叶子处 g = b ≤ 1。
// 记 H[u] = min_{叶子 l∈subtree(u)} (dep[l] - dep[u] + 1)，则 g[u] ∈ [0, H[u]]。
// 对固定目标值做 DP 可证（F_u(j) 关于 j 单调不减且边际 ≥ 1）：
//   * 根取 g[1] = H[1] 最优；
//   * 内部点 u：b[u] = 1 当且仅当 g[u] == H[u]，随后所有儿子 g 统一取 g[u] - b[u]。
// 故答案为 Σ b[u]。
#include <cstdio>
#include <vector>
#include <algorithm>
#include <climits>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    std::vector<std::vector<int> > adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // 迭代 BFS 定根，得到父亲、层次与 BFS 序
    std::vector<int> par(n + 1, 0), order;
    order.reserve(n);
    std::vector<char> vis(n + 1, 0);
    order.push_back(1);
    vis[1] = 1;
    par[1] = 0;
    for (size_t head = 0; head < order.size(); ++head) {
        int u = order[head];
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            if (!vis[v]) {
                vis[v] = 1;
                par[v] = u;
                order.push_back(v);
            }
        }
    }

    // H[u]：逆 BFS 序自底向上。无儿子（叶子）取 1，否则 1 + min H[son]
    std::vector<int> H(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        int best = INT_MAX;
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            if (v != par[u] && best > H[v]) best = H[v];
        }
        H[u] = (best == INT_MAX) ? 1 : best + 1;
    }

    // 顺 BFS 序自上而下推 g，并统计黑点数
    std::vector<int> g(n + 1, 0);
    g[1] = H[1];
    long long ans = 0;
    for (size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        bool hasSon = false;
        for (size_t k = 0; k < adj[u].size(); ++k) {
            if (adj[u][k] != par[u]) { hasSon = true; break; }
        }
        int b = hasSon ? (g[u] == H[u] ? 1 : 0) : 1;   // 叶子必黑（g 恒 ≥ 1）
        ans += b;
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            if (v != par[u]) g[v] = g[u] - b;          // 所有儿子统一取值
        }
    }

    printf("%lld\n", ans);
    return 0;
}
