// UOJ #443 【集训队作业2018】不可名状
// 提交形态：函数式交互（附件含 unnamable.h + grader.cpp）⇒ 不写 main，只实现 SOL(t)
#include <complex>
#include <cmath>
#include "unnamable.h"

namespace {

typedef std::complex<double> cp;

const int NBIT = 16;                        // 2^16 个基态，刚好无损容纳 ans ∈ [0,65536)
const double PI = 3.14159265358979323846;
const double R2 = 0.70710678118654752440;   // 1/√2

// 单比特门：CR(d,d,A) 的条件「第 d 位与第 d 位均为 1」退化为「第 d 位为 1」，
// 且被处理的配对 (i-2^d, i) 互不相交 ⇒ 恰好是作用在第 d 位上的 2×2 酉门。
// 注意 grader 内的更新是 (a0,a1) ← A^T·(a0,a1)；下面用到的矩阵都对称，故直接传 A。
void gate1(int d, cp A[2][2]) { CR(d, d, A); }

void HAD(int d) {
    cp A[2][2];
    A[0][0] = cp(R2, 0);   A[0][1] = cp(R2, 0);
    A[1][0] = cp(R2, 0);   A[1][1] = cp(-R2, 0);
    gate1(d, A);
}

// 受控相位门：第 d、e 位都为 1 时振幅乘 e^{i·th}
void CPH(int d, int e, double th) {
    cp A[2][2];
    A[0][0] = cp(1, 0);    A[0][1] = cp(0, 0);
    A[1][0] = cp(0, 0);    A[1][1] = cp(std::cos(th), std::sin(th));
    CR(d, e, A);           // 对角矩阵，A^T = A
}

}  // namespace

std::complex<double> SOL(int t) {
    (void)t;                       // 四种 x 的取值集合都能被同一段相位估计覆盖
    const int n = NBIT;
    const int M = 1 << n;
    INI(n);

    // 1) 均匀叠加
    for (int d = 0; d < n; ++d) HAD(d);

    // 2) 相位编码：CU(d,2^d) 应给 |j> 乘 x^j，这里 k 取反序 2^{n-1-d}，
    //    等价于先作用一次比特反序 S，从而省掉逆 QFT 末尾的 swap 网络。
    //    代价：k 最大 2^15 = 32768 < 65536，合法。
    for (int d = 0; d < n; ++d) CU(d, 1 << (n - 1 - d));

    // 3) 逆 QFT（不含末尾比特反序）：H 与受控相位，相位角取负
    for (int d = 0; d < n; ++d) {
        for (int e = 0; e < d; ++e)
            CPH(d, e, -2.0 * PI / (double)(1 << (d - e + 1)));
        HAD(d);
    }

    // 4) 唯一一次测量：状态已是 |ans>，读出即为 ans
    int m = QR();
    return std::polar(1.0, 2.0 * PI * (double)m / (double)M);
}
