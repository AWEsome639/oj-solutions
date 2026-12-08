// LibreOJ #10231 「一本通 6.6 练习 2」方程的解
// 题目：数 a_1 + a_2 + ... + a_k = g(x) 的正整数解组数，其中
//       g(x) = x^x mod 1000，k、x 给定。
//
// ==================== 推导（自己推一遍） ====================
//
// 1) g(x) = x^x mod 1000
//    快速幂：底数先对 1000 取模，指数就是 x 本身（x < 2^31，用 long long 存）。
//    中间量 <= 999*999 < 2^20，不会溢出；每个乘数都是 long long，只做 >>1，
//    不存在 "int >> 32" 这类 UB。
//
// 2) 计数：隔板法（stars and bars）
//    令 b_i = a_i - 1 >= 0，则  b_1 + b_2 + ... + b_k = g(x) - k =: M 。
//    现在把 M 个"相同的球"放进 k 个"不同的盒子"：
//      把 M 个球排成一列，球与球之间、以及两端共 M+1 个空隙；
//      在 M+k-1 个"可放隔板的位置"中选 k-1 个放隔板，
//      每两个隔板之间（含两端）的球数就是某个 b_i（可以为 0）。
//      这个映射是双射：给定 (b_1..b_k) 能唯一还原隔板位置，反之亦然。
//    所以 解数 = C(M + k - 1, k - 1) = C(g(x) - 1, k - 1) 。
//
//    端点校验（用闭合公式验端点）：
//      k = 1：C(g-1, 0) = 1，确实唯一解 a_1 = g。            ✓
//      k = g：C(g-1, g-1) = 1，确实唯一解 a_i 全为 1。        ✓
//      k > g：上限 g-1 < 下限 k-1，按组合数定义记 0，确实无解。✓
//      样例：k=3, x=2 -> g=4 -> C(3,2)=3，与样例输出 3 一致。  ✓
//
// 3) 为什么必须高精度
//    题面没有模数；g(x) <= 999、k <= 100，所以 n = g-1 <= 998、r = k-1 <= 99，
//    最大 C(998, 99) = 139 位十进制（比 long long 大得多）。
//    40% 的数据答案 <= 10^16（long long 能过），其余 60% 必须精确大整数输出。
//    实现：base 10^9 的高精度整数，最多 139 位只需 16 个 limb。
//
//    递推 C(n, i) = C(n, i-1) * (n-i+1) / i，i 从 1 到 r：
//    第 i 步结束后恰好等于 C(n-r+i, i)，一定是整数，
//    所以每一步除法都整除，不会出现"先除后乘"的截断误差。
//
// 4) 溢出控制
//    limb < 10^9，乘数 (n-r+i) <= 998 => limb*乘数 < 10^12 < 2^63，用 ull；
//    除法 cur = rem*10^9 + limb，rem < i <= 99 => cur < 10^11，同样安全。
//
// 5) 边界与"不 clamp"
//    g(x) 可以是 0（例如 x=10，10^10 mod 1000 = 0），此时 k <= g 不成立；
//    公式本身给出 0 个解，直接输出 0，不做任何静默修正。
//    如果 g(x) >= k 但 g(x) = 0 不可能同时成立，故只保留一条防御分支。
//
// 复杂度：快速幂 O(log x) 次乘法；组合数 O(k * L)，L <= 16 个 limb。
//        时间 O(log x + k*L)，空间 O(L)。

#include <cstdio>
#include <vector>

static const unsigned long long BASE = 1000000000ULL;  // 10^9，每个 limb 存 9 位

struct Big {
    std::vector<unsigned long long> d;  // 小端序，d[0] 是最低位

    Big() { d.push_back(1); }  // 初值 1，作为乘法单位元

    void trim() {
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }

    // 乘以一个小的非负整数 m（此处 m <= 998）
    void mulSmall(unsigned long long m) {
        unsigned long long carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            unsigned long long cur = d[i] * m + carry;  // < 10^9 * 998 + carry < 2^63
            d[i] = cur % BASE;
            carry = cur / BASE;
        }
        while (carry > 0) {
            d.push_back(carry % BASE);
            carry /= BASE;
        }
        trim();
    }

    // 除以一个小的正整数 m（调用者保证整除）
    void divSmall(unsigned long long m) {
        unsigned long long rem = 0;
        for (size_t i = d.size(); i > 0; --i) {
            size_t j = i - 1;
            unsigned long long cur = rem * BASE + d[j];  // rem < m <= 99 => < 10^11
            d[j] = cur / m;
            rem = cur % m;
        }
        trim();
    }

    void print() const {
        printf("%llu", d.back());
        for (size_t i = d.size() - 1; i > 0; --i) {
            printf("%09llu", d[i - 1]);  // 除最高 limb 外，其余补足 9 位
        }
        printf("\n");
    }
};

int main() {
    // 输入只有一行，两个正整数 k, x
    long long k = 0, x = 0;
    if (scanf("%lld %lld", &k, &x) != 2) return 0;

    // ---- g(x) = x^x mod 1000，快速幂 ----
    unsigned long long base = (unsigned long long)(x % 1000);
    unsigned long long e = (unsigned long long)x;  // x < 2^31，long long 足够
    unsigned long long g = 1ULL % 1000ULL;         // 1000 的余数，先取 1
    while (e > 0) {
        if (e & 1ULL) g = g * base % 1000ULL;
        base = base * base % 1000ULL;
        e >>= 1;  // 只对 unsigned long long 右移 1 位，安全
    }

    // 防御分支：k > g(x) 时无正整数解（题面保证 k <= g(x)，此处只兜底）
    if (g < (unsigned long long)k) {
        printf("0\n");
        return 0;
    }

    // ---- 解数 = C(g-1, k-1)，精确大整数 ----
    unsigned long long n = g - 1;                  // 上限，<= 998
    unsigned long long r = (unsigned long long)k - 1;  // 下限，<= 99

    Big res;  // 初值 1
    for (unsigned long long i = 1; i <= r; ++i) {
        // 第 i 步乘 (n-r+i)、除 i；中间值 <= 998，除法保证整除
        res.mulSmall(n - r + i);
        res.divSmall(i);
    }
    res.print();
    return 0;
}
