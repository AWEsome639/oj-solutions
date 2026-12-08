// UOJ #797 【NOI 春季测试 2023】圣诞树
// 凸多边形上从最高点出发的最小哈密顿路径。
// 结论：最优路径的已访问点集始终是凸多边形边界上的一段连续弧，
// 等价于把从 k 出发的两条链 L(逆时针) / R(顺时针) 按序合并。
// dp(i,j,s)：L 已取 i 个(含 k)、R 已取 j 个(含 k，共 i+j-1 个点)，s=0 停在 L[i-1]，s=1 停在 R[j-1]。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>

static const int MAXN = 1000;

int n;
double px[MAXN], py[MAXN];
int Lv[MAXN], Rv[MAXN]; // 顶点编号(0-based)

static inline double dis(int a, int b) {
    double dx = px[a] - px[b], dy = py[a] - py[b];
    return sqrt(dx * dx + dy * dy);
}

int main(void) {
    if (scanf("%d", &n) != 1) abort();
    if (n < 1 || n > MAXN) abort();
    for (int i = 0; i < n; i++) {
        if (scanf("%lf %lf", &px[i], &py[i]) != 2) abort();
    }

    int k = 0;
    for (int i = 1; i < n; i++)
        if (py[i] > py[k]) k = i; // 并列取最小下标

    for (int t = 0; t < n; t++) {
        Lv[t] = (k + t) % n;
        Rv[t] = (k - t % n + n) % n;
    }

    const int N = n + 1;
    std::vector<double> d0(N), d1(N), p0(N), p1(N);
    std::vector<unsigned char> c0((size_t)N * N, 0), c1((size_t)N * N, 0);
    const double INF = 1e300;

    // t = 1
    for (int i = 0; i < N; i++) { p0[i] = p1[i] = INF; }
    p0[1] = p1[1] = 0.0;

    for (int t = 2; t <= n; t++) {
        for (int i = 0; i < N; i++) { d0[i] = d1[i] = INF; }
        int ilo = 1, ihi = t; // i in [1,t], j = t-i+1 in [1,n]
        if (ihi > n) ihi = n;
        if (ilo < t - n + 1) ilo = t - n + 1;
        for (int i = ilo; i <= ihi; i++) {
            int j = t - i + 1;
            const int vL = Lv[i - 1], vR = Rv[j - 1];
            // s = 0 : 当前在 L[i-1]，本轮新增 L[i-1] ⇒ 必须 i>=2（L[0]=k 是种子）
            //   父状态 (i-1,j,0) 当前在 L[i-2]  |  父状态 (i-1,j,1) 当前在 R[j-1]
            {
                double best = INF; int ch = 0;
                if (i >= 2) {
                    best = p0[i - 1] + dis(Lv[i - 2], vL); ch = 0;
                    if (j >= 2) {
                        double c = p1[i - 1] + dis(Rv[j - 1], vL);
                        if (c < best) { best = c; ch = 1; }
                    }
                }
                d0[i] = best; c0[(size_t)i * N + j] = (unsigned char)ch;
            }
            // s = 1 : 当前在 R[j-1]，本轮新增 R[j-1] ⇒ 必须 j>=2
            //   父状态 (i,j-1,1) 当前在 R[j-2]  |  父状态 (i,j-1,0) 当前在 L[i-1]
            {
                double best = INF; int ch = 0;
                if (j >= 2) {
                    best = p1[i] + dis(Rv[j - 2], vR); ch = 1;
                    if (i >= 2) {
                        double c = p0[i] + dis(Lv[i - 1], vR);
                        if (c < best) { best = c; ch = 0; }
                    }
                }
                d1[i] = best; c1[(size_t)i * N + j] = (unsigned char)ch;
            }
        }
        p0.swap(d0); p1.swap(d1);
    }

    // 终止：i+j = n+1
    double best = INF; int bi = 0, bs = 0;
    for (int i = 1; i <= n; i++) {
        int j = n + 1 - i;
        if (j < 1 || j > n) continue;
        if (p0[i] < best) { best = p0[i]; bi = i; bs = 0; }
        if (p1[i] < best) { best = p1[i]; bi = i; bs = 1; }
    }
    if (bi == 0) abort(); // 不应发生
    if (!(best < 1e299)) abort(); // 无可行解，不得静默输出

    std::vector<int> out(n);
    int i = bi, j = n + 1 - bi, s = bs;
    for (int t = n; t >= 2; t--) {
        out[t - 1] = (s == 0) ? Lv[i - 1] : Rv[j - 1];
        // c0/c1 存的是「父状态停在哪一侧」；本步新增点所在的那条链计数减一
        unsigned char ch = (s == 0) ? c0[(size_t)i * N + j] : c1[(size_t)i * N + j];
        if (s == 0) i--; else j--;
        s = ch;
    }
    out[0] = k;

    for (int t = 0; t < n; t++) {
        printf("%d%c", out[t] + 1, t + 1 == n ? '\n' : ' ');
    }
    return 0;
}
