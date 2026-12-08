// UOJ #195 【ZJOI2016】大森林
// 标准 IO（附件只有 ex_forest*.in/ans，无 xxx.h + grader.cpp），故本文件带 main。
//
// 做法：虚点 + LCT，按树编号 x 扫描。
//  * 每棵树的点集：0 操作新建的点 k 只存在于树区间 [l_k,r_k]；1 操作把区间内
//    生长节点改成 x，对该树有效 <=> x 这棵树里存在该标号，即有效区间
//    [max(l,L_x), min(r,R_x)]（L_x..R_x 为标号 x 的存在区间）。
//  * 关键观察：对固定的树，k 的父亲 = "k 之前时间上最后一次生效的 1 操作的目标"，
//    没有则是 1 号点。于是对每次 1 操作建一个权值为 0 的"虚点" v：
//        v 生效(x 在有效区间内) -> parent(v) = 该 1 操作的目标 y（实点）
//        v 不生效            -> parent(v) = 上一次 1 操作对应的状态（prev，链式回退）
//    每次 0 操作建的点 k 一律挂到"时间上前一个虚点"下（没有就挂 1）。
//    这样任何树 x 的形态 == 辅助树把不生效虚点收缩（边权 0）后的形态：
//    路径上实点边权 1、虚点边权 0（节点 1 边权 0），点 u,v 的距离
//    = 路径点权和 - val(u)。
//  * 扫描 x=1..n，发生变化的只有"某次 1 操作进入/离开有效区间"，即对该虚点做
//    cut + link（每次 1 操作最多两次），因此总操作量 O(m)，查询 O(log N)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXT = 700005;   // 实点 <= 200001 | 虚点 <= 200000 | 边点 <= 200000
static const int VOFF = 200100;   // 虚点编号偏移
static const int EOFF = 400200;   // 边点编号偏移（实点边权 1，虚点边权 0 => 边点行）

static int ch_[MAXT][2], fa_[MAXT], val_[MAXT], sm_[MAXT];
static unsigned char rv_[MAXT];
static int stk_[MAXT];

static inline bool isroot(int x) { int f = fa_[x]; return f == 0 || (ch_[f][0] != x && ch_[f][1] != x); }
static inline void pushup(int x) { sm_[x] = sm_[ch_[x][0]] + sm_[ch_[x][1]] + val_[x]; }
static inline void applyrev(int x) { if (!x) return; int t = ch_[x][0]; ch_[x][0] = ch_[x][1]; ch_[x][1] = t; rv_[x] ^= 1; }
static inline void pushdown(int x) { if (rv_[x]) { applyrev(ch_[x][0]); applyrev(ch_[x][1]); rv_[x] = 0; } }

static inline void rotate_(int x) {
    int y = fa_[x], z = fa_[y], d = (ch_[y][1] == x), w = ch_[x][d ^ 1];
    if (!isroot(y)) ch_[z][ch_[z][1] == y] = x;
    fa_[x] = z; ch_[x][d ^ 1] = y; fa_[y] = x;
    ch_[y][d] = w; if (w) fa_[w] = y;
    pushup(y); pushup(x);
}
static void splay_(int x) {
    int top = 0, y = x;
    stk_[++top] = y;
    while (!isroot(y)) { y = fa_[y]; stk_[++top] = y; }
    while (top) pushdown(stk_[top--]);
    while (!isroot(x)) {
        int f = fa_[x], g = fa_[f];
        if (!isroot(f)) { if ((ch_[f][0] == x) == (ch_[g][0] == f)) rotate_(f); else rotate_(x); }
        rotate_(x);
    }
    pushup(x);
}
static void access_(int x) { int y = 0; for (; x; y = x, x = fa_[x]) { splay_(x); ch_[x][1] = y; pushup(x); } }
static void makeroot_(int x) { access_(x); splay_(x); applyrev(x); }
static void link_(int x, int y) { makeroot_(x); fa_[x] = y; }              // x 挂到 y 下
static void cut_(int x, int y) { makeroot_(x); access_(y); splay_(y); ch_[y][0] = 0; fa_[x] = 0; pushup(y); }
static int pathsum_(int x, int y) { makeroot_(x); access_(y); splay_(y); return sm_[y]; }

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // 点权全 0；实点之间的边用权值 1 的"边点"表示，虚点边直接连（权 0）。
    // 于是点 u..v 路径上的点权和 == 两点距离，不需要 LCA。
    val_[1] = 0;
    int realCnt = 1, vcnt = 0, ecnt = 0;

    vector<vector<int> > actAt(n + 2), deactAt(n + 2);   // 按树编号分桶的事件
    vector<int> lq(n + 2, 0), rq(n + 2, 0);               // 实点存在区间
    lq[1] = 1; rq[1] = n;

    vector<int> vPrev, vTarget;      // 虚点：不生效时的父亲、生效时的父亲（实点）
    vector<int> curPar;              // 虚点当前实际父亲
    vPrev.reserve(m + 1); vTarget.reserve(m + 1); curPar.reserve(m + 1);

    vector<vector<int> > qAt(n + 2);            // 每棵树上的询问编号
    vector<int> qU, qV;                         // 询问端点
    vector<int> ans;
    int lastVirt = 1;                // 时间上前一个"生长指针"（虚点，或 1）

    for (int i = 0; i < m; ++i) {
        int op; scanf("%d", &op);
        if (op == 0) {
            int l, r; scanf("%d %d", &l, &r);
            int k = ++realCnt;
            lq[k] = l; rq[k] = r;
            val_[k] = 0;
            int e = EOFF + (++ecnt);
            val_[e] = 1;                 // 实点边权 = 1
            link_(k, e);
            link_(e, lastVirt);          // 挂到前一个生长指针（虚点或其收缩链）
        } else if (op == 1) {
            int l, r, y; scanf("%d %d %d", &l, &r, &y);
            int L = max(l, lq[y]), R = min(r, rq[y]);
            int id = VOFF + (++vcnt);
            val_[id] = 0;
            int prev = lastVirt;
            link_(id, prev);         // 初始按"不生效"建链
            vPrev.push_back(prev); vTarget.push_back(y); curPar.push_back(prev);
            if (L <= R) {
                actAt[L].push_back(id);
                if (R + 1 <= n) deactAt[R + 1].push_back(id);
            }
            lastVirt = id;
        } else {
            int x, u, v; scanf("%d %d %d", &x, &u, &v);
            qAt[x].push_back((int)qU.size());
            qU.push_back(u); qV.push_back(v);
        }
    }
    ans.assign(qU.size(), 0);

    for (int x = 1; x <= n; ++x) {
        for (size_t j = 0; j < actAt[x].size(); ++j) {
            int id = actAt[x][j], idx = id - VOFF - 1;
            cut_(id, curPar[idx]);
            link_(id, vTarget[idx]);
            curPar[idx] = vTarget[idx];
        }
        for (size_t j = 0; j < deactAt[x].size(); ++j) {
            int id = deactAt[x][j], idx = id - VOFF - 1;
            cut_(id, curPar[idx]);
            link_(id, vPrev[idx]);
            curPar[idx] = vPrev[idx];
        }
        for (size_t j = 0; j < qAt[x].size(); ++j) {
            int qi = qAt[x][j];
            int u = qU[qi], v = qV[qi];
            ans[qi] = pathsum_(u, v);
        }
    }

    for (size_t i = 0; i < ans.size(); ++i) printf("%d\n", ans[i]);
    return 0;
}
