// LibreOJ #2105 「TJOI2015」概率论
// 求随机（所有 n 结点有序二叉树形态等概率）二叉树的叶子数期望。
// 推导：L(n)=C(2n-2,n-1)（所有形态叶子总数），Cat(n)=C(2n,n)/(n+1)
//       E_n = L(n)/Cat(n) = n(n+1) / (2(2n-1))
// 端点：n=1 -> 1, n=2 -> 1, n=3 -> 1.2, n=4 -> 10/7
//
// 精度：N<=1e9，n(n+1)<=1.000000001e18 落在 unsigned long long；
//       n(n+1) 恒为偶，先除 2 得精确整数 A，答案 = A/(2n-1)。
//       整数取商 + 9 位长除法（半上进位），全程无浮点，绝对误差 <= 5e-10 < 1e-9。
// 不 clamp：输入按题目范围 1..1e9，不做静默截断。
#include <bits/stdc++.h>

int main() {
    unsigned long long n;
    if (scanf("%llu", &n) != 1) return 0;

    // 分子 n(n+1) 必为偶数：先对偶数因子除 2，保持整数精确、且不溢出。
    unsigned long long half = (n % 2 == 0) ? (n / 2) * (n + 1) : n * ((n + 1) / 2);
    unsigned long long den = 2ULL * n - 1ULL;   // n>=1 => den>=1

    unsigned long long q = half / den;          // 整数部分 <= 2.5e8
    unsigned long long r = half % den;          // 余数

    const int K = 9;                            // 小数位：误差 <= 5e-10
    char frac[16];
    for (int i = 0; i < K; ++i) {
        r *= 10ULL;                             // r<den<=2e9 => r*10<2e10，不溢出
        frac[i] = char('0' + int(r / den));
        r %= den;
    }
    frac[K] = '\0';

    if (r * 2ULL >= den) {                      // 四舍五入（半上）
        int i = K - 1;
        while (i >= 0 && frac[i] == '9') { frac[i] = '0'; --i; }
        if (i < 0) ++q;                         // 0.999... 进位到整数部分
        else ++frac[i];
    }

    printf("%llu.%s\n", q, frac);
    return 0;
}
