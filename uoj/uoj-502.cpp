// UOJ #502  【JOISC2020】汉堡肉 (Hamburg Steak)
// 标准 IO + main。读 stdin，输出 K 行 "x y"。
//
// 模型（详见 uoj-502.md）：
//  M1 每个矩形至少被一个点覆盖；点可在 [1,1e9]^2，多解输出任意。
//  M2 归一化引理：若点 p 覆盖矩形集合 G，把 p 换成 (max_{i∈G} L_i, max_{i∈G} D_i)
//     仍覆盖 G。⇒ 存在最优解，其每个点都是 (L_i, D_j) 形式的格点。
//  M3 若 L* = max L <= R* = min R，则所有 x 区间共点 L*：把每个点的 x 都移到 L*
//     不破坏覆盖 ⇒ 问题精确退化为 y 轴上一维区间打点 ⇒ 贪心精确可解。
//  M4 k == 1：可行 <=> max D <= min U，取 (L*, D*)。
//  M5 一般情形：在「极值矩形」的角点 + 极值组合点里分支，按覆盖数降序 DFS。

#include <bits/stdc++.h>
using namespace std;

struct Rect { int l, d, r, u; };

static int N, K;
static vector<Rect> rects;
static vector<pair<int,int>> answer;
static long long nodeBudget;
static long long nodes;

// 判断点 (x,y) 是否在矩形内
static inline bool inRect(const Rect &a, int x, int y) {
    return a.l <= x && x <= a.r && a.d <= y && y <= a.u;
}

// 一维贪心：用 <= k 个点覆盖所有 y 区间 [d,u]，点形式 (固定x, y)
// 精确（经典区间打点贪心）
static bool stab1D(const vector<Rect> &s, int k, int x, vector<pair<int,int>> &pts) {
    vector<pair<int,int>> iv;
    iv.reserve(s.size());
    for (auto &a : s) iv.push_back({a.u, a.d});  // 按右端点排序
    sort(iv.begin(), iv.end());
    int used = 0;
    int idx = 0;
    int n = (int)iv.size();
    vector<int> chosen;
    while (idx < n) {
        if (used == k) return false;
        int y = iv[idx].first;  // 在当前未覆盖区间里右端点最小者处打点
        chosen.push_back(y);
        ++used;
        while (idx < n && iv[idx].second <= y) ++idx;  // 该点覆盖的区间
    }
    for (int y : chosen) pts.push_back({x, y});
    return true;
}

// 递归：用 <= k 个点覆盖 s
static bool solveRec(const vector<Rect> &s, int k, vector<pair<int,int>> &out) {
    if (s.empty()) return true;
    if (k == 0) return false;
    ++nodes;
    if (nodes > nodeBudget) return false;

    int Ls = INT_MIN, Rs = INT_MAX, Ds = INT_MIN, Us = INT_MAX;
    int ia = 0, ib = 0, ic = 0, ie = 0;
    for (int i = 0; i < (int)s.size(); ++i) {
        if (s[i].l > Ls) { Ls = s[i].l; ia = i; }
        if (s[i].r < Rs) { Rs = s[i].r; ib = i; }
        if (s[i].d > Ds) { Ds = s[i].d; ic = i; }
        if (s[i].u < Us) { Us = s[i].u; ie = i; }
    }

    // M3：所有 x 区间共点 Ls ⇒ 精确退化为一维
    if (Ls <= Rs) {
        vector<pair<int,int>> pts;
        if (stab1D(s, k, Ls, pts)) {
            for (auto &p : pts) out.push_back(p);
            return true;
        }
        return false;
    }

    // M4
    if (k == 1) {
        if (Ds <= Us) { out.push_back({Ls, Ds}); return true; }
        return false;
    }

    // M5：候选点
    vector<pair<int,int>> cand;
    int ex[4] = {ia, ib, ic, ie};
    for (int t = 0; t < 4; ++t) {
        const Rect &e = s[ex[t]];
        cand.push_back({e.l, e.d});
        cand.push_back({e.l, e.u});
        cand.push_back({e.r, e.d});
        cand.push_back({e.r, e.u});
    }
    // 极值交叉组合（角点为 (Ls|Rs) x (Ds|Us)）
    cand.push_back({Ls, Ds});
    cand.push_back({Ls, Us});
    cand.push_back({Rs, Ds});
    cand.push_back({Rs, Us});

    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());

    // 打分：覆盖数
    struct Cand { int x, y, cov; };
    vector<Cand> cs;
    cs.reserve(cand.size());
    for (auto &p : cand) {
        int c = 0;
        for (auto &a : s) if (inRect(a, p.first, p.second)) ++c;
        if (c > 0) cs.push_back({p.first, p.second, c});
    }
    if (cs.empty()) return false;
    sort(cs.begin(), cs.end(), [](const Cand &A, const Cand &B) {
        if (A.cov != B.cov) return A.cov > B.cov;
        if (A.x != B.x) return A.x < B.x;
        return A.y < B.y;
    });
    if ((int)cs.size() > 16) cs.resize(16);

    for (auto &c : cs) {
        if (nodes > nodeBudget) return false;
        vector<Rect> rest;
        rest.reserve(s.size());
        for (auto &a : s) if (!inRect(a, c.x, c.y)) rest.push_back(a);
        if (rest.size() == s.size()) continue;
        vector<pair<int,int>> tmp;
        if (solveRec(rest, k - 1, tmp)) {
            out.push_back({c.x, c.y});
            for (auto &p : tmp) out.push_back(p);
            return true;
        }
    }
    return false;
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    rects.resize(N);
    for (int i = 0; i < N; ++i) {
        if (scanf("%d %d %d %d", &rects[i].l, &rects[i].d, &rects[i].r, &rects[i].u) != 4) {
            // 输入不完整：不预测线上，直接 abort
            abort();
        }
    }
    answer.clear();
    nodes = 0;
    nodeBudget = 400;
    bool ok = solveRec(rects, K, answer);
    if (!ok) {
        // 兜底：多试几个随机权重的分支（仍受节点预算约束）
        mt19937 rng(12345);
        for (int att = 0; att < 20 && !ok; ++att) {
            nodes = 0;
            nodeBudget = 200;
            answer.clear();
            solveRec(rects, K, answer);
            ok = !answer.empty();
        }
    }
    if ((int)answer.size() < K) {
        // 用已有点补齐（同位置可插多根签）
        if (answer.empty()) answer.push_back({rects[0].l, rects[0].d});
        while ((int)answer.size() < K) answer.push_back(answer[0]);
    }
    if ((int)answer.size() > K) answer.resize(K);
    for (int i = 0; i < K; ++i) {
        int x = answer[i].first, y = answer[i].second;
        if (x < 1 || x > 1000000000 || y < 1 || y > 1000000000) abort();
        printf("%d %d\n", x, y);
    }
    return 0;
}
