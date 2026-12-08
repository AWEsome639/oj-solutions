// LibreOJ #10065 「一本通 3.1 例 2」北极通讯网络
// 原题：Waterloo Local 2002（POJ 2349 Arctic Network 改编）
//
// 算法：完全图（边权 = 欧氏距离）上跑 Kruskal，取最小生成树边权升序的第
//       (n - k') 条，其中 k' = max(k, 1)；n - k' <= 0 时答案为 0。
// 复杂度：O(n^2 log n) 时间（n(n-1)/2 条边排序），O(n^2) 空间。
//
// ================= 为什么“第 (n-k') 小的 MST 边”就是答案 =================
// 固定阈值 d，把距离 <= d 的村庄对连边，得到图 G_d；设其连通块数为 c(d)。
// 同一连通块内的村庄靠无线电（距离 <= d 的边）可以互相到达；不同连通块
// 之间只能靠卫星。k 台卫星分给 k 座村庄后，配了卫星的村庄彼此直接连通，
// 于是“所有村庄能互相通讯”当且仅当 c(d) <= k'，k' = max(k,1)：
//   - k >= 2：k 台卫星能覆盖 k 个连通块，每个块至少一台即可；
//   - k = 1：唯一一台没有对端，等价于必须整体连通（k' = 1）；
//   - k = 0：没有卫星，必须整体连通（k' = 1）。题面也明确把 k=0 与 k=1 并作一档。
// 所以答案 = 使 c(d) <= k' 成立的最小 d。
//
// 关键事实：Kruskal 按边权升序处理，处理完所有权值 <= d 的边之后，成功的
// 合并次数恰好等于图 G_d 的秩，即 n - c(d)（并查集把 G_d 的每个连通块都
// 并成了一个点，剩余集合数就是 n 减去合并次数）。而 Kruskal 成功合并的边
// 正是它在 MST 里选中的边，因此
//       c(d) = n - #{ MST 边 e : w(e) <= d }.
// 于是 c(d) <= k'  <=>  #{MST 边 <= d} >= n - k'。
// 满足该式的最小 d 显然就是 MST 边权升序中的第 (n-k') 条（1-indexed）；
// 若 n - k' <= 0（卫星数 >= 村庄数），取 d = 0。
//
// 结论与“选哪一棵 MST”无关：任意 MST 中权值 <= d 的边数都等于 n - c(d)
// （G_d 的秩由 Kruskal 过程唯一确定，MST 只是把每个秩对应的边各取一条），
// 所以任取一棵 MST 排序后取第 (n-k') 条都得到同一个数值。
//
// 注：k=1 与 k=0 同档、k>=n 归零、n=1 无 MST 边，是本文件显式处理的三个
// 边界，没有用任何 clamp 掩盖逻辑。
// =========================================================================
#include <bits/stdc++.h>

struct DSU {
    std::vector<int> p, r;
    explicit DSU(int n) : p(n), r(n, 0) {
        for (int i = 0; i < n; ++i) p[i] = i;
    }
    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    // 合并成功返回 true（两点原本不在同一连通块）
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) std::swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) ++r[a];
        return true;
    }
};

struct Edge {
    double w;
    int u, v;
};

int main() {
    int n = 0, k = 0;
    if (std::scanf("%d %d", &n, &k) != 2) return 0;
    std::vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        if (std::scanf("%lld %lld", &x[i], &y[i]) != 2) return 0;
    }

    // 完全图建边：n <= 500，最多 124750 条。
    std::vector<Edge> es;
    es.reserve(static_cast<std::size_t>(n) * static_cast<std::size_t>(n - 1) / 2);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            long long dx = x[i] - x[j];
            long long dy = y[i] - y[j];
            // |dx|,|dy| <= 1e4，平方和 <= 2e8，long long 不会溢出。
            double w = std::sqrt(static_cast<double>(dx * dx + dy * dy));
            es.push_back(Edge{w, i, j});
        }
    }
    std::sort(es.begin(), es.end(),
              [](const Edge &a, const Edge &b) { return a.w < b.w; });

    // Kruskal：记录 MST 的边权（升序），最多 n-1 条。
    std::vector<double> mst;
    mst.reserve(n > 0 ? static_cast<std::size_t>(n - 1) : 0);
    DSU dsu(n);
    for (std::size_t i = 0; i < es.size(); ++i) {
        if (dsu.unite(es[i].u, es[i].v)) {
            mst.push_back(es[i].w);
            if (static_cast<int>(mst.size()) == n - 1) break;
        }
    }

    // k' = max(k,1)：0 台或 1 台卫星都要求整体连通。
    int kk = (k > 1) ? k : 1;

    double ans = 0.0;
    if (kk < n) {
        // 需要 MST 中前 n-kk 条边都被无线电覆盖，最小 d 即第 n-kk 条。
        ans = mst[static_cast<std::size_t>(n - kk - 1)];
    }
    // kk >= n 时答案为 0（卫星已够把所有村庄直接连通，或 n=1）。

    std::printf("%.2f\n", ans);
    return 0;
}
