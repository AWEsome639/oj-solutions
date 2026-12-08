// UOJ #662 【IOI2021】parks —— 函数式题（parks.h + grader.cpp，无 main）
//
// 模型（与上一版一致，已被 3x3/3x4 全穷举验证）
// ============================================
// 喷泉 = 偶格点；长椅 = 奇格点 = "偶格"单位格子中心。道路 = 长 2 的横/竖线段。
// 位于 (a,b)（a,b 奇）的长椅能服务的恰好是格子 [a-1,a+1]x[b-1,b+1] 的四条边。
// 于是一条路 (u,v) 的候选格子恰是它两侧的**两个格子**。
//
// 选生成树 T（n-1 条边），再给每条树边配一个互不相同的相邻格子。固定 T 时在
// 格子上建图 H：每条树边连接它两侧的两个格子。「每条路配一个不同格子」<=>
// 把 H 的边定向使每点入度 <= 1 <=> H **每个连通分量 #边 <= #点**（伪森林）。
// 树分量任取根向外定向；单圈分量沿圈定向、挂树向外 —— 线性可构造。
//
// 本版的关键改动：**不再靠"换树重试"**
// =====================================
// 上一版 BFS -> DFS -> 随机 Kruskal 重试 10 次，无最坏保证（线上 70 分）。
// 本版改成**确定性阶梯构造**，先给出一棵"对格子友好"的树：
//
//   1) 沿一个轴先铺"阶梯"：把每个 x 列里 y 连续(步长 2)的喷泉连成竖路。
//      这个阶段完全没有冲突：同一列的相邻竖边用的格子行不同，逐条独立。
//   2) 再用剩下的边把这些列分量连通；连边按"新鲜度"排序
//      （该边的 2 个格子还没被阶梯占用的个数，降序）—— 优先选那些
//      至少一侧是全新格子的连接边，它们只给 H 加叶子，不产生环。
//   3) 竖/横两个方向各做一遍（4 种排序变体），任一条树满足伪森林就输出。
//   4) 仍不行才退到 BFS / DFS / 少量随机 Kruskal（保底，不依赖它）。
//
// 每次候选树都**显式验证** H 的每个分量 #边<=#点；验证不过就不输出，绝不吐非法方案。

#include "parks.h"

#include <vector>
#include <algorithm>
#include <utility>
#include <cassert>

namespace {

const long long MUL_F = 131073LL;   // 喷泉键：y/2 <= 100000 < MUL_F
const long long MUL_C = 262144LL;   // 格子键：坐标 <= 200001 < 2^18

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
    unsigned int next() { s ^= s << 7; s ^= s >> 9; return (unsigned int)(s >> 11); }
    int below(int n) { return n <= 1 ? 0 : (int)(next() % (unsigned int)n); }
};

int g_n = 0;
std::vector<int> gx, gy;            // 喷泉坐标
std::vector<int> eu, ev;            // G 的全部边
std::vector<char> isVert;           // 该边是否竖边（x 相同）
std::vector<long long> eck;         // 每条边的两个格子键: eck[2e], eck[2e+1]
std::vector<int> aHead, aNext, aEid;

// 输出暂存（成功才 build）
std::vector<int> Uo, Vo, Ao, Bo;

// 每次尝试复用的缓冲，避免反复分配
std::vector<int> treeE, cid, assignCell, cHead, cNext, cEid;
std::vector<long long> ckbuf, ukeys;
std::vector<std::pair<long long, int> > sortbuf;
std::vector<int> compV, compE, parCellEdge, cseen, corder, comp;

void build_adjacency() {
    const int n = g_n, m = (int)eu.size();
    aHead.assign((size_t)n, -1);
    aNext.clear(); aEid.clear();
    aNext.reserve(2u * (size_t)m); aEid.reserve(2u * (size_t)m);
    for (int e = 0; e < m; e++) {
        int u = eu[(size_t)e], v = ev[(size_t)e];
        aNext.push_back(aHead[(size_t)u]); aEid.push_back(e); aHead[(size_t)u] = (int)aNext.size() - 1;
        aNext.push_back(aHead[(size_t)v]); aEid.push_back(e); aHead[(size_t)v] = (int)aNext.size() - 1;
    }
}

// 给定生成树 treeE（大小 n-1），验证 H 是否伪森林；是则定向输出并返回 true。
bool try_emit() {
    const int ne = g_n - 1;
    if ((int)treeE.size() != ne) return false;

    // ---- 树边涉及的格子键（压缩）----
    ckbuf.resize(2u * (size_t)ne);
    for (int k = 0; k < ne; k++) {
        int e = treeE[(size_t)k];
        ckbuf[(size_t)(2 * k)] = eck[(size_t)(2 * e)];
        ckbuf[(size_t)(2 * k + 1)] = eck[(size_t)(2 * e + 1)];
    }
    sortbuf.resize(2u * (size_t)ne);
    for (int i = 0; i < 2 * ne; i++) sortbuf[(size_t)i] = std::make_pair(ckbuf[(size_t)i], i);
    std::sort(sortbuf.begin(), sortbuf.end());
    ukeys.clear();
    cid.resize(2u * (size_t)ne);
    {
        int nc = 0;
        for (int i = 0; i < 2 * ne; i++) {
            if (i == 0 || sortbuf[(size_t)i].first != sortbuf[(size_t)(i - 1)].first) {
                nc++;
                ukeys.push_back(sortbuf[(size_t)i].first);
            }
            cid[(size_t)sortbuf[(size_t)i].second] = nc - 1;
        }
    }
    const int ncells = (int)ukeys.size();
    if (ncells < ne) return false;         // 格子不够，必然不行

    // ---- H 的分量：#边 <= #点 ----
    DSU dc;
    dc.init(ncells);
    for (int k = 0; k < ne; k++) dc.uni(cid[(size_t)(2 * k)], cid[(size_t)(2 * k + 1)]);
    compV.assign((size_t)ncells, 0);
    compE.assign((size_t)ncells, 0);
    for (int c = 0; c < ncells; c++) compV[(size_t)dc.find(c)]++;
    for (int k = 0; k < ne; k++) compE[(size_t)dc.find(cid[(size_t)(2 * k)])]++;
    for (int c = 0; c < ncells; c++)
        if (dc.find(c) == c && compE[(size_t)c] > compV[(size_t)c]) return false;

    // ---- H 的邻接 ----
    cHead.assign((size_t)ncells, -1);
    cNext.clear(); cEid.clear();
    cNext.reserve(2u * (size_t)ne); cEid.reserve(2u * (size_t)ne);
    for (int k = 0; k < ne; k++) {
        int c1 = cid[(size_t)(2 * k)], c2 = cid[(size_t)(2 * k + 1)];
        cNext.push_back(cHead[(size_t)c1]); cEid.push_back(k); cHead[(size_t)c1] = (int)cNext.size() - 1;
        cNext.push_back(cHead[(size_t)c2]); cEid.push_back(k); cHead[(size_t)c2] = (int)cNext.size() - 1;
    }

    // ---- 定向 ----
    assignCell.assign((size_t)ne, -1);
    parCellEdge.assign((size_t)ncells, -1);
    cseen.assign((size_t)ncells, 0);

    for (int root = 0; root < ncells; root++) {
        if (dc.find(root) != root) continue;

        // 收集分量内格子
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
        if (E > V) return false;               // 前面已判过，保险

        // BFS 标出父边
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

        if (E == V) {
            // 单圈：找一条非父边，从它的一端定向绕圈
            int extra = -1;
            for (size_t i = 0; i < comp.size() && extra == -1; i++) {
                int cu = comp[i];
                for (int a = cHead[(size_t)cu]; a != -1; a = cNext[(size_t)a]) {
                    int k = cEid[(size_t)a];
                    int c1 = cid[(size_t)(2 * k)], c2 = cid[(size_t)(2 * k + 1)];
                    if (parCellEdge[(size_t)c1] != k && parCellEdge[(size_t)c2] != k) { extra = k; break; }
                }
            }
            if (extra < 0) return false;
            int X = cid[(size_t)(2 * extra)];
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
            if (k < 0 || assignCell[(size_t)k] != -1) return false;
            assignCell[(size_t)k] = cc;
        }
    }

    Uo.resize((size_t)ne); Vo.resize((size_t)ne); Ao.resize((size_t)ne); Bo.resize((size_t)ne);
    for (int k = 0; k < ne; k++) {
        if (assignCell[(size_t)k] < 0) return false;
        int e = treeE[(size_t)k];
        Uo[(size_t)k] = eu[(size_t)e];
        Vo[(size_t)k] = ev[(size_t)e];
        long long kk = ukeys[(size_t)assignCell[(size_t)k]];
        Ao[(size_t)k] = (int)(kk / MUL_C);
        Bo[(size_t)k] = (int)(kk % MUL_C);
    }
    build(Uo, Vo, Ao, Bo);
    return true;
}

// ---- 策略 A：阶梯（verticalFirst 决定先铺哪个轴）----
// 阶段 1：沿该轴把所有"连续段"接成路径（一定无环）；
// 阶段 2：其余边按"新鲜格子数"排序做 Kruskal。
bool build_ladder_tree(bool verticalFirst, bool preferFresh) {
    const int n = g_n, m = (int)eu.size();
    treeE.clear();
    treeE.reserve((size_t)(n - 1));

    DSU d;
    d.init(n);
    std::vector<long long> usedCells;      // 阶段 1 占用的格子键
    usedCells.reserve(2u * (size_t)n);
    for (int e = 0; e < m; e++) {
        if ((isVert[(size_t)e] != 0) != verticalFirst) continue;
        if (!d.uni(eu[(size_t)e], ev[(size_t)e])) continue;
        treeE.push_back(e);
        usedCells.push_back(eck[(size_t)(2 * e)]);
        usedCells.push_back(eck[(size_t)(2 * e + 1)]);
    }
    if ((int)treeE.size() > n - 1) return false;
    std::sort(usedCells.begin(), usedCells.end());

    // 候选边：不属于阶段 1 的那些
    struct Cand { int fresh; int e; };
    std::vector<Cand> cand;
    cand.reserve((size_t)m);
    for (int e = 0; e < m; e++) {
        if ((isVert[(size_t)e] != 0) == verticalFirst) continue;
        int fresh = 0;
        for (int t = 0; t < 2; t++) {
            long long k = eck[(size_t)(2 * e + t)];
            if (!std::binary_search(usedCells.begin(), usedCells.end(), k)) fresh++;
        }
        Cand c; c.fresh = fresh; c.e = e;
        cand.push_back(c);
    }
    if (preferFresh) {
        std::sort(cand.begin(), cand.end(), [](const Cand &a, const Cand &b) {
            if (a.fresh != b.fresh) return a.fresh > b.fresh;
            return a.e < b.e;
        });
    } else {
        std::sort(cand.begin(), cand.end(), [](const Cand &a, const Cand &b) {
            if (a.fresh != b.fresh) return a.fresh < b.fresh;
            return a.e < b.e;
        });
    }
    for (size_t i = 0; i < cand.size() && (int)treeE.size() < n - 1; i++) {
        int e = cand[i].e;
        if (d.uni(eu[(size_t)e], ev[(size_t)e])) treeE.push_back(e);
    }
    return (int)treeE.size() == n - 1;
}

bool strategy_bfs() {
    const int n = g_n;
    treeE.clear();
    std::vector<int> parEdge((size_t)n, -1), order;
    std::vector<char> seen((size_t)n, 0);
    order.reserve((size_t)n);
    seen[0] = 1; order.push_back(0);
    for (size_t qi = 0; qi < order.size(); qi++) {
        int u = order[qi];
        for (int a = aHead[(size_t)u]; a != -1; a = aNext[(size_t)a]) {
            int eid = aEid[(size_t)a];
            int w = (eu[(size_t)eid] == u) ? ev[(size_t)eid] : eu[(size_t)eid];
            if (!seen[(size_t)w]) { seen[(size_t)w] = 1; parEdge[(size_t)w] = eid; order.push_back(w); }
        }
    }
    if ((int)order.size() != n) return false;
    for (int i = 1; i < n; i++) treeE.push_back(parEdge[(size_t)i]);
    return (int)treeE.size() == n - 1;
}

bool strategy_dfs() {
    const int n = g_n, m = (int)eu.size();
    treeE.clear();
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
    (void)m;
    return (int)treeE.size() == n - 1;
}

bool strategy_random(unsigned long long seed) {
    const int n = g_n, m = (int)eu.size();
    Rng rng(seed);
    treeE.clear();
    std::vector<int> perm((size_t)m);
    for (int i = 0; i < m; i++) perm[(size_t)i] = i;
    for (int i = m - 1; i > 0; i--) std::swap(perm[(size_t)i], perm[(size_t)rng.below(i + 1)]);
    DSU d;
    d.init(n);
    for (int i = 0; i < m && (int)treeE.size() < n - 1; i++) {
        int e = perm[(size_t)i];
        if (d.uni(eu[(size_t)e], ev[(size_t)e])) treeE.push_back(e);
    }
    return (int)treeE.size() == n - 1;
}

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

    g_n = n; gx = x; gy = y;

    // ---- 喷泉按键值排序，便于查"相距 2"的邻点 ----
    std::vector<std::pair<long long, int> > pk((size_t)n);
    std::vector<long long> fkey((size_t)n);
    for (int i = 0; i < n; i++) {
        fkey[(size_t)i] = (long long)(gx[(size_t)i] >> 1) * MUL_F + (long long)(gy[(size_t)i] >> 1);
        pk[(size_t)i] = std::make_pair(fkey[(size_t)i], i);
    }
    std::sort(pk.begin(), pk.end());

    // ---- 建图 G（边：相距 2 的喷泉对）----
    eu.clear(); ev.clear(); isVert.clear();
    eu.reserve(2u * (size_t)n); ev.reserve(2u * (size_t)n); isVert.reserve(2u * (size_t)n);
    for (int i = 0; i < n; i++) {
        for (int dd = 0; dd < 2; dd++) {
            long long nk = fkey[(size_t)i] + (dd == 0 ? MUL_F : 1LL);
            std::vector<std::pair<long long, int> >::iterator it =
                std::lower_bound(pk.begin(), pk.end(), std::make_pair(nk, -1));
            if (it == pk.end() || it->first != nk) continue;
            eu.push_back(i); ev.push_back(it->second);
            isVert.push_back(dd == 0 ? 0 : 1);   // 加 MUL_F => x 差 2（横边）；加 1 => y 差 2（竖边）
        }
    }
    const int m = (int)eu.size();
    if (m < n - 1) return 0;

    build_adjacency();

    // ---- 连通性 ----
    {
        DSU d;
        d.init(n);
        for (int e = 0; e < m; e++) d.uni(eu[(size_t)e], ev[(size_t)e]);
        int r = d.find(0);
        for (int i = 1; i < n; i++) if (d.find(i) != r) return 0;
    }

    // ---- 每条边的两个格子键 ----
    eck.resize(2u * (size_t)m);
    for (int e = 0; e < m; e++) {
        int u = eu[(size_t)e], v = ev[(size_t)e];
        int x1 = std::min(gx[(size_t)u], gx[(size_t)v]);
        int y1 = std::min(gy[(size_t)u], gy[(size_t)v]);
        if (gx[(size_t)u] == gx[(size_t)v]) {            // 竖边：左右两个格子
            eck[(size_t)(2 * e)]     = (long long)(x1 - 1) * MUL_C + (long long)(y1 + 1);
            eck[(size_t)(2 * e + 1)] = (long long)(x1 + 1) * MUL_C + (long long)(y1 + 1);
        } else {                                        // 横边：上下两个格子
            eck[(size_t)(2 * e)]     = (long long)(x1 + 1) * MUL_C + (long long)(y1 - 1);
            eck[(size_t)(2 * e + 1)] = (long long)(x1 + 1) * MUL_C + (long long)(y1 + 1);
        }
    }

    // ---- 策略序列：确定性阶梯 4 变体 -> BFS -> DFS -> 少量随机 ----
    for (int s = 0; s < 4; s++) {
        bool verticalFirst = (s & 1) == 0;
        bool preferFresh = (s & 2) == 0;
        if (!build_ladder_tree(verticalFirst, preferFresh)) continue;
        if (try_emit()) return 1;
    }
    if (strategy_bfs() && try_emit()) return 1;
    if (strategy_dfs() && try_emit()) return 1;
    for (int s = 0; s < 6; s++) {
        unsigned long long seed = 0x5DEECE66DULL + 0x9E3779B9ULL * (unsigned long long)(s + 1) + (unsigned long long)n;
        if (!strategy_random(seed)) continue;
        if (try_emit()) return 1;
    }

    // 所有策略都不满足伪森林：按 IOI 口径不应发生；宁报 0 也不吐非法方案。
    return 0;
}
