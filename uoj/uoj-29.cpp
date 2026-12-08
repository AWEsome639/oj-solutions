// UOJ #29 【IOI2014】Holiday  —— 函数式提交（不含 main）
// 接口：long long findMaxAttraction(int n, int start, int d, int attraction[])
//
// 模型：行走轨迹必覆盖连续区间 [l,r] (l<=start<=r)；覆盖所需最少移动天数为
//       move(l,r) = (r-l) + min(start-l, r-start)
//   参观与移动互斥、各占 1 天、每城景点 0/1 计 ⇒ 固定 [l,r] 时取其中最大的
//       k = d - move(l,r) 个 attraction 最优。
//   按 min 展开 ⇒ (A) 只右 / (B) 只左 / (C) 先左后右 cost=2(start-l)+(r-start)
//                 / (D) 先右后左 cost=2(r-start)+(start-l)
// 数据结构：值域压缩 + 小波矩阵（每层 ones 前缀计数 + ones 前缀和）支持
//   区间 top-k 之和 O(log n)，空间 (4+8)*(n+1)*17 ~= 20MB（限 64MB）。
// 算法：固定 r 时最优 l 单调不减 ⇒ 决策单调性 + 分治，O(n log^2 n)。

#include "holiday.h"
#include <algorithm>

namespace {

const int MAXN = 100005;
const int LOGMAX = 17;

int N;
int S, D;
long long pref[MAXN];                 // 原位置前缀和
int sval[MAXN];                       // 压缩后的去重值
int curRank[MAXN], nxtRank[MAXN];
int midz[LOGMAX];                     // 每层 zeros 个数
int onesCnt[LOGMAX][MAXN];            // 每层 ones 前缀计数
long long onesSum[LOGMAX][MAXN];      // 每层 ones 前缀和（值为原值）
int LVL;
long long best;

// 区间 [l, r]（含端点，原位置）中最大的 k 个值之和
inline long long topK(int l, int r, int k) {
    if (k <= 0) return 0;
    int len = r - l + 1;
    if (k >= len) return pref[r + 1] - pref[l];
    long long res = 0;
    int L = l, R = r + 1, val = 0;
    for (int lev = LVL - 1; lev >= 0 && k > 0; --lev) {
        const int *oc = onesCnt[lev];
        int c1 = oc[R] - oc[L];               // ones 侧在区间内的个数
        int zL = L - oc[L];                   // [L,R) 之前/之内的 zeros 个数
        int zR = R - oc[R];
        if (c1 >= k) {                        // 前 k 大全在 ones 侧
            L = midz[lev] + oc[L];
            R = midz[lev] + oc[R];
            val |= (1 << lev);
        } else {                              // ones 侧全取，剩余去 zeros 侧
            res += onesSum[lev][R] - onesSum[lev][L];
            k -= c1;
            L = zL;
            R = zR;
        }
    }
    if (k > 0) res += (long long)k * sval[val]; // 叶子：剩余元素同值
    return res;
}

// (C) 先向左到 l，再向右到 r（终点在右）：cost = 2*(start-l) + (r-start)
void solveC(int rlo, int rhi, int llo, int lhi) {
    if (rlo > rhi || llo > lhi) return;
    int rmid = rlo + ((rhi - rlo) >> 1);
    int budget = D - (rmid - S);          // 留给向左往返的天数
    if (budget < 0) {                     // r 更大只会更不可行
        solveC(rlo, rmid - 1, llo, lhi);
        return;
    }
    int lmin = S - budget / 2;            // 需 2*(start-l) <= budget
    if (lmin < 0) lmin = 0;
    int ll = llo > lmin ? llo : lmin;
    int rr = lhi;
    if (ll > rr) { ll = lmin; rr = S; }   // 兜底（单调性窗口异常时放宽）
    int optl = ll;
    long long optv = -1;
    for (int l = ll; l <= rr; ++l) {
        long long v = topK(l, rmid, budget - 2 * (S - l));
        if (v > optv) { optv = v; optl = l; }
    }
    if (optv > best) best = optv;
    solveC(rlo, rmid - 1, llo, optl);
    solveC(rmid + 1, rhi, optl, lhi);
}

// (D) 先向右到 r，再向左到 l（终点在左）：cost = 2*(r-start) + (start-l)
void solveD(int rlo, int rhi, int llo, int lhi) {
    if (rlo > rhi || llo > lhi) return;
    int rmid = rlo + ((rhi - rlo) >> 1);
    int budget = D - 2 * (rmid - S);      // 留给单向向左的天数
    if (budget < 0) {
        solveD(rlo, rmid - 1, llo, lhi);
        return;
    }
    int lmin = S - budget;                // 需 (start-l) <= budget
    if (lmin < 0) lmin = 0;
    int ll = llo > lmin ? llo : lmin;
    int rr = lhi;
    if (ll > rr) { ll = lmin; rr = S; }
    int optl = ll;
    long long optv = -1;
    for (int l = ll; l <= rr; ++l) {
        long long v = topK(l, rmid, budget - (S - l));
        if (v > optv) { optv = v; optl = l; }
    }
    if (optv > best) best = optv;
    solveD(rlo, rmid - 1, llo, optl);
    solveD(rmid + 1, rhi, optl, lhi);
}

void build(int n, const int *a) {
    for (int i = 0; i < n; ++i) sval[i] = a[i];
    std::sort(sval, sval + n);
    int nd = (int)(std::unique(sval, sval + n) - sval);
    pref[0] = 0;
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + (long long)a[i];
    LVL = 1;
    while ((1 << LVL) < nd) ++LVL;
    for (int i = 0; i < n; ++i) curRank[i] = (int)(std::lower_bound(sval, sval + nd, a[i]) - sval);
    for (int lev = LVL - 1; lev >= 0; --lev) {
        int *oc = onesCnt[lev];
        long long *os = onesSum[lev];
        oc[0] = 0; os[0] = 0;
        for (int i = 0; i < n; ++i) {
            int b = (curRank[i] >> lev) & 1;
            oc[i + 1] = oc[i] + b;
            os[i + 1] = os[i] + (b ? (long long)sval[curRank[i]] : 0LL);
        }
        int mz = n - oc[n];
        midz[lev] = mz;
        int p0 = 0, p1 = mz;
        for (int i = 0; i < n; ++i) {
            if (((curRank[i] >> lev) & 1) == 0) nxtRank[p0++] = curRank[i];
            else nxtRank[p1++] = curRank[i];
        }
        for (int i = 0; i < n; ++i) curRank[i] = nxtRank[i];
    }
}

} // namespace

long long findMaxAttraction(int n, int start, int d, int attraction[]) {
    N = n; S = start; D = d;
    build(n, attraction);
    best = 0;

    // (A) 只向右：cost = r - start
    {
        int hi = start + d;
        if (hi > n - 1) hi = n - 1;
        for (int r = start; r <= hi; ++r) {
            long long v = topK(start, r, d - (r - start));
            if (v > best) best = v;
        }
    }
    // (B) 只向左：cost = start - l
    {
        int lo = start - d;
        if (lo < 0) lo = 0;
        for (int l = start; l >= lo; --l) {
            long long v = topK(l, start, d - (start - l));
            if (v > best) best = v;
        }
    }
    // (C)(D) 两侧都走
    int hiC = start + d;
    if (hiC > n - 1) hiC = n - 1;
    solveC(start, hiC, 0, start);
    int hiD = start + d / 2;
    if (hiD > n - 1) hiD = n - 1;
    solveD(start, hiD, 0, start);

    return best;
}
