// UOJ 757 / IOI2022 Catfish Farm (鲶鱼塘) -- 第 3 次
//   路径 A（N<=LIM）：上一轮已验证的精确 O(N^2) DP（uoj-757b.cpp 原样保留，未改一行）
//   路径 B（N> LIM）：本轮新增 **精确 O(N+M)** 压缩状态 DP（替代旧的「奇偶交错」非最优兜底）
//
// 模型（第 2 轮已穷举确证，未改）: h[c] = 第 c 列堤高 (0..N), 边界 h[-1]=h[N]=0。
//   鱼 (x,y,w) 被抓  <=>  h[x] <= y  且  max(h[x-1],h[x+1]) > y
//   第 x 列贡献 cost_x = max(L_x, R_x),
//     L_x = [h[x-1] > h[x]] * (P_x(h[x-1]) - P_x(h[x]))
//     R_x = [h[x+1] > h[x]] * (P_x(h[x+1]) - P_x(h[x]))
//   两个条件必须用指示函数分开判（P(A)-P(B) 会变负）。标签 sigma[x]∈{L,R} 定死后收益分解成相邻边权。
//
// ---- 本轮的新轴：把高度维的状态集从 0..N 压到「断点集」----
//   S_x = {0} ∪ { y+1 : y ∈ Y(x-1) ∪ Y(x) ∪ Y(x+1) }，Y(c)=第 c 列出现过的鱼 y。
//   为什么**不是近似**：任取可行 h，逐列下调 h'[x] = max{ t ∈ S_x : t <= h[x] }。
//     · 本列条件 h[x] <= y 变成 h'[x] <= h[x] <= y，只会更容易满足；
//     · 墙条件：若鱼 (x,y) 靠邻居 h[x-1] > y 被抓，则 y ∈ Y(x) ⇒ y+1 ∈ S_{x-1}，
//       且 h[x-1] >= y+1 ⇒ h'[x-1] >= y+1 > y，仍然被抓；
//     · 邻居对称。⇒ 一条鱼都不会少抓，而 h' 仍可行 ⇒ 目标不减 ⇒ S 上的最优 = 全域最优。
//   |S_x| <= 1 + deg(x-1)+deg(x)+deg(x+1) ⇒ Σ_x |S_x| <= N + 3M（线性）。
//   每列转移仍是「前缀 max / 后缀 max」，但只需在 S_x 与 S_{x+1} 上归并一遍
//   ⇒ 每列 O(|S_x|+|S_{x+1}|)，总 **O(N+M)**。N=1e5, M=3e5 量级 ⇒ 线性可过。
//
// 不变量：所有下标/边界与路径 A 逐字对应（u<=v / u=v / u>v / u>=v 在压缩集上按 lower_bound 语义实现）。

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;
static const ll NEG = -(1LL << 60);

int N, M;
vector<int> X, Y;
vector<ll> W;

// =====================================================================
// 路径 A：精确 O(N^2) DP（uoj-757b.cpp 的转移体，原样不动）
// =====================================================================
static ll solveQuadratic() {
    vector<int> ord(M);
    for (int i = 0; i < M; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [](int a, int b) {
        if (X[a] != X[b]) return X[a] < X[b];
        return Y[a] < Y[b];
    });

    const int S = N + 1;
    vector<ll> Pc(S, 0), Pp(S, 0);
    vector<ll> dpL(S, 0), dpR(S, 0), nL(S, 0), nR(S, 0);
    vector<ll> prefL(S, 0), suffLp(S + 1, NEG), prefRm(S, 0), suffRc(S + 1, NEG), suffR(S + 1, NEG);
    vector<ll> wcol(S, 0);
    vector<int> usedY;

    // x = 0：h[-1] = 0，左看恒 0；右看收益延后到 x=1 结算。两种标签收益均为 0。
    fill(dpL.begin(), dpL.end(), 0);
    fill(dpR.begin(), dpR.end(), 0);

    int ptr = 0;
    for (int x = 0; x < N; x++) {
        while (ptr < M && X[ord[ptr]] == x) {
            int i = ord[ptr];
            wcol[Y[i]] += W[i];
            usedY.push_back(Y[i]);
            ptr++;
        }
        ll acc = 0;
        Pc[0] = 0;
        for (int t = 0; t < N; t++) { acc += wcol[t]; Pc[t + 1] = acc; }
        for (size_t k = 0; k < usedY.size(); k++) wcol[usedY[k]] = 0;
        usedY.clear();

        if (x == 0) { Pp = Pc; continue; }

        prefL[0] = dpL[0];
        for (int u = 1; u <= N; u++) prefL[u] = max(prefL[u - 1], dpL[u]);
        suffLp[N + 1] = NEG;
        suffLp[N] = dpL[N] + Pc[N];
        for (int u = N - 1; u >= 0; u--) suffLp[u] = max(suffLp[u + 1], dpL[u] + Pc[u]);
        prefRm[0] = dpR[0] - Pp[0];
        for (int u = 1; u <= N; u++) prefRm[u] = max(prefRm[u - 1], dpR[u] - Pp[u]);
        suffR[N + 1] = NEG;
        suffR[N] = dpR[N];
        for (int u = N - 1; u >= 0; u--) suffR[u] = max(suffR[u + 1], dpR[u]);
        suffRc[N + 1] = NEG;
        suffRc[N] = dpR[N] + Pc[N];
        for (int u = N - 1; u >= 0; u--) suffRc[u] = max(suffRc[u + 1], dpR[u] + Pc[u]);
        ll bestLAll = dpL[0];
        for (int u = 1; u <= N; u++) if (dpL[u] > bestLAll) bestLAll = dpL[u];

        for (int v = 0; v <= N; v++) {
            // (L->L)：u<=v 收益 0 | u>v 第 x 列左看
            ll A = prefL[v];
            if (suffLp[v + 1] > NEG / 2) {
                ll t = suffLp[v + 1] - Pc[v];
                if (t > A) A = t;
            }
            // (R->L)：u==v 无收益 | u<v 左看+右看 | u>v 第 x 列左看
            ll B = dpR[v];
            if (v >= 1) {
                ll t = prefRm[v - 1] + Pp[v];
                if (t > B) B = t;
            }
            if (suffRc[v + 1] > NEG / 2) {
                ll t = suffRc[v + 1] - Pc[v];
                if (t > B) B = t;
            }
            nL[v] = max(A, B);
            // (L->R)：该边无收益
            ll D = bestLAll;
            if (v >= 1) {
                ll t = prefRm[v - 1] + Pp[v];
                if (t > D) D = t;
            }
            if (suffR[v] > D) D = suffR[v];
            nR[v] = D;
        }
        dpL.swap(nL);
        dpR.swap(nR);
        Pp = Pc;
    }

    // 收尾：第 N-1 列的右看收益依赖 h[N] = 0，恒为 0 ⇒ 直接取两种标签最大值。
    ll ans = 0;
    for (int v = 0; v <= N; v++) {
        if (dpL[v] > ans) ans = dpL[v];
        if (dpR[v] > ans) ans = dpR[v];
    }
    return ans;
}

// =====================================================================
// 路径 B：精确 O(N+M) 压缩状态 DP（N > LIM 时使用；旧的非法最优兜底已删除）
//   输入：按 (x,y) 升序排好的鱼的 y / w，以及每列在其中的区间 [cb[x], ce[x])。
// =====================================================================

// S_x = {0} ∪ {y+1 : y ∈ Y(x-1) ∪ Y(x) ∪ Y(x+1)}（升序、去重）
static void buildSet(int x, vector<int>& out,
                     const vector<int>& fy, const vector<int>& cb, const vector<int>& ce) {
    out.clear();
    out.push_back(0);
    int lo0 = (x > 0) ? cb[x - 1] : 0, hi0 = (x > 0) ? ce[x - 1] : 0;
    int lo1 = cb[x], hi1 = ce[x];
    int lo2 = (x + 1 < N) ? cb[x + 1] : 0, hi2 = (x + 1 < N) ? ce[x + 1] : 0;
    while (lo0 < hi0 || lo1 < hi1 || lo2 < hi2) {
        int y = 2147483647;
        if (lo0 < hi0 && fy[lo0] < y) y = fy[lo0];
        if (lo1 < hi1 && fy[lo1] < y) y = fy[lo1];
        if (lo2 < hi2 && fy[lo2] < y) y = fy[lo2];
        int val = y + 1;                        // y ∈ [0, N-1] ⇒ val ∈ [1, N]
        if (val > out.back()) out.push_back(val);
        while (lo0 < hi0 && fy[lo0] == y) lo0++;
        while (lo1 < hi1 && fy[lo1] == y) lo1++;
        while (lo2 < hi2 && fy[lo2] == y) lo2++;
    }
}

// P_col(t) = Σ_{y<t} w，对升序数组 H 的每个 t 填 out[j]
static void fillP(const vector<int>& H, int col, ll* out,
                  const vector<int>& fy, const vector<ll>& fw,
                  const vector<int>& cb, const vector<int>& ce) {
    int p = cb[col], e = ce[col];
    ll acc = 0;
    for (size_t j = 0; j < H.size(); j++) {
        while (p < e && fy[p] < H[j]) { acc += fw[p]; p++; }
        out[j] = acc;
    }
}

static ll solveCompressed(const vector<int>& fy, const vector<ll>& fw,
                          const vector<int>& cb, const vector<int>& ce) {
    vector<int> A, B;
    vector<ll> dL, dR, nL, nR;
    vector<ll> PpA, PcA, PpB, PcB, prefL, prefRm, suffLc, suffRc, suffR;

    buildSet(0, A, fy, cb, ce);
    dL.assign(A.size(), 0);        // x=0：左看恒 0，右看延后 ⇒ 两种标签都是 0
    dR.assign(A.size(), 0);

    for (int x = 1; x < N; x++) {
        buildSet(x, B, fy, cb, ce);
        const int sa = (int)A.size(), sb = (int)B.size();

        PpA.resize(sa); PcA.resize(sa); PpB.resize(sb); PcB.resize(sb);
        fillP(A, x - 1, PpA.data(), fy, fw, cb, ce);
        fillP(A, x,     PcA.data(), fy, fw, cb, ce);
        fillP(B, x - 1, PpB.data(), fy, fw, cb, ce);
        fillP(B, x,     PcB.data(), fy, fw, cb, ce);

        prefL.resize(sa); prefRm.resize(sa);
        suffLc.resize(sa); suffRc.resize(sa); suffR.resize(sa);
        for (int i = 0; i < sa; i++) {
            ll a = dL[i];
            ll b = dR[i] - PpA[i];
            prefL[i]  = (i ? max(prefL[i - 1], a) : a);
            prefRm[i] = (i ? max(prefRm[i - 1], b) : b);
        }
        for (int i = sa - 1; i >= 0; i--) {
            ll c1 = dL[i] + PcA[i];
            ll c2 = dR[i] + PcA[i];
            ll c3 = dR[i];
            if (i + 1 < sa) {
                c1 = max(c1, suffLc[i + 1]);
                c2 = max(c2, suffRc[i + 1]);
                c3 = max(c3, suffR[i + 1]);
            }
            suffLc[i] = c1; suffRc[i] = c2; suffR[i] = c3;
        }
        ll bestLAll = NEG;
        for (int i = 0; i < sa; i++) bestLAll = max(bestLAll, dL[i]);

        nL.resize(sb); nR.resize(sb);
        int p = 0;                                   // p = 首个 A[p] >= v 的下标
        for (int j = 0; j < sb; j++) {
            const int v = B[j];
            while (p < sa && A[p] < v) p++;
            const bool eq = (p < sa && A[p] == v);
            const int sFrom = eq ? p + 1 : p;         // u > v 的起点
            const ll preLle = eq ? prefL[p] : (p ? prefL[p - 1] : NEG);   // u <= v
            const ll preRm  = (p ? prefRm[p - 1] : NEG);                  // u <  v
            const ll sufLcGt = (sFrom < sa) ? suffLc[sFrom] : NEG;        // u >  v
            const ll sufRcGt = (sFrom < sa) ? suffRc[sFrom] : NEG;        // u >  v
            const ll sufRge  = (p < sa) ? suffR[p] : NEG;                 // u >= v
            const ll Pcv = PcB[j], Ppv = PpB[j];

            ll curL = preLle;                                             // (L->L) u<=v
            if (sufLcGt > NEG / 2) curL = max(curL, sufLcGt - Pcv);       // (L->L) u> v
            ll curB = eq ? dR[p] : NEG;                                   // (R->L) u==v
            if (preRm > NEG / 2) curB = max(curB, preRm + Ppv);           // (R->L) u< v
            if (sufRcGt > NEG / 2) curB = max(curB, sufRcGt - Pcv);       // (R->L) u> v
            nL[j] = max(curL, curB);

            ll curD = bestLAll;                                           // (L->R) 任意 u
            if (preRm > NEG / 2) curD = max(curD, preRm + Ppv);           // (R->R) u< v
            if (sufRge > NEG / 2) curD = max(curD, sufRge);               // (R->R) u>=v
            nR[j] = curD;
        }
        dL.swap(nL); dR.swap(nR); A.swap(B);
    }

    ll ans = 0;
    for (size_t i = 0; i < dL.size(); i++) {
        if (dL[i] > ans) ans = dL[i];
        if (dR[i] > ans) ans = dR[i];
    }
    return ans;
}

int main() {
    if (scanf("%d %d", &N, &M) != 2) return 1;
    X.resize(M); Y.resize(M); W.resize(M);
    ll total = 0;
    for (int i = 0; i < M; i++) {
        if (scanf("%d %d %lld", &X[i], &Y[i], &W[i]) != 3) return 1;
        total += W[i];
    }
    // 子任务 1：X 全偶（精确特判，两条路径都适用）
    bool allEven = true;
    for (int i = 0; i < M; i++) if (X[i] & 1) { allEven = false; break; }
    if (allEven) { printf("%lld\n", total); return 0; }
    if (N <= 0) { printf("0\n"); return 0; }

    // 规模分界：<= LIM 走已验证的 O(N^2)；> LIM 走精确 O(N+M)（旧的非最优兜底已删除）。
    // 这是**性能**分界，不是 clamp：两条路径都精确求解同一问题。
#ifndef LIM757
#define LIM757 6000
#endif
    const int LIM = LIM757;

    ll ans;
    if (N <= LIM) {
        ans = solveQuadratic();
    } else {
        // 按 (x, y) 排序，存成连续数组 + 每列区间
        vector<int> ord(M);
        for (int i = 0; i < M; i++) ord[i] = i;
        sort(ord.begin(), ord.end(), [](int a, int b) {
            if (X[a] != X[b]) return X[a] < X[b];
            return Y[a] < Y[b];
        });
        vector<int> fy(M), cb(N + 1, 0), ce(N + 1, 0);
        vector<ll> fw(M);
        for (int i = 0; i < M; i++) { fy[i] = Y[ord[i]]; fw[i] = W[ord[i]]; }
        {
            int i = 0;
            for (int x = 0; x <= N; x++) {
                cb[x] = i;
                while (i < M && X[ord[i]] == x) i++;
                ce[x] = i;
            }
        }
        ans = solveCompressed(fy, fw, cb, ce);
    }
    printf("%lld\n", ans);
    return 0;
}
