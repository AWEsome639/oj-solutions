// UOJ #797 【NOI 春季测试 2023】圣诞树   —— 修订版 b（回溯改「查前驱表」，全程 long double）
//
// 结构：严格凸多边形按逆时针给出，求从最高点 k（并列取最小下标）出发、经过所有点一次的最短路径。
// 结论：最优路径的已访问点集恒为边界上的一段连续弧；等价于把从 k 出发的两条链
//   L[t] = (k+t) % n   （逆时针）、R[t] = (k-t+n) % n（顺时针）
// 按序合并。状态 f(i,j,s)：L 取 i 个、R 取 j 个（都含 k，共 i+j-1 个点），
//   s=0 停在 L[i-1]，s=1 停在 R[j-1]。
//
// 与旧版的差别（旧版 97 分）：
//   ① 回溯不再"按 s 推断减哪条链、按 ch 推断父停哪侧"，而是 DP 时直接写一张
//      「前驱状态编号」表 pre[i][j][s] ∈ {0,1,2,3}：
//        0 = (i-1,j,0)   1 = (i-1,j,1)   2 = (i,j-1,0)   3 = (i,j-1,1)
//      回溯只读这张表、按表里记的下标与方向跳，任何一步都不再重新推理。
//   ② 距离、累加、比较全部 long double（旧版 double 在「大坐标 + 小边长」上
//      有 1e-9 量级抵消噪声，超出 1e-10 判题门限）。
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>

static const int MAXN = 1000;

int n;
long double px[MAXN], py[MAXN];
int Lv[MAXN], Rv[MAXN]; // 两条链的顶点编号(0-based)

static inline long double dis(int a, int b) {
    long double dx = px[a] - px[b], dy = py[a] - py[b];
    return sqrtl(dx * dx + dy * dy);
}

int main(void) {
    if (scanf("%d", &n) != 1) abort();
    if (n < 1 || n > MAXN) abort();
    for (int i = 0; i < n; i++) {
        double a, b;
        if (scanf("%lf %lf", &a, &b) != 2) abort();
        px[i] = (long double)a;
        py[i] = (long double)b;
    }

    int k = 0;
    for (int i = 1; i < n; i++)
        if (py[i] > py[k]) k = i; // 并列时保留更小下标（严格 >）

    for (int t = 0; t < n; t++) {
        Lv[t] = (k + t) % n;
        Rv[t] = (k - t % n + n) % n;
    }

    const int N = n + 1;
    std::vector<long double> d0(N), d1(N), p0(N), p1(N);
    // pre[s][i*N+j]：该状态的最优前驱（0..3），回溯唯一依据
    std::vector<unsigned char> pre((size_t)2 * N * N, 0);
    const long double INF = 1e300L;

    // t = 1：只有 (1,1) 可达，两条链都只有 k
    for (int i = 0; i < N; i++) { p0[i] = p1[i] = INF; }
    p0[1] = p1[1] = 0.0L;

    for (int t = 2; t <= n; t++) {
        for (int i = 0; i < N; i++) { d0[i] = d1[i] = INF; }
        int ilo = 1, ihi = t;              // j = t-i+1 需落在 [1,n]
        if (ihi > n) ihi = n;
        if (ilo < t - n + 1) ilo = t - n + 1;
        for (int i = ilo; i <= ihi; i++) {
            int j = t - i + 1;
            const int vL = Lv[i - 1], vR = Rv[j - 1];

            // ---- s = 0：本轮新增 L[i-1]（须 i>=2，L[0]=k 是种子）
            // 前驱 (i-1,j,0) 停在 L[i-2]；前驱 (i-1,j,1) 停在 R[j-1]（须 j>=2）
            {
                long double best = INF;
                unsigned char pc = 0;
                if (i >= 2) {
                    best = p0[i - 1] + dis(Lv[i - 2], vL); pc = 0;
                    if (j >= 2) {
                        long double c = p1[i - 1] + dis(Rv[j - 1], vL);
                        if (c < best) { best = c; pc = 1; }
                    }
                }
                d0[i] = best;
                pre[(size_t)i * N + j] = pc;
            }
            // ---- s = 1：本轮新增 R[j-1]（须 j>=2，R[0]=k 是种子）
            // 前驱 (i,j-1,1) 停在 R[j-2]；前驱 (i,j-1,0) 停在 L[i-1]（须 i>=2）
            {
                long double best = INF;
                unsigned char pc = 0;
                if (j >= 2) {
                    best = p1[i] + dis(Rv[j - 2], vR); pc = 3;
                    if (i >= 2) {
                        long double c = p0[i] + dis(Lv[i - 1], vR);
                        if (c < best) { best = c; pc = 2; }
                    }
                }
                d1[i] = best;
                pre[(size_t)N * N + (size_t)i * N + j] = pc;
            }
        }
        p0.swap(d0); p1.swap(d1);
    }

    // 终止：i+j = n+1
    long double best = INF;
    int bi = 0, bs = 0;
    for (int i = 1; i <= n; i++) {
        int j = n + 1 - i;
        if (j < 1 || j > n) continue;
        if (p0[i] < best) { best = p0[i]; bi = i; bs = 0; }
        if (p1[i] < best) { best = p1[i]; bi = i; bs = 1; }
    }
    if (bi == 0) abort();          // 不应发生
    if (!(best < 1e299L)) abort(); // 无可行解，不得静默输出

    // 回溯：只读前驱表，按表里记的方向/侧跳，不做任何再推断
    std::vector<int> out(n);
    int i = bi, j = n + 1 - bi, s = bs;
    for (int t = n; t >= 2; t--) {
        out[t - 1] = (s == 0) ? Lv[i - 1] : Rv[j - 1];
        unsigned char pc = (s == 0) ? pre[(size_t)i * N + j]
                                    : pre[(size_t)N * N + (size_t)i * N + j];
        switch (pc) {
            case 0: i--; s = 0; break;
            case 1: i--; s = 1; break;
            case 2: j--; s = 0; break;
            default: j--; s = 1; break;
        }
    }
    out[0] = k;

    for (int t = 0; t < n; t++) {
        printf("%d%c", out[t] + 1, t + 1 == n ? '\n' : ' ');
    }
    return 0;
}
