// UOJ #662 【IOI2021】parks  ——  函数式题（parks.h + grader.cpp，无 main）
//
// 模型
// ====
// 喷泉 = 偶数格点；长椅 = 奇数格点 = "偶数格"的单位格子中心。道路 = 一条网格边
// （长 2 的横/纵线段）。位于 (a,b)（a,b 奇）的长椅能服务的恰好是格子
// [a-1,a+1]x[b-1,b+1] 的四条边。
//
// 于是：选出一个生成树 T（G 的边 = 相距 2 的喷泉对），再给 T 的每条边分配一个
// 互不相同的**相邻格子**。
//
// 固定 T：在格子上建图 H——每条树边对应 H 的一条边，连接它两侧的两个格子。
// 「每条道路配一个不同相邻格子」== 给 H 定向使每个点入度 <= 1（道路指向放长椅的
// 格子）。这种定向存在 <=> H 每个连通分量满足 #边 <= #点（伪森林）：树分量任取根
// 向外定向；单圈分量沿圈定向、挂着的树向外。定向是线性的、可构造。
//
// G 连通是必要条件；IOI 官方口径下它也是充分的（本实现另外做随机重试：万一第一棵
// BFS 树恰好在某个分量上 #边 > #点，就换 DFS 树 / 随机 Kruskal 树重来）。

#include "parks.h"

#include <vector>
#include <algorithm>
#include <utility>
#include <cassert>

namespace {

struct DSU {
    std::vector<int> p;
    void init(int n) {
        p.resize((size_t)n);
        for (int i = 0; i < n; i++) p[(size_t)i] = i;
    }
    int find(int a) {
        while (p[(size_t)a] != a) { p[(size_t)a] = p[(size_t)p[(size_t)a]]; a = p[(size_t)a]; }
        return a;
    }
    bool uni(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        p[(size_t)a] = b;
        return true;
    }
};

struct Rng {
    unsigned long long s;
    explicit Rng(unsigned long long seed) : s(seed ? seed : 0x9E3779B97F4A7C15ULL) {}
    unsigned int next() {
        s ^= s << 7; s ^= s >> 9;
        return (unsigned int)(s >> 11);
    }
    int below(int n) { return n <= 1 ? 0 : (int)(next() % (unsigned int)n); }
};

// 喷泉坐标压缩用的乘子：y/2 <= 100000 < MUL_F
const long long MUL_F = 131073LL;
// 格子坐标压缩用的乘子：长椅坐标 <= 200001 < 262144 = 2^18
const long long MUL_C = 262144LL;

} // namespace

int construct_roads(std::vector<int> x, std::vector<int> y) {
    const int n = (int)x.size();
    assert(n >= 1);
    for (int i = 0; i < n; i++) {
        assert(x[(size_t)i] % 2 == 0 && y[(size_t)i] % 2 == 0);
        assert(x[(size_t)i] >= 2 && x[(size_t)i] <= 200000);
        assert(y[(size_t)i] >= 2 && y[(size_t)i] <= 200000);
    }

    if (n == 1) {
        build(std::vector<int>(), std::vector<int>(), std::vector<int>(), std::vector<int>());
        return 1;
    }

    // ---- 喷泉按键值排序，便于 O(log n) 查邻点 --------------------------------
    std::vector<std::pair<long long, int> > pk((size_t)n);
    std::vector<long long> fkey((size_t)n);
    for (int i = 0; i < n; i++) {
        fkey[(size_t)i] = (long long)(x[(size_t)i] >> 1) * MUL_F + (long long)(y[(size_t)i] >> 1);
        pk[(size_t)i] = std::make_pair(fkey[(size_t)i], i);
    }
    std::sort(pk.begin(), pk.end());

    // ---- 建图 G ---------------------------------------------------------------
    std::vector<int> eu, ev;
    std::vector<int> aHead((size_t)n, -1), aNext, aEid;
    eu.reserve(2u * (size_t)n); ev.reserve(2u * (size_t)n);
    aNext.reserve(4u * (size_t)n); aEid.reserve(4u * (size_t)n);
    for (int i = 0; i < n; i++) {
        for (int d = 0; d < 2; d++) {
            long long nk = fkey[(size_t)i] + (d == 0 ? MUL_F : 1LL);
            std::vector<std::pair<long long, int> >::iterator it =
                std::lower_bound(pk.begin(), pk.end(), std::make_pair(nk, -1));
            if (it == pk.end() || it->first != nk) continue;
            int j = it->second;
            int id = (int)eu.size();
            eu.push_back(i); ev.push_back(j);
            aNext.push_back(aHead[(size_t)i]); aEid.push_back(id); aHead[(size_t)i] = (int)aNext.size() - 1;
            aNext.push_back(aHead[(size_t)j]); aEid.push_back(id); aHead[(size_t)j] = (int)aNext.size() - 1;
        }
    }
    const int m = (int)eu.size();

    // ---- 连通性 ---------------------------------------------------------------
    std::vector<int> parEdge((size_t)n, -1), order;
    order.reserve((size_t)n);
    {
        std::vector<char> seen((size_t)n, 0);
        seen[0] = 1;
        order.push_back(0);
        for (size_t qi = 0; qi < order.size(); qi++) {
            int u = order[qi];
            for (int a = aHead[(size_t)u]; a != -1; a = aNext[(size_t)a]) {
                int eid = aEid[(size_t)a];
                int w = (eu[(size_t)eid] == u) ? ev[(size_t)eid] : eu[(size_t)eid];
                if (!seen[(size_t)w]) {
                    seen[(size_t)w] = 1;
                    parEdge[(size_t)w] = eid;
                    order.push_back(w);
                }
            }
        }
    }
    if ((int)order.size() != n) return 0;      // G 不连通 ⇒ 不可能
    if (m < n - 1) return 0;

    const int ne = n - 1;
    std::vector<int> treeE;
    treeE.reserve((size_t)ne);
    std::vector<long long> ck(2u * (size_t)ne);
    std::vector<long long> ukeys;      // 去重后的格子键（每次尝试重建）
    ukeys.reserve(2u * (size_t)ne);
    std::vector<int> cid(2u * (size_t)ne);
    std::vector<int> assignCell((size_t)ne, -1);
    Rng rng(0x1234567ULL ^ (unsigned long long)n);

    for (int attempt = 0; attempt < 10; attempt++) {
        // ---------- 选生成树 ----------
        treeE.clear();
        if (attempt == 0) {
            for (int i = 1; i < n; i++) treeE.push_back(parEdge[(size_t)i]);
        } else if (attempt == 1) {
            std::vector<char> vis((size_t)n, 0);
            std::vector<int> st;
            st.push_back(0); vis[0] = 1;
            while (!st.empty()) {
                int u = st.back();
                int nxt = -1, nxtE = -1;
                for (int a = aHead[(size_t)u]; a != -1; a = aNext[(size_t)a]) {
                    int eid = aEid[(size_t)a];
                    int w = (eu[(size_t)eid] == u) ? ev[(size_t)eid] : eu[(size_t)eid];
                    if (!vis[(size_t)w]) { nxt = w; nxtE = eid; break; }
                }
                if (nxt == -1) st.pop_back();
                else { vis[(size_t)nxt] = 1; treeE.push_back(nxtE); st.push_back(nxt); }
            }
        } else {
            std::vector<int> perm((size_t)m);
            for (int i = 0; i < m; i++) perm[(size_t)i] = i;
            for (int i = m - 1; i > 0; i--) std::swap(perm[(size_t)i], perm[(size_t)rng.below(i + 1)]);
            DSU d; d.init(n);
            for (int i = 0; i < m && (int)treeE.size() < ne; i++) {
                int eid = perm[(size_t)i];
                if (d.uni(eu[(size_t)eid], ev[(size_t)eid])) treeE.push_back(eid);
            }
        }
        if ((int)treeE.size() != ne) continue;

        // ---------- 每条树边的两个相邻格子 ----------
        ukeys.clear();
        for (int k = 0; k < ne; k++) {
            int eid = treeE[(size_t)k];
            int u = eu[(size_t)eid], v = ev[(size_t)eid];
            // 保证 u 的坐标分量较小，便于取较大的那个坐标
            if (x[(size_t)u] == x[(size_t)v]) {         // 竖边
                int yy = std::max(y[(size_t)u], y[(size_t)v]);
                ck[(size_t)(2 * k)]     = (long long)(x[(size_t)u] - 1) * MUL_C + (long long)(yy - 1);
                ck[(size_t)(2 * k + 1)] = (long long)(x[(size_t)u] + 1) * MUL_C + (long long)(yy - 1);
            } else {                                    // 横边
                int xx = std::max(x[(size_t)u], x[(size_t)v]);
                ck[(size_t)(2 * k)]     = (long long)(xx - 1) * MUL_C + (long long)(y[(size_t)u] - 1);
                ck[(size_t)(2 * k + 1)] = (long long)(xx - 1) * MUL_C + (long long)(y[(size_t)u] + 1);
            }
        }
        {
            std::vector<std::pair<long long, int> > allc(2u * (size_t)ne);
            for (int i = 0; i < 2 * ne; i++) allc[(size_t)i] = std::make_pair(ck[(size_t)i], i);
            std::sort(allc.begin(), allc.end());
            int nc = 0;
            for (size_t i = 0; i < allc.size(); i++) {
                if (i == 0 || allc[i].first != allc[i - 1].first) {
                    nc++;
                    ukeys.push_back(allc[i].first);
                }
                cid[(size_t)allc[i].second] = nc - 1;
            }
        }
        const int ncells = (int)ukeys.size();
        if (ncells < ne) continue;      // 这条树的相邻格子不够：换一棵树

        // ---------- 格子图 H 的分量 ----------
        DSU dc; dc.init(ncells);
        for (int k = 0; k < ne; k++) dc.uni(cid[(size_t)(2 * k)], cid[(size_t)(2 * k + 1)]);
        std::vector<int> compV((size_t)ncells, 0), compE((size_t)ncells, 0);
        for (int c = 0; c < ncells; c++) compV[(size_t)dc.find(c)]++;
        for (int k = 0; k < ne; k++) compE[(size_t)dc.find(cid[(size_t)(2 * k)])]++;

        bool feasible = true;
        for (int c = 0; c < ncells; c++)
            if (dc.find(c) == c && compE[(size_t)c] > compV[(size_t)c]) { feasible = false; break; }
        if (!feasible) continue;

        // 格子图邻接
        std::vector<int> cHead((size_t)ncells, -1), cNext, cEid;
        cNext.reserve(2u * (size_t)ne); cEid.reserve(2u * (size_t)ne);
        for (int k = 0; k < ne; k++) {
            int c1 = cid[(size_t)(2 * k)], c2 = cid[(size_t)(2 * k + 1)];
            cNext.push_back(cHead[(size_t)c1]); cEid.push_back(k); cHead[(size_t)c1] = (int)cNext.size() - 1;
            cNext.push_back(cHead[(size_t)c2]); cEid.push_back(k); cHead[(size_t)c2] = (int)cNext.size() - 1;
        }

        bool complete = true;
        for (int k = 0; k < ne; k++) assignCell[(size_t)k] = -1;
        std::vector<int> parCellEdge((size_t)ncells, -1), cseen((size_t)ncells, 0), corder;
        corder.reserve((size_t)ncells);
        std::vector<int> comp;

        for (int root = 0; root < ncells; root++) {
            if (dc.find(root) != root) continue;
            // 收集分量内的格子（沿边 BFS）
            comp.clear();
            comp.push_back(root);
            cseen[(size_t)root] = 2;
            for (size_t qi = 0; qi < comp.size(); qi++) {
                int cu = comp[qi];
                for (int a = cHead[(size_t)cu]; a != -1; a = cNext[(size_t)a]) {
                    int k = cEid[(size_t)a];
                    int other = (cid[(size_t)(2 * k)] == cu) ? cid[(size_t)(2 * k + 1)] : cid[(size_t)(2 * k)];
                    if (cseen[(size_t)other] == 0) { cseen[(size_t)other] = 2; comp.push_back(other); }
                }
            }
            for (size_t i = 0; i < comp.size(); i++) cseen[(size_t)comp[i]] = 0;
            const int V = (int)comp.size();
            const int E = compE[(size_t)root];
            if (E > V) { feasible = false; break; }   // 理论上前面已判过，保险

            // 第一遍 BFS：标出哪些树边是 BFS 父边
            for (size_t i = 0; i < comp.size(); i++) parCellEdge[(size_t)comp[i]] = -1;
            corder.clear();
            corder.push_back(comp[0]);
            cseen[(size_t)comp[0]] = 1;
            for (size_t qi = 0; qi < corder.size(); qi++) {
                int cu = corder[qi];
                for (int a = cHead[(size_t)cu]; a != -1; a = cNext[(size_t)a]) {
                    int k = cEid[(size_t)a];
                    int other = (cid[(size_t)(2 * k)] == cu) ? cid[(size_t)(2 * k + 1)] : cid[(size_t)(2 * k)];
                    if (!cseen[(size_t)other]) {
                        cseen[(size_t)other] = 1;
                        parCellEdge[(size_t)other] = k;
                        corder.push_back(other);
                    }
                }
            }
            for (size_t i = 0; i < comp.size(); i++) cseen[(size_t)comp[i]] = 0;

            int extra = -1;
            if (E == V) {
                for (size_t i = 0; i < comp.size() && extra == -1; i++) {
                    int cu = comp[i];
                    for (int a = cHead[(size_t)cu]; a != -1; a = cNext[(size_t)a]) {
                        int k = cEid[(size_t)a];
                        int c1 = cid[(size_t)(2 * k)], c2 = cid[(size_t)(2 * k + 1)];
                        if (parCellEdge[(size_t)c1] != k && parCellEdge[(size_t)c2] != k) { extra = k; break; }
                    }
                }
                if (extra < 0) { complete = false; break; }
                int X = cid[(size_t)(2 * extra)];     // 这条多余边定向到 X
                for (size_t i = 0; i < comp.size(); i++) parCellEdge[(size_t)comp[i]] = -1;
                corder.clear();
                corder.push_back(X);
                cseen[(size_t)X] = 1;
                for (size_t qi = 0; qi < corder.size(); qi++) {
                    int cu = corder[qi];
                    for (int a = cHead[(size_t)cu]; a != -1; a = cNext[(size_t)a]) {
                        int k = cEid[(size_t)a];
                        if (k == extra) continue;
                        int other = (cid[(size_t)(2 * k)] == cu) ? cid[(size_t)(2 * k + 1)] : cid[(size_t)(2 * k)];
                        if (!cseen[(size_t)other]) {
                            cseen[(size_t)other] = 1;
                            parCellEdge[(size_t)other] = k;
                            corder.push_back(other);
                        }
                    }
                }
                for (size_t i = 0; i < comp.size(); i++) cseen[(size_t)comp[i]] = 0;
                assignCell[(size_t)extra] = X;
            }
            for (size_t i = 1; i < corder.size(); i++) {
                int cc = corder[i];
                int k = parCellEdge[(size_t)cc];
                if (k < 0 || assignCell[(size_t)k] != -1) { complete = false; break; }
                assignCell[(size_t)k] = cc;
            }
        }

        if (complete)
            for (int k = 0; k < ne; k++) if (assignCell[(size_t)k] < 0) { complete = false; break; }
        if (!complete) continue;

        // ---------- 输出 ----------
        std::vector<int> U((size_t)ne), V((size_t)ne), A((size_t)ne), B((size_t)ne);
        for (int k = 0; k < ne; k++) {
            int eid = treeE[(size_t)k];
            U[(size_t)k] = eu[(size_t)eid];
            V[(size_t)k] = ev[(size_t)eid];
            long long kk = ukeys[(size_t)assignCell[(size_t)k]];
            A[(size_t)k] = (int)(kk / MUL_C);
            B[(size_t)k] = (int)(kk % MUL_C);
        }
        build(U, V, A, B);
        return 1;
    }

    // 极端情况：G 连通但所有尝试的树都不满足伪森林条件。
    // 按 IOI 口径这不应发生；真出现了就报 0（而不是给出非法方案）。
    return 0;
}
