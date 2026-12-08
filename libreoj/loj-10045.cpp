// LOJ #10045 「一本通 2.2 练习 1」Radio Transmission (BalticOI 2009)
// 题意：给定长度 L 的串 S，S 是某个串 T 无限重复后的子串，求 |T| 的最小可能值。
// 结论：p 是 S 的周期（对所有 0<=i<n-p 有 S[i]==S[i+p]）<=> S 有长度 n-p 的 border，
//       故最小周期 = n - (最长 border 长度) = n - pi[n-1]（KMP 前缀函数）。
// 复杂度 O(L)，内存 O(L)。
#include <cstdio>
#include <cstring>
#include <vector>

static char inBuf[1 << 22];  // 4 MB 静态缓冲，覆盖 L<=1e6 的输入

int main() {
    size_t len = fread(inBuf, 1, sizeof(inBuf) - 1, stdin);
    inBuf[len] = '\0';

    size_t p = 0;
    int L = 0;
    while (p < len && (inBuf[p] < '0' || inBuf[p] > '9')) ++p;
    while (p < len && inBuf[p] >= '0' && inBuf[p] <= '9') {
        L = L * 10 + (inBuf[p] - '0');
        ++p;
    }
    while (p < len && (inBuf[p] < 'a' || inBuf[p] > 'z')) ++p;

    size_t n = 0;
    while (p + n < len && inBuf[p + n] >= 'a' && inBuf[p + n] <= 'z') ++n;
    if (L > 0 && (size_t)L < n) n = (size_t)L;  // 按题意取前 L 个字符
    if (n == 0) { std::printf("0\n"); return 0; }

    const char *s = inBuf + p;
    std::vector<int> pi(n, 0);
    for (size_t i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[(size_t)j]) j = pi[(size_t)j - 1];
        if (s[i] == s[(size_t)j]) ++j;
        pi[i] = j;
    }
    std::printf("%d\n", (int)(n - (size_t)pi[n - 1]));
    return 0;
}
