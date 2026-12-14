#include <bits/stdc++.h>
using namespace std;

// bzoj P1925 [SDOI2010] 地精部落
// 长度为 n 的排列 H 中每段都必须是"山峰"或"山谷"（边缘只需与唯一邻居比较），
// 即 H 必须是严格上下交替的排列。答案 = 2 * E_n (n>=2)，E_n 为 zigzag 数。
// Entringer 递推: f[i][j] = f[i][j-1] + f[i-1][i-j],  f[1][1] = 1,
// 则 f[n][n] = E_n。模 P 只有加法，无需逆元。

static const int MAXN = 4210;
static long long preRow[MAXN], curRow[MAXN];

int main() {
    int n = 0;
    long long p = 0;
    if (scanf("%d %lld", &n, &p) != 2) return 0;  // 空输入直接退出, 不挂死
    if (n <= 0) { printf("0\n"); return 0; }
    if (p <= 1) { printf("0\n"); return 0; }
    if (n == 1) { printf("%lld\n", 1 % p); return 0; }

    preRow[1] = 1 % p;
    for (int i = 2; i <= n; ++i) {
        curRow[0] = 0;
        for (int j = 1; j <= i; ++j) {
            long long v = curRow[j - 1];
            int k = i - j;                 // 0 <= k <= i-1
            if (k >= 1) v += preRow[k];
            if (v >= p) v -= p;            // 两项均 < p, 差一次即可
            curRow[j] = v;
        }
        for (int j = 0; j <= i; ++j) preRow[j] = curRow[j];
    }
    long long ans = (preRow[n] * 2) % p;
    printf("%lld\n", ans);
    return 0;
}
