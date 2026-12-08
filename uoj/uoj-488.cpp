// UOJ #488 【CSP-S 2019】格雷码
// 传统题：标准输入输出，无交互、无 SPJ，无需 checker / grader。
//
// 题面给的生成算法 = 反射式（reversed/reflected）二进制格雷码，
// 其第 k 号（0-indexed）串恰为 g(k) = k ^ (k >> 1) 的 n 位二进制表示。
// 归纳证明：前 2^n 个是 n 位码前缀 0（即 g(k) 高位为 0）；后 2^n 个是
// 逆序前缀 1，等价于 g(2^n + j) = 最高位 1 拼接 g(2^n - 1 - j) 的低 n 位，
// 而 (2^n + j) ^ ((2^n + j) >> 1) 的最高位置 1、低 n 位等于 j ^ (j >> 1)
// 的按位取反 = (2^n - 1 - (j ^ (j >> 1)))，与逆序一致。
//
// 复杂度 O(n)，k 最大到 2^64 - 2，需 64 位无符号整数。
#include <cstdio>
#include <cstdint>

int main() {
    int n = 0;
    std::uint64_t k = 0;
    if (std::scanf("%d %llu", &n, &k) != 2) return 0;

    const std::uint64_t g = k ^ (k >> 1);

    for (int i = n - 1; i >= 0; --i) {
        std::putchar(((g >> i) & 1ULL) ? '1' : '0');
    }
    std::putchar('\n');
    return 0;
}
