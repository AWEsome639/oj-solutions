// ============================================================================
// LibreOJ #10084  「一本通 3.3 练习 1」最小圈   (原题: HNOI 2009)
// 最小平均值环 (minimum mean cycle)
// 做法：二分答案 lambda + SPFA 判负环           复杂度 O(iter * SPFA)
// ============================================================================
//
// 【等价性推导：为什么「二分 + 判负环」就是求最小平均值环】
//
// 记号：圈 c = (v1, v2, ..., vk)，边权和 W(c) = sum_{i=1..k} w(v_i, v_{i+1})
//       （约定 v_{k+1} = v1），平均值 mu(c) = W(c)/k，目标 mu* = min_c mu(c)。
//
// (1) 调整边权：令 w'(e) = w(e) - lambda，则对同一个圈 c，
//         W'(c) = sum (w - lambda) = W(c) - k*lambda = k * (mu(c) - lambda)
//     因为 k > 0，所以
//         W'(c) < 0   <=>   mu(c) - lambda < 0   <=>   mu(c) < lambda .
//     这一步是逐个圈、精确的代数恒等式，没有任何近似。
//
// (2) 因此在新图上「存在负环」<==>「存在圈 c 使 mu(c) < lambda」
//                        <==> mu* = min_c mu(c) < lambda 。
//     即判定谓词 P(lambda) := [mu* < lambda] 完全由负环检测给出。
//
// (3) P 关于 lambda 单调：若 lambda1 <= lambda2 且 P(lambda2) 成立，
//     则 mu* < lambda2，未必 < lambda1，等等——正确方向是：
//     P(lambda) 在 (-inf, mu*] 上恒假、在 (mu*, +inf) 上恒真。
//     证明：lambda <= mu* 时对一切圈 mu(c) >= mu* >= lambda，
//           故 W'(c) = k(mu(c)-lambda) >= 0，无负环，P 假；
//           lambda > mu* 时取达到最小值的圈 c0，W'(c0) = k(mu(c0)-lambda) < 0，
//           它是负环，P 真。
//     于是 P 的「真假分界点」唯一且恰为 mu*，二分逼到 mu*。
//
// (4) 边界：lambda = mu* 时所有圈的 W' >= 0（达到最小值者恰为 0），P 为假。
//     所以最终答案取「P 为真的那一侧」r（或 (l+r)/2），不会偏向假侧。
//     又 mu* 一定落在 [min_edge_w, max_edge_w] 内（平均值介于最小边与最大边之间），
//     取 l = min_w（P 必假）、r = max_w + 1（必大于 mu*，P 必真）。
//
// (5) 负环检测：把每条边当 w - lambda，从「超级源」（所有点初值 0）出发跑 SPFA。
//     若某点的最短路用了 >= n 条边（cnt[v] = cnt[u] + 1 >= n），
//     则这条路径上必含重复点 => 有环；在无负环的图里最短路可取得只剩 <= n-1 条边，
//     故 cnt >= n 与「存在负环」等价（标准判据）。
//     全体点初始入队是为了覆盖任意位置的环（题目只保证「有一个点可达其他所有点」，
//     反过来不保证，别的环可能不在它可达域内的反向上）。
//
// 【数值】|w| <= 1e7，n <= 3000，dist 量级 3e10，double 相对误差 2.2e-16，
//        二分 60 次后区间宽 2e7/2^60 ~ 1.7e-11，远小于要求的 1e-8。
//        （不做任何 clamp；答案就是二分收敛值。）
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 3005;   // n <= 3000
static const int MAXM = 10005;  // m <= 1e4

static int n, m;
static int head[MAXN], nxt[MAXM], to[MAXM], ecnt = 0;
static double ew[MAXM];

static inline void addEdge(int u, int v, double w) {
    ++ecnt;
    to[ecnt] = v;
    ew[ecnt] = w;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

// --- SPFA 判负环（边权取 w - lambda）---
// ★ 正确性：cntEdge[v] = cntEdge[u] + 1 是「当前最短路经过的边数」。
//   若 cntEdge[v] >= n，说明这条“改进链”是一条 >= n 条边的走步，
//   必有两个位置落在同一顶点 x。设这两次分别是赋给 dist[x] 的 A_i 与 A_j（i<j），
//   因为每次松弛都是严格改进，且 dist 只减不增，所以 A_j < (j 时刻的旧值) <= A_i，
//   即 A_j - A_i < 0；而这两次之间走的这段恰是一个圈的权和 => 该圈权和 < 0。
//   反之无负环时最短路可取得剩 <= n-1 条边，cnt 到不了 n，不会误报。
//   （注意：不能用「松弛次数」代替「边数」——平行边会让同一顶点被松弛很多次
//     却不含负环，实测 n=2 就能构造反例。）
//   SLF 优化只改变出队顺序、不改变不动点，判定结论不变。
static double dist_[MAXN];
static int cntEdge[MAXN];       // 当前最短路用到的边数
static char inq[MAXN];
static int que[2 * MAXN + 10];  // 双端队列（SLF）

static bool hasNegCycle(double lambda) {
    const int cap = 2 * n + 5;  // 队内最多 n 个点，容量给足
    for (int i = 1; i <= n; ++i) {
        dist_[i] = 0.0;
        cntEdge[i] = 0;
        inq[i] = 1;
        que[i - 1] = i;
    }
    int qh = 0, qt = n;
    while (qh != qt) {
        int u = que[qh];
        if (++qh == cap) qh = 0;
        inq[u] = 0;
        const double du = dist_[u];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            double nd = du + ew[e] - lambda;
            if (nd < dist_[v]) {
                dist_[v] = nd;
                cntEdge[v] = cntEdge[u] + 1;
                if (cntEdge[v] >= n) return true;   // 用了 >= n 条边 => 负环
                if (!inq[v]) {
                    inq[v] = 1;
                    if (qh != qt && nd < dist_[que[qh]]) {   // SLF：比队首更小则插队首
                        if (--qh < 0) qh += cap;
                        que[qh] = v;
                    } else {
                        que[qt] = v;
                        if (++qt == cap) qt = 0;
                    }
                }
            }
        }
    }
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    double loW = 1e18, hiW = -1e18;
    for (int i = 0; i < m; ++i) {
        int u, v;
        double w;
        if (scanf("%d %d %lf", &u, &v, &w) != 3) return 0;   // 边权是实数
        addEdge(u, v, w);
        if (w < loW) loW = w;
        if (w > hiW) hiW = w;
    }

    // l: P(l) 为假（<= mu*）；r: P(r) 为真（> mu*）
    double l = loW, r = hiW + 1.0;
    for (int it = 0; it < 60; ++it) {
        double mid = (l + r) * 0.5;
        if (hasNegCycle(mid)) r = mid;
        else l = mid;
    }
    printf("%.8f\n", (l + r) * 0.5);
    return 0;
}
