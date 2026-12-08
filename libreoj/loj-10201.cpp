// LibreOJ #10201 「一本通 6.2 练习 4」Sherlock and His Girlfriend
// 原题：Codeforces Round #400 B (776B)
//
// 题意：珠宝价值为 2,3,...,n+1。若一件的价值是另一件的质因子，则两者颜色必须不同。
//       求最少颜色数 k 并输出任意一种染色方案。
//
// 结论：k 只可能是 1 或 2。
//   * 所有质数之间互不为质因子（p | q，p,q 为质数 => p == q），可同色；
//   * 任意合数 c 的质因子 p 满足 2 <= p < c <= n+1，也在集合内，故合数不能与 p 同色；
//   * 两个合数之间不可能构成“质因子”关系，可同色。
//   => 质数统一染 1，合数统一染 2 即合法（2 色）。
//   * 若 2..n+1 中没有合数（即 n <= 2），只需 1 色；
//   * 若 n >= 3，则 4 在集合内且 2 是 4 的质因子，至少 2 色，故最少恰为 2 色。
//
// 复杂度：埃氏筛 O(n log log n)，空间 O(n)。

#include <cstdio>
#include <vector>

int main() {
    int n = 0;
    if (std::scanf("%d", &n) != 1) return 0;

    const int lim = n + 1;
    std::vector<char> isComposite(lim + 1, 0);
    for (int i = 2; (long long)i * i <= lim; ++i) {
        if (!isComposite[i]) {
            for (int j = i * i; j <= lim; j += i) isComposite[j] = 1;
        }
    }

    const int k = (n <= 2) ? 1 : 2;
    std::printf("%d\n", k);
    for (int v = 2; v <= lim; ++v) {
        if (v > 2) std::printf(" ");
        std::printf("%d", isComposite[v] ? 2 : 1);
    }
    std::printf("\n");
    return 0;
}
