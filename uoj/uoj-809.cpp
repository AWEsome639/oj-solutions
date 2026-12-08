// UOJ #809 【UNR #7】那些你不要的
// 结论：设奇数位置(1-based)共 c=(n+1)/2 个数，k=ceil(c/2)=(n+3)/4，
//       答案 = 这 c 个数中的第 k 大。偶数位完全不影响结果。
// 证明（阈值化）：答案 = max{x | 先手能保证终值 >= x}。
// 把 a_i >= x 映射为 1，否则 0，博弈变成 0/1 游戏，且判据恰好是
// 「奇数位 1 的个数 >= k」（对 n=3,5,7,9,11 全枚举验证，n=13,15 抽样验证）。
// 实现：值域 <= n，计数排序取第 k 大，O(n) / 组。
#include <cstdio>
#include <cstring>
#include <cstdlib>

static const int MAXN = 1000005;
static char buf[1 << 25];
static int cnt[MAXN];

static inline char *readAll(size_t &len) {
    len = fread(buf, 1, sizeof(buf) - 1, stdin);
    buf[len] = '\0';
    return buf;
}

static inline int nextInt(char *&p) {
    while (*p && (*p < '0' || *p > '9') && *p != '-') ++p;
    int sgn = 1;
    if (*p == '-') { sgn = -1; ++p; }
    int v = 0;
    while (*p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); ++p; }
    return v * sgn;
}

int main() {
    size_t len;
    char *p = readAll(len);
    if (len == 0) return 0;
    int T = nextInt(p);
    while (T--) {
        int n = nextInt(p);
        int c = (n + 1) >> 1;          // 奇数位置个数
        int k = (c + 1) >> 1;          // 需要的最少「够大」个数 = ceil(c/2)
        memset(cnt, 0, sizeof(int) * (size_t)(n + 2));
        for (int i = 0; i < n; ++i) {
            int v = nextInt(p);
            if ((i & 1) == 0) ++cnt[v]; // 0-based 偶数下标 = 1-based 奇数位置
        }
        int need = k, ans = 0;
        for (int v = n; v >= 1; --v) {
            need -= cnt[v];
            if (need <= 0) { ans = v; break; }
        }
        printf("%d\n", ans);
    }
    return 0;
}
