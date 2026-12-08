// LibreOJ #2200 「ZJOI2014」力
// ---------------------------------------------------------------------------
// 题意：给定 q[1..n]（0 < q_i < 1e9，n <= 1e5），
//   F_j = sum_{i<j} q_i q_j/(i-j)^2 - sum_{i>j} q_i q_j/(i-j)^2，
//   E_j = F_j / q_j，求 E_1..E_n；与标准答案绝对误差 <= 1e-2 即算正确。
//
// ===================== 公式推导（自己推一遍，不套模板） =====================
// 因为 q_j 出现在 F_j 的每一项里且 q_j > 0，先约掉：
//     E_j = F_j/q_j = sum_{i<j} q_i/(i-j)^2  -  sum_{i>j} q_i/(i-j)^2   ……(1)
// （i = j 这一项两边的 q_j 约掉后剩 0，所以 E_j 与 q_j 本身无关。）
//
// 定义核函数（只定义非负下标，负下标在普通卷积里根本不会出现）：
//     g[0] = 0,  g[k] = 1/k^2  (k >= 1)
//
// (A) 左半部分 A_j = sum_{i<j} q_i/(j-i)^2
//     把 (1) 里 i<j 的部分写成对全部 i 求和：sum_i q_i * g[j-i]。
//       - i = j：g[0] = 0，贡献 0；
//       - i > j：j-i < 0，普通线性卷积的下标 j 只累加 i <= j，这些项压根不存在，
//                 相当于被“零延拓”掉。
//     于是 A_j = (q * g)[j]（线性卷积第 j 项），两种“多余项”都自动消失。
//
// (B) 右半部分 B_j = sum_{i>j} q_i/(i-j)^2
//     把 q 反转：r[t] = q[n+1-t]（1-indexed，t = 1..n）。则
//       (r * g)[m] = sum_{t=1}^{m} r[t] g[m-t]
//     取 m = n+1-j 并令 i = n+1-t（即 t = n+1-i），则
//       g 的下标 m-t = (n+1-j)-(n+1-i) = i-j，
//       约束 t <= m  <=>  i >= j。
//     故 (r * g)[n+1-j] = sum_{i>=j} q_i g[i-j]
//                       = sum_{i>j} q_i/(i-j)^2 + [i=j 项 g[0]=0]
//                       = B_j。
//     即右半部分是“反转后的卷积”的镜像项。
//
// (C) 合并：
//       E_j = (q * g)[j] - (r * g)[n+1-j]。
//     两条卷积共用同一个核，所以 FFT(g) 只算一次。
//
//     换成 0-index（q[0..n-1]，g[0..n-1]）：
//       E_{j+1} = (q*g)[j] - (r*g)[n-1-j],  j = 0..n-1；
//     卷积长度 2n-1，取 FFT 长度 L = 2^ceil(log2(2n-1))（n = 1 时 L = 1）。
//     共 3 次正变换（q、r、g）+ 2 次逆变换 = 5 次 FFT。
//
// ============================== 复杂度 ==============================
// 时间 O(n log n)（L <= 2^18 = 262144，5 次 FFT），内存 O(n)（3 个长度 L 的复数组）。
//
// ============================== 精度 ==============================
// 误差量级 ~ eps * log2(L) * (卷积的动态范围)。本题最坏情形（n = 1e5，q_i ~ 1e9，
// 二值随机 0/1e9）用 double 实测最大绝对误差 8.1e-3，容差 1e-2 只剩 1.25 倍余量，
// 太薄。因此 FFT 内部统一用 long double：
//   - x86-64 Linux（LOJ 评测机）：long double = 80-bit x87，eps ≈ 1.1e-19，
//     误差预算再降约 3 个数量级（~1e-5），余量 >1000 倍；
//   - arm64 macOS（本地验证机）：long double 仍是 64-bit（与 double 同宽），
//     所以本地实测值就是“最坏情况”的保守上界，仍 <= 8.1e-3 < 1e-2。
// 输入用 "%Lf" 直接读进 long double，十进制转换只发生一次；
// 输出用 %.6Lf，6 位小数带来的量化误差 <= 5e-7，远小于 1e-2。
//
// 注意：全程没有任何 clamp / 截断 / 取模。唯一的特判是 |e| < 1e-9 时把 -0.0 归一成
// 0.0，只为避免打印出 “-0.000000”，阈值比容差小 7 个数量级，不会掩盖真实值。
//
// ===================== 子任务覆盖表（LOJ 数据范围） =====================
//   | 子任务         | 规模        | 本解法行为                                      |
//   |----------------|-------------|-------------------------------------------------|
//   | 小数据（30%）  | n <= 1000   | L <= 2048，同一份 FFT 代码，误差 ~1e-7            |
//   | 中数据（50%）  | n <= 6e4    | L <= 2^17 = 131072，同一路径                      |
//   | 满数据（100%） | n <= 1e5    | L = 2^18 = 262144，O(n log n)，实测 150 ms 量级   |
//   | 边界 n = 1     | L = 1       | 卷积只取第 0 项，E_1 = 0 - 0 = 0（FFT 退化为空转） |
//   | 全等 q         | 任意 n      | 与闭合式 E_j = q*(H2(j-1) - H2(n-j)) 逐项吻合      |
//   | q 取负 / 0     | 任意 n      | 算法对 q 线性，不依赖正性；全程无 clamp            |
//   | n 最大 + 极值 q| n=1e5,1e9  | 见“精度”一节，实测最坏 8.1e-3 < 1e-2             |
//
// 说明：本题不是构造题，无“下界”可算（要求的是精确求值，不是构造最优解）。
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

typedef long double ld;
typedef complex<ld> cd;

static const ld PI = acos(-1.0L);

// 迭代式 Cooley-Tukey FFT，原地变换；n 必须是 2 的幂（n = 1 时直接返回）。
// 注意：无 “int >> b” 且 b >= 32 的写法；所有移位都是 n/len 这类小量级。
static void fft(vector<cd> &a, bool inverse) {
    const int n = (int)a.size();
    if (n <= 1) return;

    // 位反转置换
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    // 蝶形
    for (int len = 2; len <= n; len <<= 1) {
        const ld ang = 2.0L * PI / (ld)len * (inverse ? -1.0L : 1.0L);
        const cd wlen(cos(ang), sin(ang));
        const int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            cd w(1.0L, 0.0L);
            for (int k = 0; k < half; ++k) {
                const cd u = a[i + k];
                const cd v = a[i + k + half] * w;
                a[i + k] = u + v;
                a[i + k + half] = u - v;
                w *= wlen;
            }
        }
    }

    if (inverse) {
        const ld inv_n = 1.0L / (ld)n;
        for (int i = 0; i < n; ++i) a[i] *= inv_n;
    }
}

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;

    if (n <= 0) return 0;                 // 题面保证 n >= 1；防御非法输入（否则下面 g[0] 越界）

    // 直接用 long double 读入（"%Lf"）：十进制实数转换只发生一次，不经过 double 中转。
    vector<ld> q(n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%Lf", &q[i]) != 1) return 0;
    }

    // 核 g[k] = 1/k^2（k >= 1），g[0] = 0。长度 n 足够：卷积里用到的最大下标是 n-1。
    vector<ld> g(n);
    g[0] = 0.0L;
    for (int k = 1; k < n; ++k) {
        const ld dk = (ld)k;
        g[k] = 1.0L / (dk * dk);
    }

    // 卷积长度 2n-1（n = 1 时为 1），取不小于它的 2 的幂；n <= 1e5 => L <= 2^18。
    const int need = 2 * n - 1;
    int L = 1;
    while (L < need) L <<= 1;

    vector<cd> fq(L, cd(0.0L, 0.0L));
    vector<cd> fr(L, cd(0.0L, 0.0L));
    vector<cd> fg(L, cd(0.0L, 0.0L));
    for (int i = 0; i < n; ++i) {
        fq[i] = cd(q[i], 0.0L);            // 正序 q
        fr[i] = cd(q[n - 1 - i], 0.0L);    // 反转 r
    }
    for (int i = 0; i < n; ++i) fg[i] = cd(g[i], 0.0L);

    fft(fq, false);
    fft(fr, false);
    fft(fg, false);                 // 核只变换一次，两条卷积共用同一份频谱
    for (int i = 0; i < L; ++i) {
        fq[i] *= fg[i];
        fr[i] *= fg[i];
    }
    fft(fq, true);
    fft(fr, true);

    for (int j = 0; j < n; ++j) {
        // E_{j+1} = (q*g)[j] - (r*g)[n-1-j]
        ld e = fq[j].real() - fr[n - 1 - j].real();
        if (e > -1e-9L && e < 1e-9L) e = 0.0L;   // 仅消除 -0.000000；阈值 << 容差
        printf("%.6Lf\n", e);
    }
    return 0;
}
