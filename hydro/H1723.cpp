// bzoj-P2173 「国家集训队」整数的 lqp 拆分（内部 ID 1723）
// 求 n 的所有有序整数拆分权值和 sum prod f_{a_i} mod 1e9+7，n <= 1e6
// f0=0, f1=1, f_n=f_{n-1}+f_{n-2}
//
// 生成函数：F(x)=sum_{k>=1} f_k x^k = x/(1-x-x^2)
// 有序拆分对应任意非空序列，权值和生成函数 D = F + F^2 + ... = F/(1-F)
// 化简：D = x / (1 - 2x - x^2)
// 系数递推：d_1=1, d_2=2, d_n = 2*d_{n-1} + d_{n-2} (mod P)
#include <cstdio>

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    const long long MOD = 1000000007LL;
    long long d0 = 0, d1 = 1; // d_0, d_1
    for (long long i = 2; i <= n; ++i) {
        long long d2 = (2 * d1 + d0) % MOD;
        d0 = d1;
        d1 = d2;
    }
    printf("%lld\n", d1);
    return 0;
}
