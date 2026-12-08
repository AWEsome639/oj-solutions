// UOJ #937 梅花侍从
// 题意：给定单调不降的 3n 个正整数，划分成 n 个三元组；
//       三元组排序后为 (a,b,c)，代价 b(c-a)，最小化代价和。
//
// 关键结构（暴力枚举验得）：
//   1. 一定存在最优解，使得把每个三元组的 a、b 拿出来后（共 2n 个），
//      在整体升序中它们是「相邻配对」的（a 与 b 之间没有其它 a/b）；
//      由此三元组形如 (x[l], x[l+1], x[r])，且区间 [l,r] 之间是相互嵌套/并列的
//      若干个完整三元组 —— 即整个划分是「括号式」嵌套结构。
//   2. 于是可用区间 DP：
//      F(l,r) = 把 x[l..r]（长度 ≡ 0 mod 3）完整划成三元组的最小代价；
//      枚举最后一个「外层三元组」起点 k（k ≡ r+1 mod 3，保证块长为 3 的倍数）：
//          F(l,r) = min over k { F(l,k-1) + x[k+1]*(x[r]-x[k]) + F(k+2,r-1) }
//      答案即 F(0,3n-1)。
//   复杂度 O((3n)^3/18) ≈ 4e7（n=300 时），空间 O(n^2)。
#include <cstdio>
#include <vector>

int main() {
    long long n = 0;
    if (scanf("%lld", &n) != 1) return 0;
    int m = (int)(3 * n);
    std::vector<long long> x((size_t)m);
    for (int i = 0; i < m; ++i) {
        if (scanf("%lld", &x[(size_t)i]) != 1) return 0;
    }

    const long long INF = (long long)4e18;
    // F[l][r] = min cost to partition x[l..r] into complete triples
    std::vector<long long> F((size_t)m * (size_t)m, INF);

    for (int len = 3; len <= m; len += 3) {
        for (int l = 0; l + len - 1 < m; ++l) {
            int r = l + len - 1;
            long long best = INF;
            // outer triple of the last block is (x[k], x[k+1], x[r])
            for (int k = r - 2; k >= l; k -= 3) {
                long long prev = (k > l) ? F[(size_t)l * (size_t)m + (size_t)(k - 1)] : 0;
                if (prev >= INF) continue;
                long long inner = (k + 2 <= r - 1)
                                      ? F[(size_t)(k + 2) * (size_t)m + (size_t)(r - 1)]
                                      : 0;
                if (inner >= INF) continue;
                long long v = prev + x[(size_t)(k + 1)] * (x[(size_t)r] - x[(size_t)k]) + inner;
                if (v < best) best = v;
            }
            F[(size_t)l * (size_t)m + (size_t)r] = best;
        }
    }

    printf("%lld\n", F[(size_t)(m - 1)]); // index of F[0][m-1]
    return 0;
}
