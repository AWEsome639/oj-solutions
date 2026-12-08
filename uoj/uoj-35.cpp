// UOJ #35 后缀排序
// 做法: 倍增 + 基数排序求 SA (O(n log n)); 再用 Kasai 求相邻后缀 LCP (O(n))
// 输入: 一行小写字母串, 1 <= n <= 1e5
// 输出: 第一行 n 个整数 = 排名第 i 的后缀起始位置(1-based)
//       第二行 n-1 个整数 = 排名第 i 与第 i+1 的后缀的最长公共前缀
#include <cstdio>
#include <cstring>

static const int MAXN = 100005;

static int n;
static char s[MAXN];
static int sa[MAXN], rk[MAXN], ork[MAXN], tmp[MAXN], cnt[MAXN], height[MAXN];

int main() {
    n = 0;
    int c = getchar();
    while (c != -1 && c != '\n' && c != '\r') { s[n++] = (char)c; c = getchar(); }
    if (n <= 0) { std::printf("\n\n"); return 0; }

    for (int i = 0; i < n; ++i) { sa[i] = i; rk[i] = (unsigned char)s[i]; }

    // 先按首字符做一次计数排序, 得到 k=1 轮的"上一轮 SA"
    int m = 256;
    for (int i = 0; i < m; ++i) cnt[i] = 0;
    for (int i = 0; i < n; ++i) ++cnt[rk[i]];
    for (int i = 1; i < m; ++i) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; --i) sa[--cnt[rk[i]]] = i;
    // 重算初始 rk（相同字符同 rank）
    {
        std::memcpy(ork, rk, sizeof(int) * (size_t)n);
        int classes = 1;
        rk[sa[0]] = 0;
        for (int i = 1; i < n; ++i) {
            if (ork[sa[i]] != ork[sa[i - 1]]) ++classes;
            rk[sa[i]] = classes - 1;
        }
        m = classes;
    }

    // 倍增: 每轮按 (rk[i], rk[i+k]) 排序
    for (int k = 1; k < n && m < n; k <<= 1) {
        // 先按第二关键字排序: i+k >= n 的（第二关键字视为最小）排最前
        int p = 0;
        for (int i = n - k; i < n; ++i) tmp[p++] = i;
        for (int i = 0; i < n; ++i) if (sa[i] >= k) tmp[p++] = sa[i] - k;
        // 再按第一关键字计数排序
        for (int i = 0; i < m; ++i) cnt[i] = 0;
        for (int i = 0; i < n; ++i) ++cnt[rk[tmp[i]]];
        for (int i = 1; i < m; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) sa[--cnt[rk[tmp[i]]]] = tmp[i];

        std::memcpy(ork, rk, sizeof(int) * (size_t)n);
        int classes = 1;
        rk[sa[0]] = 0;
        for (int i = 1; i < n; ++i) {
            int a = sa[i - 1], b = sa[i];
            int a2 = (a + k < n) ? ork[a + k] : -1;
            int b2 = (b + k < n) ? ork[b + k] : -1;
            if (ork[a] != ork[b] || a2 != b2) ++classes;
            rk[b] = classes - 1;
        }
        m = classes;
    }

    // Kasai: height[r] = LCP(sa[r-1], sa[r])，height[0] 不用
    int h = 0;
    for (int i = 0; i < n; ++i) {
        if (rk[i] == 0) { h = 0; continue; }
        int j = sa[rk[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
        height[rk[i]] = h;
        if (h > 0) --h;
    }

    // 输出
    {
        static char outbuf[MAXN * 16];
        int len = 0;
        for (int i = 0; i < n; ++i) {
            int v = sa[i] + 1;
            char t[16]; int tl = 0;
            if (v == 0) t[tl++] = '0';
            while (v > 0) { t[tl++] = (char)('0' + v % 10); v /= 10; }
            while (tl > 0) outbuf[len++] = t[--tl];
            outbuf[len++] = (i + 1 == n) ? '\n' : ' ';
        }
        for (int i = 1; i < n; ++i) {
            int v = height[i];
            char t[16]; int tl = 0;
            if (v == 0) t[tl++] = '0';
            while (v > 0) { t[tl++] = (char)('0' + v % 10); v /= 10; }
            while (tl > 0) outbuf[len++] = t[--tl];
            outbuf[len++] = (i + 1 == n) ? '\n' : ' ';
        }
        if (n == 1) outbuf[len++] = '\n';
        fwrite(outbuf, 1, (size_t)len, stdout);
    }
    return 0;
}
