// UOJ #329 【NOIP2017】小凯的疑惑
// 提交形态：普通题（非交互、非 output-only、无 SPJ），读写标准输入输出。
// 题面保证存在无法准确支付的商品 => gcd(a,b)=1 且 a,b >= 2。
// 答案（Chicken McNugget 定理）：N = a*b - a - b。
// a,b <= 1e9 => a*b <= 1e18，long long（上限约 9.22e18）够用；无需取模。

#include <cstdio>

int main() {
    long long a = 0, b = 0;
    if (std::scanf("%lld %lld", &a, &b) != 2) return 0;
    std::printf("%lld\n", a * b - a - b);
    return 0;
}
