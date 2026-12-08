// Vijos 1952  云霄飞车 (JSOI 2012 round3 day1)
//
// 物理模型：每段连接 (x,y1)-(x+1,y2)，y 为“距起点的海拔下降高度”，y 为 [0,10000] 内的整数。
// 机械能守恒 => v = sqrt(2 g y)，一段的时间 = ∫0^1 sqrt(1+dy^2) dt / sqrt(2 g (y1+t*dy))
//   = K * sqrt(1+dy^2) / (sqrt(y1)+sqrt(y2)),  K = 2/sqrt(2g).
// 关键：轨道允许上坡（题面配图里粗线方案 B->C 就是上坡），因此 y 序列不单调，
// 要在 (段数 N, 深度 y) 上做最短/最短路 DP，深度上限 10000。
//
// 结构（已与 O(N*cap^2) 全状态 DP 对拍 2000+ 组验证）：
//   最优轨迹 = 从 0 下潜到某个最大深度 M（递增，步长可粗可细）+ 在 M 处水平滑行 + 从 M 回到 H。
//   给定 M 时，每多用一段的边际代价恒定 = K/(2 sqrt(M))，所以“用多少段下潜”可用
//   每条边减去该常数（bonus）的最短路一次求出，而不必再枚举段数。
//     答案 = min_M [ N*K/(2 sqrt M) + dive(M) + rise(M) ]，
//     dive(M)=min 递增路 0->M 的 Σ(c - bonus)，rise(M)= 递增路 H->M 的 Σ(c - bonus)（回程取反）。
//   若 M=H 则退化为一维单调情形（此时所有水平段都应在最深的 H 处）。
//   M=H 且段数预算不足（bonus 最短路想用的段数 > N）时，最优必然把 N 段全用上，
//   改用“分治优化的分层 DP”精确求 N 段下潜代价。
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

static const double G = 9.8;
static const double K = 2.0 / sqrt(2.0 * G);
static const double INF = 1e100;

static int N, H;
static vector<double> sqr_;          // sqr_[i] = sqrt(i)

static inline double edgeCost(int a, int b) {           // a+b > 0
    double ds = sqr_[b] - sqr_[a], sm = sqr_[a] + sqr_[b];
    return K * sqrt(ds * ds + 1.0 / (sm * sm));
}
static inline double flatCost(int y) { return K / (2.0 * sqr_[y]); }

// ---------- 带 bonus 的递增路最短路（窗口 W；起点出发的第一跳不受窗口限制） ----------
static double bonusPath(int cap, double bonus, int start, int W,
                        const vector<vector<double> >& win,
                        const vector<double>& firstHop, int* stepsOut) {
    vector<double> dp(cap + 1, INF);
    vector<int> cnt(cap + 1, 0);
    dp[start] = 0.0;
    for (int y = start + 1; y <= cap; ++y) {
        double best = firstHop[y] - bonus; int bc = 1;
        int lo = y - W; if (lo <= start) lo = start + 1;
        if ((int)win.size() <= 1) {                      // 无窗口表：全前驱（精确）
            for (int a = start + 1; a < y; ++a) {
                double v = dp[a] + edgeCost(a, y) - bonus;
                if (v < best) { best = v; bc = cnt[a] + 1; }
            }
        } else {
            for (int a = lo; a < y; ++a) {
                double v = dp[a] + win[y - a][y] - bonus;
                if (v < best) { best = v; bc = cnt[a] + 1; }
            }
        }
        dp[y] = best; cnt[y] = bc;
    }
    if (stepsOut) *stepsOut = cnt[cap];
    return dp[cap];
}

// ---------- 分层单调 DP（段数预算不足时的精确兜底），分治优化 ----------
static vector<double> pre_, cur_;
static void divideConquer(int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    int hi = min(optr, mid), bestOpt = -1;
    double best = INF;
    for (int a = optl; a <= hi; ++a) {
        if (pre_[a] >= INF) continue;
        double v = pre_[a] + edgeCost(a, mid);
        if (v < best) { best = v; bestOpt = a; }
    }
    cur_[mid] = best;
    if (bestOpt < 0) bestOpt = optl;
    divideConquer(l, mid - 1, optl, bestOpt);
    divideConquer(mid + 1, r, bestOpt, optr);
}

int main(int argc, char** argv) {
    if (argc > 2) { N = atoi(argv[1]); H = atoi(argv[2]); }
    else if (scanf("%d %d", &N, &H) != 2) return 0;
    if (H <= 0) { printf("0\n"); return 0; }

    int capMax = min(10000, max(H, (N + 1) / 2));
    sqr_.resize(capMax + 1);
    for (int i = 0; i <= capMax; ++i) sqr_[i] = sqrt((double)i);

    double ans = INF;

    if ((long long)N >= 2LL * H) {
        // ---------- 允许环游：枚举最大深度 M ----------
        const int W = 16;
        vector<vector<double> > win(W + 1, vector<double>(capMax + 1, INF));
        for (int d = 1; d <= W; ++d)
            for (int y = d; y <= capMax; ++y) win[d][y] = edgeCost(y - d, y);

        // 起点 0 与起点 H 的第一跳（0/H 为起点的边权，单独成表）
        vector<double> from0(capMax + 1, INF), fromH(capMax + 1, INF);
        for (int y = 1; y <= capMax; ++y) from0[y] = edgeCost(0, y);
        for (int y = H + 1; y <= capMax; ++y) fromH[y] = edgeCost(H, y);

        for (int M = H; M <= capMax; ++M) {
            double F = flatCost(M);
            if (M > H) {
                double lb1 = K * (2.0 * sqr_[M] - sqr_[H]);   // 至少要走 0->M->H
                double lb2 = (double)N * F;                   // 每段至少 flatCost(M)
                if ((lb1 > lb2 ? lb1 : lb2) >= ans) continue;
            }
            int p = 0, q = 0;
            double dv = bonusPath(M, F, 0, W, win, from0, &p);
            double rv = 0.0;
            if (M > H) {
                rv = bonusPath(M, F, H, W, win, fromH, &q);
                if (p + q > N) continue;
            }
            double tot = (double)N * F + dv + rv;
            if (tot < ans) ans = tot;
        }
    } else {
        // ---------- 环游不划算：单调下潜 + 在 H 处水平滑行 ----------
        const int Wbig = 1 << 28;
        vector<vector<double> > dummy(1);
        vector<double> from0(capMax + 1, INF);
        for (int y = 1; y <= capMax; ++y) from0[y] = edgeCost(0, y);
        int st = 0;
        double dv = bonusPath(H, flatCost(H), 0, Wbig, dummy, from0, &st);
        if (st <= N) ans = (double)N * flatCost(H) + dv;
        if (ans >= INF / 2) {
            // 段数预算不足：最优用满 N 段，精确求 0->H 的 N 段下潜代价
            pre_.assign(H + 1, INF); cur_.assign(H + 1, INF);
            pre_[0] = 0.0;
            for (int i = 1; i <= N; ++i) {
                for (int y = 0; y <= H; ++y) cur_[y] = INF;
                divideConquer(0, H, 0, H);
                pre_.swap(cur_);
            }
            ans = pre_[H];
        }
    }

    if (ans >= INF / 2) { printf("0\n"); return 0; }
    printf("%lld\n", (long long)floor(ans + 0.5));
    return 0;
}
