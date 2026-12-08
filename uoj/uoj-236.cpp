// UOJ #236 【IOI2016】railroad  —— 函数式题：只实现 plan_roller_coaster，不含 main
//
// 路线（欧拉回路 + 度数平衡 + Kruskal）：
//   把速度值看作点，路段 i 看成有向边 s_i -> t_i；再补一条虚拟边 (TOP, 1)
//   （把"起点速度 1、终点任意"的欧拉路径闭合成欧拉回路）。
//   欧拉回路存在的充要条件 = 每个点入度出度相等 + 图连通。
//   1) 度数：对每条边 s->t，把 [s,t) 区间权值 +1；若 t<s，把 [t,s) 区间权值 -1。
//      扫描所有相邻速度点之间的空隙，g = 覆盖该空隙的净权值：
//        g > 0  -> 这里必须有 g 条减速边，代价 g*空隙长度，直接累加；
//        g < 0  -> 由免费加速边补足，代价 0。
//   2) 连通：g != 0 的空隙必有边跨越，两侧已连通 -> 并查集合并；
//        g == 0 的空隙没有任何边跨越 -> 若要连通必须成对加(加速+减速)一条，
//        代价 = 空隙长度。对所有 g == 0 的空隙按长度跑 Kruskal，选中的代价累加。
//   答案 = 度数代价 + 连通代价。坐标带 1 与 1e9+100 两个哨兵（1 是虚拟边端点）。
#include "railroad.h"

#include <algorithm>
#include <cassert>
#include <vector>

namespace {

const int kTop = 1000000100;   // > 1e9，虚拟边 (TOP,1) 的起点

struct Dsu {
    std::vector<int> p;
    void init(int n) {
        p.resize(n);
        for (int i = 0; i < n; ++i) p[i] = i;
    }
    int find(int x) {              // 迭代 + 路径压缩，避免递归深度
        int r = x;
        while (p[r] != r) r = p[r];
        while (p[x] != r) { int nx = p[x]; p[x] = r; x = nx; }
        return r;
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};

struct Edge {
    int w;   // 空隙长度
    int k;   // 空隙左端点下标
};

bool operator<(const Edge &a, const Edge &b) { return a.w < b.w; }

}  // namespace

long long plan_roller_coaster(std::vector<int> s, std::vector<int> t) {
    const int n = (int)s.size();
    assert(n >= 0);
    assert((int)t.size() == n);

    // ---- 离散化：1、TOP、所有 s_i、t_i ----
    std::vector<int> v;
    v.reserve(2u * (unsigned)n + 2u);
    v.push_back(1);
    v.push_back(kTop);
    for (int i = 0; i < n; ++i) {
        assert(s[i] >= 1 && s[i] <= 1000000000);
        assert(t[i] >= 1 && t[i] <= 1000000000);
        v.push_back(s[i]);
        v.push_back(t[i]);
    }
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    const int m = (int)v.size();
    assert(m >= 2 && m <= 2 * 200000 + 2);

    // 下标查询：先排序所有边端点再双指针，避免 O(n log n) 次二分
    std::vector<int> is(n), it(n);
    for (int i = 0; i < n; ++i) {
        is[i] = (int)(std::lower_bound(v.begin(), v.end(), s[i]) - v.begin());
        it[i] = (int)(std::lower_bound(v.begin(), v.end(), t[i]) - v.begin());
    }
    const int i1 = 0;                    // 1 一定是排序后最小值（所有值 >= 1）
    const int itop = m - 1;              // TOP 一定是最大值
    assert(v[i1] == 1 && v[itop] == kTop);

    // ---- 度数差分：s<t 记 +1，t<s 记 -1；虚拟边 (TOP,1) 在 [1,TOP) 记 -1 ----
    std::vector<int> diff(m + 1, 0);
    for (int i = 0; i < n; ++i) {
        if (is[i] < it[i]) {
            ++diff[is[i]];
            --diff[it[i]];
        } else if (it[i] < is[i]) {
            --diff[it[i]];
            ++diff[is[i]];
        }
    }
    --diff[i1];
    ++diff[itop];

    // ---- 扫描空隙：累加度数代价，记录连通所需的候选边 ----
    Dsu dsu;
    dsu.init(m);
    std::vector<Edge> cand;
    long long ans = 0;
    int cur = 0;
    for (int k = 0; k + 1 < m; ++k) {
        cur += diff[k];
        const int gap = v[k + 1] - v[k];
        assert(gap > 0);
        if (cur > 0) {
            ans += (long long)cur * (long long)gap;
        }
        if (cur == 0) {
            cand.push_back(Edge{gap, k});          // 无任何边跨越，需买一对边
        } else {
            dsu.unite(k, k + 1);                   // 有边跨越，两侧已连通
        }
    }
    assert((long long)cur + diff[m - 1] == 0);     // 全部差分和为 0

    // 路段自身把两个端点连起来；虚拟边把 1 与 TOP 连起来
    for (int i = 0; i < n; ++i) dsu.unite(is[i], it[i]);
    dsu.unite(i1, itop);

    // ---- Kruskal：只在 g == 0 的空隙上补边 ----
    std::sort(cand.begin(), cand.end());
    for (size_t i = 0; i < cand.size(); ++i) {
        if (dsu.unite(cand[i].k, cand[i].k + 1)) {
            ans += cand[i].w;
        }
    }

    assert(ans >= 0);
    return ans;
}
