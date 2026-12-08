// UOJ #744  【ZJOI2022】计算几何  —— 部分解（结论: 最大值公式已证, 方案数未破解）
// 结构: 六边形三角格点区域, 去掉 (偶,偶) 点后做最大独立集计数.
// 本文件: 沿最短方向做轮廓 DP (掩码宽度 = 2*min(a,b,c)-1), 精确但只覆盖 min(a,b,c) 很小的档.
// 已知结论(已对 6/6 官方样例验证, 含满规模):
//   sort a<=b<=c:  若 c >= a+b  ans = 4ab;  否则 ans = 2(ab+bc+ca)-(a^2+b^2+c^2)
// 方案数: 未破解 -> 本程序不猜, 直接 abort (宁可 RE 不交假答案).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long i64;
static const i64 MOD = 998244353;

int A, B, C, W;
i64 cnt_[2][1 << 21];   // 2^21 * 8B * 2 = 32MB 上限, 宽度超限前先 abort
int len_[2][1 << 21];

int main(void) {
    int T;
    if (scanf("%d", &T) != 1) abort();
    while (T-- > 0) {
        i64 a, b, c;
        if (scanf("%lld %lld %lld", &a, &b, &c) != 3) abort();
        i64 v[3] = {a, b, c};
        sort(v, v + 3);
        // 已证: (a,b,c) 可任意置换 (格点 60 度旋转 + 反射), 取最小者为掩码方向
        A = (int)(2 * v[0] - 1);          // 掩码方向半宽
        B = (int)(2 * v[1] - 1);          // 行方向半宽
        C = (int)(2 * v[2] - 1);          // 斜向约束
        W = 2 * A + 1;
        if (W > 21) {                     // 精确 DP 不可行: 不输出假答案
            fprintf(stderr, "width %d too big (a=%lld)\n", W, (long long)v[0]);
            abort();
        }
        int M = 1 << W;
        static int imask[1 << 21], ipc[1 << 21], nm = 0;
        nm = 0;
        for (int m = 0; m < M; ++m)
            if (!(m & (m >> 1))) { imask[nm] = m; ipc[nm] = __builtin_popcount((unsigned)m); ++nm; }
        memset(len_[0], -1, sizeof(int) * (size_t)M);
        // 行 y=-B: 空前驱
        len_[0][0] = 0; cnt_[0][0] = 1;
        int cur = 0;
        for (int y = -B; y <= B; ++y) {
            int nx = cur ^ 1;
            memset(len_[nx], -1, sizeof(int) * (size_t)M);
            int am = 0;
            for (int i = 0; i < W; ++i) {
                int x = i - A;
                if (x + y > C || x + y < -C) continue;      // |x+y| <= C
                if ((x & 1) == 0 && (y & 1) == 0) continue;  // 去掉 (偶,偶)
                am |= 1 << i;
            }
            for (int mi = 0; mi < nm; ++mi) {
                int m = imask[mi];
                if (m & ~am) continue;
                int pc = ipc[mi];
                int best = -1; i64 ways = 0;
                for (int pi = 0; pi < nm; ++pi) {
                    int pm = imask[pi];
                    if (len_[cur][pm] < 0) continue;
                    if (m & pm) continue;                    // 偏移 (0,1)
                    if (m & (pm >> 1)) continue;             // 偏移 (-1,1)
                    int val = len_[cur][pm] + pc;
                    if (val > best) { best = val; ways = cnt_[cur][pm]; }
                    else if (val == best) { ways += cnt_[cur][pm]; if (ways >= MOD * MOD) ways %= MOD; }
                }
                if (best >= 0) { len_[nx][m] = best; cnt_[nx][m] = ways % MOD; }
            }
            cur = nx;
        }
        int best = -1; i64 ways = 0;
        for (int m = 0; m < M; ++m) {
            if (len_[cur][m] < 0) continue;
            if (len_[cur][m] > best) { best = len_[cur][m]; ways = cnt_[cur][m]; }
            else if (len_[cur][m] == best) { ways += cnt_[cur][m]; if (ways >= MOD * MOD) ways %= MOD; }
        }
        if (best < 0) abort();
        printf("%d %lld\n", best, ways % MOD);
    }
    return 0;
}
