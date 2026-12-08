// UOJ #541 【统一省选2020】魔法商店
// 标准 IO（附件仅 ex_shop*.in/.ans，无 .h / grader.cpp），故有 main。
//
// 建模：
// 1) “任意非空子集异或和不为 0” ⇔ 所选礼品的 c 值在 GF(2) 上线性无关。
//    A、B 均为极大无关组 ⇒ 两者都是该线性拟阵的一组基，m = rank。
// 2) A 是权和最小基 ⇔ ∀i∉A，∀j∈C_A(i)\{i}（i 关于 A 的基本回路）有 x_i ≥ x_j；
//    B 是权和最大基 ⇔ ∀i∉B，∀j∈C_B(i)\{i} 有 x_i ≤ x_j。
//    于是全部约束都是偏序 x_p ≥ x_q，目标 min Σ(x_i - v_i)^2（x 为整数）。
// 3) 目标对 x 是逐分量凸的，可行集是格 ⇒ 按“水平集”阈值分解：
//    F(x) = Σ_i v_i^2 + Σ_{t≥1} Σ_{i: x_i ≥ t} (2t - 2v_i - 1)。
//    第 t 层是“最小权闭合子集”问题（x_p ≥ x_q ⇒ 边 p→q 的闭合性），用最小割求，
//    取割中离源可达的最小闭集（格中的最小最小元）；层间自动嵌套 ⇒ 值域上二分递归
//    （每层一次最小割，共 O(log V) 层）即得整体最优。
// 复杂度：O(log V · MaxFlow)。n ≤ 1000、边数 ≤ 2·n·(m+1) ≤ 1.3e5、V ≤ 1e6 ⇒ 20 层 Dinic。

#include <cstdio>
#include <cstring>
#include <climits>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdint>

typedef unsigned long long ull;
typedef long long ll;

// ---------------- Dinic ----------------
struct Dinic {
    struct Edge { int to, rev; ll cap; };
    std::vector<std::vector<Edge> > g;
    std::vector<int> level, it;
    void init(int n) {
        g.assign(n, std::vector<Edge>());
        level.assign(n, 0);
        it.assign(n, 0);
    }
    void add(int u, int v, ll c) {
        Edge a; a.to = v; a.rev = (int)g[v].size(); a.cap = c;
        Edge b; b.to = u; b.rev = (int)g[u].size(); b.cap = 0;
        g[u].push_back(a);
        g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        std::queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (size_t i = 0; i < g[v].size(); ++i) {
                const Edge &e = g[v][i];
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    ll dfs(int v, int t, ll f) {
        if (v == t) return f;
        for (int &i = it[v]; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[e.to] == level[v] + 1) {
                ll d = dfs(e.to, t, f < e.cap ? f : e.cap);
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    ll maxflow(int s, int t) {
        ll flow = 0;
        while (bfs(s, t)) {
            std::fill(it.begin(), it.end(), 0);
            ll d;
            while ((d = dfs(s, t, LLONG_MAX / 4)) > 0) flow += d;
        }
        return flow;
    }
};

// ---------------- 求解器 ----------------
static const int MAXN = 1005;
static const ll INFLL = (ll)1e15;

int n, m;
ull cVal[MAXN];
int vVal[MAXN];
bool inA[MAXN], inB[MAXN];

// 约束 (p,q) 表示 x_p >= x_q
std::vector<std::pair<int, int> > cons;
std::vector<std::vector<int> > fromList;   // fromList[q] = 所有 p（边 p->q，在割中弧为 q->p）

// SCC 压缩后的数据
int nComp;
int compOf[MAXN];
std::vector<int> compSize;
std::vector<ll> compSumV;
std::vector<std::vector<int> > compFrom;   // compFrom[cq] = 所有 cp（cp->cq）
std::vector<int> xResult;                  // 每个 comp 的取值

static int stamp[MAXN];   // 递归内局部编号
static int localId[MAXN];
static int curStamp = 0;

// 求最小割，返回源侧（最小闭集）中的元素（局部编号）
static void minClosure(const std::vector<int> &nodes, int tLevel, std::vector<int> &inCut, std::vector<int> &outCut) {
    int k = (int)nodes.size();
    int S = k, T = k + 1;
    Dinic din;
    din.init(k + 2);
    for (int i = 0; i < k; ++i) {
        int u = nodes[i];
        ll w = 2LL * (ll)tLevel * (ll)compSize[u] - 2LL * compSumV[u] - (ll)compSize[u];
        if (w > 0) din.add(i, T, w);
        else if (w < 0) din.add(S, i, -w);
    }
    for (int i = 0; i < k; ++i) {
        int u = nodes[i];
        // 弧 q->p ：边 p->q ⇒ q 在闭集中则 p 必须在
        const std::vector<int> &fl = compFrom[u];
        for (size_t j = 0; j < fl.size(); ++j) {
            int p = fl[j];
            if (stamp[p] == curStamp) din.add(i, localId[p], INFLL);
        }
    }
    din.maxflow(S, T);
    // 残量图上从源可达 = 最小源侧 = 最小（按包含）的最小元
    std::vector<char> vis(k + 2, 0);
    std::queue<int> q;
    vis[S] = 1; q.push(S);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (size_t j = 0; j < din.g[u].size(); ++j) {
            const Dinic::Edge &e = din.g[u][j];
            if (e.cap > 0 && !vis[e.to]) { vis[e.to] = 1; q.push(e.to); }
        }
    }
    inCut.clear(); outCut.clear();
    for (int i = 0; i < k; ++i) {
        if (vis[i]) inCut.push_back(nodes[i]);
        else outCut.push_back(nodes[i]);
    }
}

static void solveRange(const std::vector<int> &nodes, int lo, int hi) {
    if (nodes.empty()) return;
    if (lo == hi) {
        for (size_t i = 0; i < nodes.size(); ++i) xResult[nodes[i]] = lo;
        return;
    }
    int mid = lo + (hi - lo) / 2;      // 切成 [lo,mid] 与 [mid+1,hi]
    int tLevel = mid + 1;

    ++curStamp;
    for (size_t i = 0; i < nodes.size(); ++i) {
        stamp[nodes[i]] = curStamp;
        localId[nodes[i]] = (int)i;
    }
    std::vector<int> up, down;
    minClosure(nodes, tLevel, up, down);
    solveRange(up, mid + 1, hi);
    solveRange(down, lo, mid);
}

// ---------------- 线性基：求基本回路 ----------------
// 关键：basisVal 存的是“约化后的值”，不是原礼品值；必须同时维护其支撑集 mask，
// 否则 express 收不到完整的基本回路（漏约束 ⇒ 答案偏小）。
static ull basisVal[64];
static ull basisMask[64];   // m <= 64，用一位标记 elems 中的位置
static int basisId[64];

static void buildBasis(const std::vector<int> &elems) {
    for (int b = 0; b < 64; ++b) { basisVal[b] = 0; basisMask[b] = 0; basisId[b] = -1; }
    for (size_t k = 0; k < elems.size(); ++k) {
        ull x = cVal[elems[k]];
        ull mask = 1ULL << k;          // 该值由 elems[k] 单独张成
        for (int b = 63; b >= 0; --b) {
            if (!((x >> b) & 1ULL)) continue;
            if (basisId[b] < 0) { basisVal[b] = x; basisMask[b] = mask; basisId[b] = elems[k]; break; }
            x ^= basisVal[b];
            mask ^= basisMask[b];
        }
    }
}

// 用当前基表示 x，返回支撑集（elems 中位置的 mask）。x 必在张成空间内。
static ull express(ull x) {
    ull mask = 0;
    for (int b = 63; b >= 0; --b) {
        if (!((x >> b) & 1ULL)) continue;
        if (basisId[b] < 0) return mask;   // 理论上不会发生（所有 c_i 都在张成空间内）
        x ^= basisVal[b];
        mask ^= basisMask[b];
    }
    return mask;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%llu", &cVal[i]);
    for (int i = 0; i < n; ++i) scanf("%d", &vVal[i]);
    std::vector<int> listA(m), listB(m);
    for (int i = 0; i < n; ++i) { inA[i] = inB[i] = false; }
    for (int i = 0; i < m; ++i) { scanf("%d", &listA[i]); --listA[i]; inA[listA[i]] = true; }
    for (int i = 0; i < m; ++i) { scanf("%d", &listB[i]); --listB[i]; inB[listB[i]] = true; }

    cons.clear();
    // A：i ∉ A ⇒ x_i >= x_j , j ∈ C_A(i)\{i}
    {
        buildBasis(listA);
        for (int i = 0; i < n; ++i) {
            if (inA[i]) continue;
            ull mask = express(cVal[i]);
            for (int k = 0; k < m; ++k)
                if ((mask >> k) & 1ULL) {
                    int j = listA[k];
                    if (j != i) cons.push_back(std::make_pair(i, j));
                }
        }
    }
    // B：i ∉ B ⇒ x_i <= x_j , j ∈ C_B(i)\{i}  ⇒ 边 (j -> i)
    {
        buildBasis(listB);
        for (int i = 0; i < n; ++i) {
            if (inB[i]) continue;
            ull mask = express(cVal[i]);
            for (int k = 0; k < m; ++k)
                if ((mask >> k) & 1ULL) {
                    int j = listB[k];
                    if (j != i) cons.push_back(std::make_pair(j, i));   // x_j >= x_i
                }
        }
    }
    std::sort(cons.begin(), cons.end());
    cons.erase(std::unique(cons.begin(), cons.end()), cons.end());

    // ---- SCC 压缩（Tarjan 迭代写法）----
    std::vector<std::vector<int> > adj(n);
    for (size_t i = 0; i < cons.size(); ++i) adj[cons[i].first].push_back(cons[i].second);
    compOf[0] = 0;
    {
        std::vector<int> idx(n, -1), low(n, 0), stk, onstk(n, 0);
        std::vector<int> stackV, stackE;   // 手工栈
        int timer = 0, cnum = 0;
        std::vector<int> comp(n, -1);
        for (int s = 0; s < n; ++s) {
            if (idx[s] >= 0) continue;
            stackV.push_back(s); stackE.push_back(0);
            idx[s] = low[s] = timer++; stk.push_back(s); onstk[s] = 1;
            while (!stackV.empty()) {
                int u = stackV.back();
                if (stackE.back() < (int)adj[u].size()) {
                    int w = adj[u][stackE.back()++];
                    if (idx[w] < 0) {
                        idx[w] = low[w] = timer++; stk.push_back(w); onstk[w] = 1;
                        stackV.push_back(w); stackE.push_back(0);
                    } else if (onstk[w]) {
                        if (idx[w] < low[u]) low[u] = idx[w];
                    }
                } else {
                    // 回退
                    if (low[u] == idx[u]) {
                        while (true) {
                            int w = stk.back(); stk.pop_back(); onstk[w] = 0;
                            comp[w] = cnum;
                            if (w == u) break;
                        }
                        ++cnum;
                    }
                    stackV.pop_back(); stackE.pop_back();
                    if (!stackV.empty()) {
                        int p = stackV.back();
                        if (low[u] < low[p]) low[p] = low[u];
                    }
                }
            }
        }
        nComp = cnum;
        for (int i = 0; i < n; ++i) compOf[i] = comp[i];
    }

    compSize.assign(nComp, 0);
    compSumV.assign(nComp, 0);
    for (int i = 0; i < n; ++i) {
        compSize[compOf[i]]++;
        compSumV[compOf[i]] += vVal[i];
    }
    compFrom.assign(nComp, std::vector<int>());
    {
        std::vector<std::pair<int, int> > ce;
        for (size_t i = 0; i < cons.size(); ++i) {
            int a = compOf[cons[i].first], b = compOf[cons[i].second];
            if (a != b) ce.push_back(std::make_pair(a, b));
        }
        std::sort(ce.begin(), ce.end());
        ce.erase(std::unique(ce.begin(), ce.end()), ce.end());
        // 边 (p -> q) 表示 x_p >= x_q；割中弧为 q -> p
        for (size_t i = 0; i < ce.size(); ++i) compFrom[ce[i].second].push_back(ce[i].first);
    }

    for (int i = 0; i <= nComp; ++i) stamp[i] = 0;
    curStamp = 0;
    xResult.assign(nComp, 0);
    std::vector<int> all(nComp);
    for (int i = 0; i < nComp; ++i) all[i] = i;

    const int MAXV = 1000000;
    solveRange(all, 0, MAXV);

    ll ans = 0;
    for (int i = 0; i < n; ++i) {
        ll d = (ll)xResult[compOf[i]] - (ll)vVal[i];
        ans += d * d;
    }
    printf("%lld\n", ans);
    return 0;
}
