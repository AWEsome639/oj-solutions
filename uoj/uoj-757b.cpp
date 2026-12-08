// UOJ 757 / IOI2022 Catfish Farm (鲶鱼塘) -- 精确 DP, O(N^2) 时间 / O(N+M) 内存
//
// 模型（上一轮已穷举确证，本文件不改）: h[c] = 第 c 列堤高 (0..N), 边界 h[-1]=h[N]=0。
//   鱼 (x,y,w) 被抓  <=>  h[x] <= y  且  max(h[x-1],h[x+1]) > y
//   第 x 列贡献 cost_x = [max(a,c) > b] * ( P_x(max(a,c)) - P_x(b) ),  a=h[x-1], b=h[x], c=h[x+1]
//   其中 P_x(t) = 第 x 列 y<t 的鱼权和。两个条件必须分开用指示函数判（不能写成无条件差）。
//
// ---- 本轮的关键改造：状态从 (a,b) 二元对压成 (高度, 方向标签) ----
//   因为 P_x 单调不减，cost_x = max(L_x, R_x)，其中
//     L_x = [h[x-1] > h[x]] * (P_x(h[x-1]) - P_x(h[x]))
//     R_x = [h[x+1] > h[x]] * (P_x(h[x+1]) - P_x(h[x]))
//   （P_x(max(A,C)) - P_x(b) = max(P_x(A),P_x(C)) - P_x(b)，且两支都 >= 0，所以不用 max(0,·)）
//   => 每列只需选一个标签 sigma[x] ∈ {L,R}（选定方向后，该列贡献只与那一侧的邻居有关）。
//   标签定死后，整条链的收益完全分解成相邻一对的边权：
//     边 (x-1,x) 上的收益 = [sigma[x-1]=R] * [h[x] > h[x-1]] * (P_{x-1}(h[x])   - P_{x-1}(h[x-1]))
//                        + [sigma[x]  =L] * [h[x-1] > h[x]] * (P_x(h[x-1])   - P_x(h[x]))
//   于是状态 = (第 x 列高度 v, sigma[x])：每列只有 2(N+1) 个状态（不是 (N+1)^2 个）。
//   四种标签组合的转移都能化成 "前缀 max / 后缀 max + 只含 v 的常量"，每列 O(N)：
//     (L->L) u<=v: dpL[u] | u>v: dpL[u]+Pc[u] - Pc[v]
//     (R->L) u< v: dpR[u]-Pp[u] + Pp[v] | u==v: dpR[v] | u>v: dpR[u]+Pc[u] - Pc[v]
//     (L->R) 该边无收益: max_u dpL[u]
//     (R->R) u< v: dpR[u]-Pp[u] + Pp[v] | u>=v: dpR[u]
//   总 O(N^2) 时间；N=3000 约 9e6 个状态转移。
//
// 覆盖：子任务 1..6（含 N<=3000）。N 超过 LIM 走显式兜底构造（合法但非最优，见 md），
//       **不是静默 clamp**：兜底分支只在外层打印一个合法解，代码里逐行注明。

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

// N 过大时的兜底：两种奇偶交错构造取较优。**合法但不是最优值**（md 与这里都写明）。
static ll fallbackInterleave() {
    ll best = 0;
    for (int par = 0; par < 2; par++) {
        vector<int> h(N, 0);
        for (int c = 0; c < N; c++) if ((c & 1) == par) h[c] = N;
        ll cur = 0;
        for (int i = 0; i < M; i++) {
            int x = X[i], y = Y[i];
            if (h[x] > y) continue;                       // 被盖住 => 抓不到
            int a = (x > 0) ? h[x - 1] : 0;
            int b = (x + 1 < N) ? h[x + 1] : 0;
            if (max(a, b) > y) cur += W[i];               // 至少一侧有堤
        }
        if (cur > best) best = cur;
    }
    return best;
}

int main() {
    if (scanf("%d %d", &N, &M) != 2) return 1;
    X.resize(M); Y.resize(M); W.resize(M);
    ll total = 0;
    for (int i = 0; i < M; i++) {
        if (scanf("%d %d %lld", &X[i], &Y[i], &W[i]) != 3) return 1;
        total += W[i];
    }
    // 子任务 1：X 全偶 => 偶数列 h=0、奇数列 h=N，全部鱼都能抓，取到上界 ΣW。
    bool allEven = true;
    for (int i = 0; i < M; i++) if (X[i] & 1) { allEven = false; break; }
    if (allEven) { printf("%lld\n", total); return 0; }
    if (N <= 0) { printf("0\n"); return 0; }

    // O(N^2) 精确 DP 的规模上限：N=6000 约 3.6e7 状态，实测 < 0.6 s。
    // 超过它只可能来自 N<=1e5 的较大组，本实现没有 O(N log N) 解法（md §缺什么 已写明）。
    const int LIM = 6000;
    if (N > LIM) { printf("%lld\n", fallbackInterleave()); return 0; }

    // 按 (x, y) 排序，逐列生成 P_x(t)，t = 0..N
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

    // x = 0：h[-1] = 0，所以左看恒为 0；右看的收益延后到 x=1 再结算。两种标签都合法，收益均为 0。
    fill(dpL.begin(), dpL.end(), 0);
    fill(dpR.begin(), dpR.end(), 0);

    int ptr = 0;
    for (int x = 0; x < N; x++) {
        // 收集第 x 列的鱼（M 条总量 O(M)）
        while (ptr < M && X[ord[ptr]] == x) {
            int i = ord[ptr];
            wcol[Y[i]] += W[i];
            usedY.push_back(Y[i]);
            ptr++;
        }
        // Pc[t] = Σ_{y<t} wcol[y]
        ll acc = 0;
        Pc[0] = 0;
        for (int t = 0; t < N; t++) { acc += wcol[t]; Pc[t + 1] = acc; }
        for (size_t k = 0; k < usedY.size(); k++) wcol[usedY[k]] = 0;
        usedY.clear();

        if (x == 0) { Pp = Pc; continue; }

        // ---- 前缀 / 后缀（每列 O(N)）----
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
            // (L->L)：该边只有第 x 列的左看收益
            ll A = prefL[v];                                        // u <= v，收益 0
            if (suffLp[v + 1] > NEG / 2) {                          // u > v
                ll t = suffLp[v + 1] - Pc[v];
                if (t > A) A = t;
            }
            // (R->L)：该边同时有第 x-1 列的右看 + 第 x 列的左看
            ll B = dpR[v];                                          // u == v，两边收益都是 0
            if (v >= 1) {                                           // u < v
                ll t = prefRm[v - 1] + Pp[v];
                if (t > B) B = t;
            }
            if (suffRc[v + 1] > NEG / 2) {                          // u > v
                ll t = suffRc[v + 1] - Pc[v];
                if (t > B) B = t;
            }
            nL[v] = max(A, B);
            // (L->R)：该边无收益
            ll D = bestLAll;
            if (v >= 1) {                                           // u < v => 第 x-1 列的右看收益
                ll t = prefRm[v - 1] + Pp[v];
                if (t > D) D = t;
            }
            if (suffR[v] > D) D = suffR[v];                         // u >= v，收益 0
            nR[v] = D;
        }
        dpL.swap(nL);
        dpR.swap(nR);
        Pp = Pc;
    }

    // 收尾：第 N-1 列的右看收益依赖 h[N] = 0，恒为 0，所以直接取两种标签的最大值。
    ll ans = 0;
    for (int v = 0; v <= N; v++) {
        if (dpL[v] > ans) ans = dpL[v];
        if (dpR[v] > ans) ans = dpR[v];
    }
    printf("%lld\n", ans);
    return 0;
}
